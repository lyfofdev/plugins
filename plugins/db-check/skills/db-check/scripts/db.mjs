// A throwaway Postgres in Docker with no network. It never connects to any other database.
// Usage: node db.mjs up [--supabase] [--version 17] [--pull] | apply [--between "<sql>"] <file...> | sql "<sql>" | as <anon|service|user-uuid> "<sql>"... | surface | down
import { spawnSync } from "node:child_process";
import { createHash } from "node:crypto";
import { readFileSync } from "node:fs";

// Columns a signed-in or signed-out user can really write, by name, that usually should not be theirs to set.
const RISKY = `
select format('CHECK: %s can %s %s.%s', r.rolname, op, c.relname, string_agg(attname, ', ' order by attnum))
from pg_class c join pg_attribute a on attrelid = c.oid and attnum > 0 and not attisdropped, pg_roles r, (values ('insert'), ('update')) o(op)
where c.relnamespace = 'public'::regnamespace and c.relkind in ('r', 'p') and r.rolname in ('anon', 'authenticated')
  and attname ~* '(credit|balance|plan|tier|role|staff|admin|is_pro|paid|premium|verified|quota|points)'
  and has_column_privilege(r.rolname, c.oid, attnum, op)
  and (not c.relrowsecurity or exists (select 1 from pg_policy p where p.polrelid = c.oid and p.polcmd in ('*', case op when 'insert' then 'a' else 'w' end)))
group by c.oid, c.relname, r.rolname, op order by 1;`;

// Tables where a user may insert a column but not update it, which makes a Supabase .upsert() of that column fail.
const UPSERT = `
select format('CHECK: %s can insert but not update %s (%s). If the app upserts these columns, saving fails with "permission denied".',
  r.rolname, c.relname, string_agg(attname, ', ' order by attnum))
from pg_class c join pg_attribute a on attrelid = c.oid and attnum > 0 and not attisdropped, pg_roles r
where c.relnamespace = 'public'::regnamespace and c.relkind in ('r', 'p') and r.rolname in ('anon', 'authenticated')
  and has_any_column_privilege(r.rolname, c.oid, 'update')
  and has_column_privilege(r.rolname, c.oid, attnum, 'insert') and not has_column_privilege(r.rolname, c.oid, attnum, 'update')
group by c.oid, c.relname, r.rolname order by 1;`;

const [command, ...args] = process.argv.slice(2);
const name = `db-check-${createHash("sha1").update(process.cwd()).digest("hex").slice(0, 10)}`;
const fail = (message) => {
  console.error(message);
  process.exit(1);
};
const docker = (list, input) => spawnSync("docker", list, { input, encoding: "utf8", maxBuffer: 1e8 });
const psql = (input, flags = []) =>
  docker(["exec", "-i", name, "psql", "-h", "127.0.0.1", "-U", "postgres", "-X", "-v", "ON_ERROR_STOP=1", ...flags], input);
const show = ({ stdout, stderr }) => process.stdout.write(`${stdout}${stderr}`);
const option = (flag) => {
  const i = args.indexOf(flag);
  return i < 0 ? undefined : args.splice(i, 2)[1];
};

const SUPABASE = `
create role anon nologin; create role authenticated nologin; create role service_role nologin bypassrls;
create schema auth; create schema extensions; create schema storage;
create extension pgcrypto schema extensions; create extension "uuid-ossp" schema extensions;
create table auth.users (id uuid primary key default gen_random_uuid(), email text unique, phone text,
  raw_user_meta_data jsonb default '{}', raw_app_meta_data jsonb default '{}', is_anonymous boolean default false,
  is_sso_user boolean default false, email_confirmed_at timestamptz default now(), created_at timestamptz default now(), updated_at timestamptz default now());
create function auth.jwt() returns jsonb language sql stable as $$ select coalesce(nullif(current_setting('request.jwt.claims', true), ''), '{}')::jsonb $$;
create function auth.uid() returns uuid language sql stable as $$ select (auth.jwt() ->> 'sub')::uuid $$;
create function auth.role() returns text language sql stable as $$ select auth.jwt() ->> 'role' $$;
create function auth.email() returns text language sql stable as $$ select auth.jwt() ->> 'email' $$;
create table storage.buckets (id text primary key, name text, public boolean default false, file_size_limit bigint, allowed_mime_types text[]);
create table storage.objects (id uuid primary key default gen_random_uuid(), bucket_id text references storage.buckets, name text, owner uuid, owner_id text, metadata jsonb);
create function storage.foldername(name text) returns text[] language sql immutable as $$ select (string_to_array(name, '/'))[1:array_length(string_to_array(name, '/'), 1) - 1] $$;
alter table storage.objects enable row level security; alter table storage.buckets enable row level security;
create publication supabase_realtime;
grant usage on schema public, auth, extensions, storage to anon, authenticated, service_role;
grant all on all tables in schema storage to anon, authenticated, service_role;
alter default privileges in schema public grant all on tables to anon, authenticated, service_role;
alter default privileges in schema public grant all on functions to anon, authenticated, service_role;
alter default privileges in schema public grant all on sequences to anon, authenticated, service_role;
alter database postgres set search_path = "$user", public, extensions;`;

// What anon and authenticated can reach, plus leftovers from unfinished migrations.
const SURFACE = `
create temp view r as select rolname from pg_roles where rolname in ('anon', 'authenticated');
create temp view c as select c.* from pg_class c where relnamespace = 'public'::regnamespace;
\\echo == Tables these roles can reach with row level security OFF
select relname, string_agg(rolname, ', ') as roles from c, r where relkind in ('r','p') and not relrowsecurity and has_any_column_privilege(rolname, c.oid, 'select, insert, update') group by 1;
\\echo == Columns each role may write (row policies still apply; no policy means no rows)
select relname, rolname, op, string_agg(attname, ', ' order by attnum) as columns,
  exists (select 1 from pg_policy p where p.polrelid = c.oid and p.polcmd in ('*', case op when 'insert' then 'a' else 'w' end)) or not relrowsecurity as reachable
from c join pg_attribute a on attrelid = c.oid and attnum > 0 and not attisdropped, r, (values ('insert'), ('update')) o(op)
where relkind in ('r','p') and has_column_privilege(rolname, c.oid, attnum, op) group by c.oid, relname, rolname, op, relrowsecurity order by 1, 2, 3;
\\echo == Views that skip row policies
select relname, string_agg(rolname, ', ') as roles from c, r where (relkind = 'm' or relkind = 'v' and not coalesce(reloptions::text ~ 'security_invoker=(true|on|1|yes)', false)) and has_table_privilege(rolname, c.oid, 'select') group by 1;
\\echo == Functions that run with owner rights and can be called by these roles
select p.oid::regprocedure as function, string_agg(rolname, ', ') as roles, coalesce(proconfig::text ~ 'search_path', false) as search_path_set from pg_proc p, r
where prosecdef and prorettype <> 'trigger'::regtype and pronamespace = 'public'::regnamespace and has_function_privilege(rolname, p.oid, 'execute') group by p.oid, proconfig;
\\echo == Policies
select tablename, policyname, cmd, roles, qual, with_check from pg_policies order by 1, 3;
\\echo == Constraints not validated
select conrelid::regclass as table, conname from pg_constraint where not convalidated;
\\echo == Invalid indexes
select indexrelid::regclass as index from pg_index where not indisvalid;`;

if (command !== "up" && command !== "down" && docker(["inspect", name]).status !== 0) fail("No test database here. Run `up` first.");

if (command === "up") {
  const supabase = args.includes("--supabase");
  const asked = option("--version");
  const list = docker(["images", "--format", "{{.Repository}}:{{.Tag}}"]);
  if (list.status !== 0) fail(`Docker is not available: ${list.error?.message ?? list.stderr}`);
  const local = list.stdout.split("\n").filter((i) => /^postgres:\d+(\.\d+)?(-alpine[\d.]*)?$/.test(i));
  const major = (image) => Number.parseInt(image.split(":")[1], 10);
  const found = local.filter((i) => !asked || major(i) === Number(asked)).sort((a, b) => major(b) - major(a))[0];
  const image = found ?? `postgres:${asked ?? 17}-alpine`;
  if (!found && !args.includes("--pull")) {
    fail(`${image} is not on this computer. On this computer: ${local.join(", ") || "no Postgres images"}. Use one of those, or ask the user before downloading it (about 110 MB) with --pull.`);
  }
  docker(["rm", "-f", "-v", name]);
  const run = docker(["run", "-d", "--rm", "--name", name, "--network", "none", "--memory", "512m", "-e", "POSTGRES_HOST_AUTH_METHOD=trust", "-e", "PGDATA=/dbdata", "--tmpfs", "/dbdata", image]);
  if (run.status !== 0) fail(run.stderr);
  const pause = new Int32Array(new SharedArrayBuffer(4));
  let ready = false;
  for (let i = 0; i < 120 && !ready; i++) {
    ready = psql("select 1").status === 0;
    if (!ready) Atomics.wait(pause, 0, 0, 250);
  }
  if (!ready) fail("Postgres did not start.");
  if (supabase) {
    const setup = psql(SUPABASE, ["-q"]);
    if (setup.status !== 0) fail(setup.stderr);
  }
  console.log(`Ready: ${image}${supabase ? " with Supabase roles, auth.users, auth.uid() and storage tables" : ""}`);
} else if (command === "apply") {
  const between = option("--between");
  for (const file of args) {
    const run = psql(readFileSync(file, "utf8"), ["-q"]);
    if (run.status !== 0) {
      show(run);
      fail(`FAILED ${file}. Statements before the error may already be applied; run \`up\` before trying again.`);
    }
    console.log(`ok ${file}`);
    if (between) {
      const old = psql(`begin;\n${between}\n;rollback;`, ["-q"]);
      if (old.status !== 0) {
        show(old);
        fail(`BROKEN after ${file}: the --between statements no longer work.`);
      }
      console.log("   --between statements still work");
    }
  }
  const risky = psql(RISKY, ["-qAt"]).stdout.trim();
  if (risky) console.log(`${risky}\nA policy limits rows, not columns. Prove with \`as\` that users cannot set these for themselves, or remove the grant.`);
  const upsert = psql(UPSERT, ["-qAt"]).stdout.trim();
  if (upsert) console.log(`${upsert}\nSearch the code for .upsert( on these tables, and run that statement with \`as\`.`);
} else if (command === "sql") {
  const run = psql(args[0]);
  show(run);
  process.exitCode = run.status;
} else if (command === "as") {
  const [who, ...attempts] = args;
  const role = { anon: "anon", service: "service_role" }[who] ?? "authenticated";
  if (role === "authenticated" && !/^[0-9a-f-]{36}$/i.test(who)) fail("Use anon, service or a user's uuid.");
  const claims = JSON.stringify(role === "authenticated" ? { sub: who, role } : { role });
  for (const sql of attempts) {
    // Always rolled back, so one attempt never affects the next.
    const run = psql(`begin;\nselect set_config('request.jwt.claims', '${claims}', true) \\g /dev/null\nset local role ${role};\n${sql}\n;rollback;`);
    const output = `${run.stdout}${run.stderr}`.split("\n").filter((line) => line && !/^(BEGIN|SET|ROLLBACK)$/.test(line));
    console.log(`> ${sql}\n${output.join("\n")}\n`);
  }
} else if (command === "surface") {
  show(psql(SURFACE, ["-q"]));
} else if (command === "down") {
  docker(["rm", "-f", "-v", name]);
  console.log("Removed.");
} else {
  fail("Commands: up, apply, sql, as, surface, down");
}
