---
name: postgres-operations
description: Use before running Postgres in production, and when fixing too many connections, pool exhaustion, idle in transaction, blocked queries, bloat, autovacuum, timeouts, disk growth, monitoring, backups or restores.
---

# Postgres operations

## Limits that prevent outages

All of these are off by default. Set them for the app's role, not the whole server:

```sql
alter role app set statement_timeout = '15s';
alter role app set lock_timeout = '5s';
alter role app set idle_in_transaction_session_timeout = '30s';
```

Give reports and migrations their own role with other values. Version 17 adds `transaction_timeout`.

## Connections

- Each one costs memory, and the default limit is 100. **Copies of the app × pool size** must stay below it, with room for migrations and an administrator.
- A small pool is usually faster. Start near twice the number of database cores, for everything together, and measure.
- Serverless or many copies need a pooler such as PgBouncer in transaction mode. There, session settings, `listen` and session advisory locks do not work, and prepared statements need support from the pooler.
- Give the pool a waiting limit, so the app fails quickly instead of hanging.
- Set `application_name` for each service, so you can see who holds what.

## When it is stuck now

Look first. These only read:

```sql
select pid, application_name, state, now() - xact_start as open_for, wait_event_type,
       pg_blocking_pids(pid) as blocked_by, left(query, 80) as query
from pg_stat_activity where datname = current_database() and state <> 'idle' order by xact_start;
```

Find the session at the start of the `blocked_by` chain. It is often `idle in transaction`. Show the user which one it is and what it is doing, and let them approve `pg_cancel_backend(pid)`, or `pg_terminate_backend(pid)` if that is not enough. Killing the wrong one can lose work.

## Health

| Watch | Because |
| --- | --- |
| Oldest open transaction | It stops cleanup for the whole database |
| `n_dead_tup` and `last_autovacuum` in `pg_stat_user_tables` | Bloat. Busy large tables need a lower `autovacuum_vacuum_scale_factor`, such as 0.02. Never turn autovacuum off. |
| Age of `datfrozenxid` | Close to two billion, the database stops accepting writes |
| Inactive replication slots | They fill the disk |
| Free disk, connections used, replication delay | The common causes of sudden failure |
| `pg_stat_statements` by total time | Where the load comes from |

`vacuum full` locks the table completely. On a live one, use `pg_repack`.

## Backups

A backup counts only after a restore has worked. Decide how much data may be lost and how long recovery may take. For minutes rather than a day, use continuous archiving (point-in-time recovery). A replica is not a backup: it copies mistakes at once.

## Access

The app's role should not own the tables or be a superuser. Use a separate role for migrations, require TLS, and keep the server off the public internet.

## Before you finish

List what you read from the real server and what you assumed. Leave changes to a live server for the user to approve, each with how to undo it.
