---
name: postgres-queries
description: Use before writing any Postgres SQL query with joins, totals, reports by day, top N, paging or upserts, and when numbers are too high, rows are missing or results change between runs.
---

# Postgres queries

Find the schema before writing: which columns can be null, and which joins can match several rows.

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
| `count(*)` after a `left join`: counts 1 for nothing | `count(right_table.id)` |
| `sum` over no rows: null | `coalesce(sum(x), 0)` |
| Dividing two integers: drops the fraction | `a::numeric / nullif(b, 0)` |

- Pass values as parameters. Text from a user inside the SQL string is an injection. A sort column cannot be a parameter, so choose it from a fixed list.
- Pick the columns you need, not `*`.
- `distinct` that makes duplicates go away often hides a wrong join.
- For an update or delete, run its `where` as a `select` first and check the number of rows.

## Before you finish

Run the query on a few rows that include nulls, duplicates, ties and a customer with nothing. Work out the right answer by hand and compare. The `db-check` skill, if installed, gives you a throwaway database for this. If you could not run it, say so.
