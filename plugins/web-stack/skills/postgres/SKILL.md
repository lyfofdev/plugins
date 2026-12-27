---
name: postgres
description: Use when designing Postgres tables, writing or reviewing SQL queries, adding indexes, fixing slow queries, or changing the schema of a live database, including renames, new constraints, backfills and lock or timeout problems.
---

# Postgres and SQL

## Check first

Find the server version, the table sizes, and whether the old app keeps running during a deploy. Follow the project's migration tool and naming. If you cannot find sizes, treat the table as large.

## Tables

- `bigint generated always as identity`, or `uuid` for ids created elsewhere (`uuidv7()` from version 18). `timestamptz` for times, `numeric` or integer cents for money, `text` with a check for short lists that change.
- `not null` unless "unknown" means something. A check passes when the value is null.
- Index each foreign key column that you join or delete by; Postgres does not do it for you.
- Uniqueness that ignores case: a unique index on `lower(email)`. One null at most: `unique nulls not distinct` (15+).

## Queries that look right and are wrong

| Trap | Do this |
| --- | --- |
| Joining two "many" tables, then summing: totals multiply | Sum each in its own subquery, then join |
| `not in (select …)` with a null inside: returns nothing | `not exists` |
| A `where` on the right side of a `left join`: drops the unmatched rows | Put the condition in `on` |
| "Per day" from `timestamptz`: uses the session's time zone | `(at at time zone 'Asia/Kolkata')::date`, and `generate_series` for empty days |
| `between` on times: includes the next midnight | `>= start and < end` |
| Top N with ties | `fetch first 3 rows with ties`, or `rank()` |
| Paging without a unique order: rows repeat or vanish | `order by created_at, id`, and continue from the last row instead of `offset` |
| Read, then write, with two callers | One statement, `on conflict`, or `for update` |

Pass values as parameters. Pick the columns you need.

## Slow queries

Run `explain (analyze, buffers)` on realistic data before changing anything, and again after. It runs the statement, so wrap writes in a transaction and roll back. In a multi-column index, put equality columns first, then the range or sort column. Before adding an index, look for one that already covers it. In row level security policies, write `(select auth.uid())` so it runs once.

## Changing a live table

Put `set lock_timeout = '5s';` at the top of each file, and be ready to retry. Keep each step in its own file.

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
- Tell the user what is left for the next release.

## Before you finish

**REQUIRED:** use the `db-check` skill to run migrations and new functions on a throwaway database. For a query, run it there against a few rows that include nulls, duplicates and ties.
