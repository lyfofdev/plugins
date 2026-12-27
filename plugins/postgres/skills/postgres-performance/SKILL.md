---
name: postgres-performance
description: Use before adding or removing Postgres indexes, and when a query or page is slow, reading EXPLAIN output, or dealing with sequential scans or high database load.
---

# Postgres performance

**Measure first.** Run `explain (analyze, buffers)` on realistic data before changing anything, and again after. It runs the statement, so wrap writes in a transaction and roll back. A test table with ten rows proves nothing: Postgres ignores indexes on small tables.

If you do not know which query is slow, look in `pg_stat_statements` for the most total time, not only the slowest single run.

## Reading the plan

| It shows | Usually |
| --- | --- |
| Estimated and actual rows far apart | Old statistics. Run `analyze` on the table. |
| `Seq Scan` with many "Rows Removed by Filter" | A missing index. A scan that returns most of the table is fine. |
| A step with a high `loops` count | An index missing on the joined column |
| `Sort Method: external merge` | The sort spilled to disk. Use an index in that order, or fetch fewer rows. |
| Every query fast, page slow | One query per row from the app. Fetch them together. |

## Indexes

- In a multi-column index, put equality columns first, then the range or sort column.
- Before adding one, look for one that already covers it: `(a, b)` also serves `a`. Each index slows down writes.
- `where lower(email) = …` needs an index on `lower(email)`. `like '%word%'` needs `pg_trgm`.
- For a small, often-read part of a table, add `where status = 'pending'` to the index.
- On a live table, use `create index concurrently`, outside a transaction. A failed build leaves an invalid index: drop it, then retry.
- In row level security policies, write `(select auth.uid())` so it runs once, and index the column it is compared with.

## Other causes

- Deep `offset` reads and throws away every earlier row. Continue from the last row instead.
- Many short-lived connections, as with serverless functions, need a pooler.
- A transaction left open blocks cleanup and other changes. Look for `idle in transaction` in `pg_stat_activity`.

## Before you finish

Report the time and plan before and after, and the size of the data you tested on. If you could not run it, call the change a guess.
