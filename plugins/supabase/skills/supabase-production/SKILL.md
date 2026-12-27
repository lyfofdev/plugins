---
name: supabase-production
description: Use before launching a Supabase project or choosing its connection string or pooler, and when fixing too many connections, prepared statement errors, slow policies, missing sign-up emails, auth rate limits, backups or paused projects.
---

# Supabase in production

## Which connection

| Code runs in | Use |
| --- | --- |
| Browser or mobile app | supabase-js, never a connection string |
| Serverless or edge functions | Shared pooler, transaction mode, port 6543 |
| A long-running server | Direct connection, or session mode on port 5432 if the network has only IPv4 |
| Migrations, `pg_dump` | Direct connection |

In serverless code, create the database client once outside the handler with a pool of 1, and turn off prepared statements for the shared pooler: `prepare: false` in postgres.js. "Prepared statement already exists" and "too many connections" both come from getting this wrong. Transaction mode also loses session settings between statements.

## Policies that stay fast

- Write `(select auth.uid())`, name the role with `to authenticated`, and index the columns a policy compares.
- Look up membership in a `security definer` helper that returns the caller's team ids. A join inside a policy runs for each row.
- Add the same filter to the query (`.eq('team_id', id)`), even though the policy already limits it.
- Measure as a real user, not as `postgres`, because the owner skips policies.

## Launch list

| Area | Do | Who |
| --- | --- | --- |
| Security | Run the Security and Performance Advisors and settle each finding | Both |
| Keys | New `sb_publishable_` and `sb_secret_` keys, with the old ones disabled after the move | User |
| Email | Own SMTP server. The built-in one sends only a few an hour, so sign-ups fail silently at launch. Then raise the sign-up limit, 30 an hour at first. | User |
| Email links | Corporate scanners open links and use them up. Offer a code to type instead. Turn off link tracking. | Both |
| Abuse | CAPTCHA on sign-up, sign-in and reset | User |
| Backups | Point-in-time recovery if losing a day of data matters. **Practise a restore.** Stored files are not in database backups. | User |
| Plan | Free projects pause when unused | User |
| Access | Two-factor for everyone in the organization, more than one owner, database network limits | User |
| Load | A load test on a staging project | Both |

Numbers are as of December 2026. Current ones: `https://supabase.com/docs/guides/deployment/going-into-prod.md`.

**REQUIRED:** use the `db-check` skill to attack the tables, policies and functions before launch. If it is not installed, say that this was not tested and that `npx skills add lyfofdev/plugins --skill db-check` adds it.

## Before you finish

Give the user a table with each row marked done, not done or cannot tell. Do not mark dashboard settings as done unless you saw them.
