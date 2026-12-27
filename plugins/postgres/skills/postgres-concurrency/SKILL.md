---
name: postgres-concurrency
description: Use before writing code where several requests can change the same Postgres data, including balances, stock, bookings, counters, job queues, webhooks and idempotency keys, and when fixing deadlocks or "could not serialize access".
---

# Postgres concurrency

Code that reads, decides and then writes is correct alone and wrong with two callers. A transaction by itself does not fix this: at the default level, both can read the same old value.

**Pick the first that fits:**

| Need | Use |
| --- | --- |
| Change a number within a limit | One statement: `update account set balance = balance - $1 where id = $2 and balance >= $1 returning balance`. No row back means refused. |
| Only one may exist | A unique constraint and `insert … on conflict` |
| No overlapping bookings | An exclusion constraint on a range (`btree_gist`) |
| The same request must count once | An idempotency key, below |
| Read several things about one row, then change it | `select … for update` on that row first |
| Two people edit one record for minutes | A `version` column: `where id = $1 and version = $2`. No row back means someone else saved. |
| A rule across several rows | `serializable`, and retry the whole transaction on error 40001 |
| One job at a time | `pg_advisory_xact_lock(key)`. The session version breaks behind a transaction pooler. |

Also add a `check (balance >= 0)`. It holds when some other code forgets.

## Idempotency key

Insert the key in the **same transaction** as the work, under a unique constraint: `insert into request_key (key) values ($1) on conflict do nothing returning key`. A row back means do the work and save the answer. No row means return the saved answer. Make the key when the person starts, not on each try, and include who they are.

## A job queue

```sql
update job set status = 'running', attempts = attempts + 1, locked_until = now() + interval '5 minutes'
where id = (
  select id from job
  where status = 'queued' or (status = 'running' and locked_until < now())
  order by id for update skip locked limit 1)
returning *;
```

Commit, do the work, then mark it done. `locked_until` returns jobs from crashed workers, so a job can run twice: make it safe to repeat, and stop after a number of attempts. To add a job together with other data, insert it in the same transaction.

## Locks and deadlocks

- Lock rows in the same order everywhere, for example by id. Retry the whole transaction on error 40P01.
- Keep transactions short. **Never call an outside service inside one:** its slow minute becomes your outage.
- If a payment provider is involved, record the intention, commit, call it with an idempotency key, then record the result.

## Before you finish

Prove it with real parallel calls, for example 20 at once with `Promise.all`, against a throwaway database. Check the final total, not only that nothing failed. The `db-check` skill, if installed, provides a database. If you did not run this, say so.
