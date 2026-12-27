---
name: postgres-migrations
description: Use before writing any migration that changes an existing Postgres table, including new required columns, renames, type changes, constraints, foreign keys, indexes and backfills, and when fixing lock, timeout or downtime problems.
---

# Changing a live Postgres table

Find the server version, the table sizes, and whether the old app keeps running during a deploy. If you cannot find sizes, treat the table as large. Follow the project's migration tool and naming.

**Why a tiny change can stop everything:** `alter table` waits for the oldest running query, and every new query then waits behind it. So put `set lock_timeout = '5s';` at the top of each file, and be ready to retry. A failed attempt costs seconds; a waiting one is an outage. Keep each step in its own file, and never mix a backfill with a schema change.

| Change | Safe way |
| --- | --- |
| New required column | `add column … not null default <constant>` is instant. Keep the default while the old app runs. |
| Index | `create index concurrently`, outside a transaction. A failed build leaves an invalid index: drop it, then retry. |
| Foreign key or check | `add constraint … not valid`, then `validate constraint` in a separate step |
| Not null on an existing column | Validate a `check (col is not null)`, then `set not null`, then drop the check |
| Rename or change type | Add the new column, keep both in sync with a trigger, backfill, move the app over, and drop the old one **in a later release**. A plain rename breaks the running app. |
| Backfill | Batches by primary key with a commit after each, outside a transaction |

- Look for bad rows first: orphans, duplicates, values outside the new list. Report what you would do with them.
- `create or replace procedure p(n int default 5000)` is dropped with `drop procedure p(int)`. Leaving out the type fails.
- Before running it, look for long transactions in `pg_stat_activity`, and pick a quiet time for the large steps.
- Say how to undo each step. After a column is dropped, only a backup brings it back.
- Tell the user what is left for the next release.

## Before you finish

**REQUIRED:** use the `db-check` skill to run the migrations on a throwaway database, with the old app's real queries between the files. If it is not installed, say that the SQL is untested and that `npx skills add lyfofdev/plugins --skill db-check` adds it.
