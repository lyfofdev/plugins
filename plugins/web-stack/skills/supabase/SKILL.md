---
name: supabase
description: Use when working with Supabase, including tables and row level security, supabase-js queries, auth in server-rendered apps, storage, edge functions, API keys or the Supabase CLI, and when fixing 42501, "row-level security", empty results or CLI v3 errors.
---

# Supabase

The browser talks to the database directly, so grants and policies are the security, not the app code.

## Check first

- Versions of `@supabase/supabase-js`, `@supabase/ssr` and `supabase --version`.
- `supabase/schemas/` present: edit the schema files and generate the migration. Otherwise create one with `supabase migration new <name>`.
- For a feature you are unsure of, read the current page: add `.md` to any `https://supabase.com/docs/…` address. Breaking changes are listed at `https://supabase.com/changelog.md`.

## What changed recently

| Older | Current |
| --- | --- |
| `anon` and `service_role` keys | `sb_publishable_…` in the browser, `sb_secret_…` on the server. The old keys are being retired in early 2027. |
| New tables always reachable through the API | Depends on a project setting, and is moving to opt-in. Write the grants yourself. |
| CLI commands reach the linked project | CLI v3 uses the local stack. A hosted project needs `--remote`, and asks first. Leave `--yes` for the user to approve. |
| `[inbucket]` in `config.toml` | `[local_smtp]` |
| `auth.role() = 'authenticated'` | `to authenticated` on the policy |
| `getSession()` to check who someone is on a server | `getClaims()`, or `getUser()` for a fresh record |

## Every table

```sql
alter table public.notes enable row level security;
revoke all on public.notes from anon, authenticated;
grant select, delete on public.notes to authenticated;
grant insert (id, title, body), update (id, title, body) on public.notes to authenticated;
create policy "own notes" on public.notes for all to authenticated
  using (owner_id = (select auth.uid())) with check (owner_id = (select auth.uid()));
create index on public.notes (owner_id);
```

- **Policies choose rows; grants choose columns.** Leave plan, credits, role and staff columns out of the write grants. If the app calls `.upsert()`, every column it sends, including `id`, needs both insert and update.
- Give the owner column `default auth.uid()` so clients need not send it.
- `to authenticated` alone lets in every signed-in user, including anonymous sign-ins. Always add the ownership condition.
- An update also needs a select policy, or it changes nothing and reports no error.
- Use `app_metadata` for authorization. Users can edit their own `user_metadata`.
- **Views** need `with (security_invoker = true)`.
- **Two policies that read each other's tables** cause infinite recursion. Move one lookup into a function.

**`security definer` functions skip every policy.** Use them for lookups inside policies and for checked actions such as invitations. Put helpers in a schema that is not exposed, add `set search_path = ''`, and revoke execute from `public` and `anon`. Write the check so that no answer means no: `if not coalesce(private.has_role(team, '{owner,admin}'), false) then raise …`. A stranger's role is null, and `null not in ('owner', 'admin')` does not raise.

## Other parts

- **Storage:** a public bucket serves every file to anyone with the link. Policies go on `storage.objects`, usually matching the first folder to the user's id. Replacing a file needs insert, select and update.
- **Edge functions** with a secret key skip policies: verify the caller, then check they may see that record.
- **Queries:** check `error` on every call. Results stop at 1,000 rows by default, so page with `.range()` and a fixed order.
- **Server rendering:** create a new client for each request, and keep responses that set cookies out of shared caches.

## Before you finish

An error such as 42501 means a missing grant or policy. Add the narrow one that is missing; turning security off or adding `using (true)` exposes the table.

**REQUIRED:** use the `db-check` skill on any change to tables, policies, grants, views or functions.
