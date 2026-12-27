---
name: supabase-cli
description: Use before running Supabase CLI commands or creating, generating or pushing migrations, and when linking projects, changing config.toml, setting up CI deployment or fixing errors after moving to CLI v3.
---

# Supabase CLI and migrations

Run `supabase --version` and check for a version pinned in `package.json`. Breaking changes are listed at `https://supabase.com/changelog.md`.

| Before version 3 | Version 3 |
| --- | --- |
| Commands reach the linked project | Commands use the local stack. A hosted project needs `--remote`, and asks first. |
| `[inbucket]` in `config.toml` | `[local_smtp]` |

**A command with `--remote` changes the real project.** Say which project it reaches, and leave the confirmation (`--yes`) for the user to approve. `supabase db reset` deletes all data in the database it points at.

## Migrations

- If `supabase/schemas/` exists, edit the schema files and generate the migration. Otherwise create one with `supabase migration new <name>`.
- Read a generated migration before using it. A renamed column shows up as a drop and an add, which loses the data.
- Never edit a migration that has already run elsewhere. Add a new one.
- A migration made with `db pull` or `db diff` can miss grants and policies. Compare it with the live project before you rely on it.
- Send migrations to production from CI after review, not from a laptop. Keep separate projects for staging and production, and check which one is linked first.
- After changing the schema, generate the types again with `supabase gen types typescript`.

**REQUIRED:** use the `db-check` skill to test each migration before it is pushed. If it is not installed, say that the SQL is untested and that `npx skills add lyfofdev/plugins --skill db-check` adds it.

## Before you finish

List what you ran locally, and the exact commands left for the user to run against the hosted project.
