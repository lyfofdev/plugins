---
name: supabase-security
description: Use before writing any Supabase SQL that creates or changes tables, row level security policies, grants, views or functions, and when fixing "new row violates row-level security policy", "infinite recursion detected in policy", "permission denied" or 42501.
---

# Supabase table security

The browser talks to the database directly, so grants and policies are the security, not the app code.

If `supabase/schemas/` exists, edit the schema files and generate the migration. Otherwise create one with `supabase migration new <name>`.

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
- New tables used to be reachable through the API automatically. That now depends on a project setting and is moving to opt-in, so write the grants yourself.
- Give the owner column `default auth.uid()` so clients need not send it.
- `to authenticated` alone lets in every signed-in user, including anonymous sign-ins. Always add the ownership condition. It replaces `auth.role() = 'authenticated'`.
- An update also needs a select policy, or it changes nothing and reports no error.
- Use `app_metadata` for authorization. Users can edit their own `user_metadata`.
- **Views** need `with (security_invoker = true)`.
- **Two policies that read each other's tables** cause infinite recursion. Move one lookup into a function.

## Functions

**`security definer` functions skip every policy.** Use them for lookups inside policies and for checked actions such as invitations. Put helpers in a schema that is not exposed, add `set search_path = ''`, and revoke execute from `public` and `anon`. Write the check so that no answer means no: `if not coalesce(private.has_role(team, '{owner,admin}'), false) then raise …`. A stranger's role is null, and `null not in ('owner', 'admin')` does not raise.

## Before you finish

An error such as 42501 means a missing grant or policy. Add the narrow one that is missing; turning security off or adding `using (true)` exposes the table.

**REQUIRED:** use the `db-check` skill to test any change to tables, policies, grants, views or functions. If it is not installed, say that the SQL is untested and that `npx skills add lyfofdev/plugins --skill db-check` adds it.
