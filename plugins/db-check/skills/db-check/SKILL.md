---
name: db-check
description: Use before finishing any Postgres or Supabase migration, row level security policy, grant, SECURITY DEFINER function or view, when fixing "row-level security policy" or "permission denied" errors, and before deploying or launching a database change.
argument-hint: "[migration files, or what to check]"
---

# Database check

SQL that reads correctly can still crash halfway through a deploy or let a stranger in. Run it on a throwaway database and try to break it before calling it done.

`scripts/db.mjs` in this skill's folder starts a Postgres container with no network, so it cannot reach a real database. Run it from the project root. Type its path out in every command, because shell variables and loops often trigger permission prompts:

| Command | What it does |
| --- | --- |
| `node <skill>/scripts/db.mjs up --supabase` | Fresh database. Leave out `--supabase` for plain Postgres. Add `--version 17` to match production; it asks before downloading. |
| `… apply <files in order>` | Runs migrations, stops at the first error, and prints `CHECK` for money, plan and role columns that users can write, and for columns where an upsert would fail |
| `… apply --between "<sql>" <files>` | Also runs this SQL after every file and undoes it |
| `… sql "<sql>"` | Runs as the database owner and keeps the result |
| `… as <anon, service or a user's uuid> "<sql>" "<sql>"` | Runs each statement as that Supabase caller and undoes it |
| `… surface` | Lists what `anon` and `authenticated` can reach |
| `… down` | Removes the database |

If Docker is missing, say the SQL is untested, and give the user the checks below to run. Use only this database, even if the project has a connection string.

## 1. Does it deploy?

Run `up`, then `apply` every migration in order. For a change to an existing database, apply the old migrations, add a few rows with `sql` (include nulls and awkward values), then apply the new ones.

If the old app keeps running during the deploy, pass its real inserts, updates and selects to `--between`, with all the new files in one command. If it prints `BROKEN`, change the migration until it passes: for a rename, add the new column and keep both in sync with a trigger, and leave dropping the old one for a later release. A warning in your reply does not replace this.

After an error, fix the file, run `up` again and start from the first migration.

## 2. Can someone do what they shouldn't?

Do this when the database has row level security or roles. Settle every `CHECK` line from `apply`, then read `surface`:

- **Columns each role may write:** a policy limits rows, not columns. Money, plan, role, staff and owner columns must be missing from the list, or be guarded by a policy or trigger that you attack below.
- **Functions with owner rights:** each one is a public endpoint that skips the policies.
- **Tables with security off, and views that skip policies:** each needs a reason.

Then add two teams or owners with `sql`, and a user for each role plus a stranger who belongs to nothing. With `as`, attempt every one of these that applies:

| Caller | Attempt |
| --- | --- |
| Signed out | Read each table and view, call each function |
| Stranger | Read and change another team's rows, add themselves to it, **call every function with the other team's id and the highest role** |
| Member | Raise their own role, change their own money, plan or staff columns, move a row to another team, write as someone else |
| Admin | Make themselves owner, remove the owner |

**Then prove the app still works.** Search the code for its database calls (`.from(`, `.rpc(`, queries) and run each one as its real caller with exactly the columns the code sends. A Supabase `.upsert()` is `insert … on conflict do update set` every column sent, including `id`, so column grants must allow those columns for update too. An insert that leaves out the owner needs a default such as `auth.uid()`.

An attack failed only if you see an error or zero rows. The stranger matters most: their role lookup returns null, and `if null not in ('owner', 'admin')` does not raise.

## 3. Finish

Fix what you found, rerun from `up`, then run `down`. Tell the user:

1. What you ran, and on which Postgres version.
2. What broke or got through, and the fix.
3. What this could not show: lock times and speed on production-sized tables, existing bad data, and Supabase settings outside the SQL.

When asked only to review, leave the project's files unchanged and report the working attacks, worst first.
