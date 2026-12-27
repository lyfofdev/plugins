---
name: postgres-tables
description: Use before creating Postgres tables or choosing column types, primary keys, foreign keys, unique rules, checks or defaults.
---

# Postgres tables

Find the server version, and follow the project's naming and migration tool.

| For | Use |
| --- | --- |
| Id | `bigint generated always as identity`, or `uuid` for ids created elsewhere (`uuidv7()` from version 18) |
| Time | `timestamptz`. Use `date` for birthdays and other calendar days. |
| Money | `numeric`, or integer cents, with a currency column if there can be more than one |
| Text | `text`, with a check if the length matters |
| Short list that changes | `text` with a check, or a lookup table |
| Loose data | `jsonb`, only for parts you rarely filter by |

- **`not null` unless "unknown" means something.** A check passes when the value is null.
- **Let the database hold the rules:** foreign keys, unique constraints and checks catch what two simultaneous requests get past app code.
- **Index each foreign key column** that you join or delete by. Postgres does not do it for you.
- **Choose what a delete does.** `on delete cascade` suits parts of a whole. Keep the default for records such as orders and payments.
- **Unique, ignoring case:** a unique index on `lower(email)`.
- **One null at most:** `unique nulls not distinct` (15 and later). A plain unique constraint allows many nulls.
- **Unique among rows that are not deleted:** a unique index with `where deleted_at is null`.
- **No overlapping bookings:** an exclusion constraint on a range, not a query before the insert.
- For a table joining two others, use both ids as the primary key, and index the second one too.

If people reach the tables through Supabase or another direct API, each table also needs grants and row level security.

## Before you finish

**REQUIRED:** use the `db-check` skill to run the SQL on a throwaway database. If it is not installed, say that the SQL is untested and that `npx skills add lyfofdev/plugins --skill db-check` adds it. Try to insert a duplicate, a null and an out-of-range value. Each must fail.
