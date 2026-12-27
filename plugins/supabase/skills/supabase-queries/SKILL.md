---
name: supabase-queries
description: Use before writing supabase-js code that reads or writes data, including select, insert, upsert, rpc, joins, paging and realtime, and when results are empty, stop at 1,000 rows or fail without an error.
---

# Supabase queries

- **Check `error` on every call.** supabase-js returns errors instead of throwing them: `const { data, error } = await …`.
- **An empty result is often a policy.** Row level security hides rows without an error. An update or delete that matches no visible row also reports success, so add `.select()` and check that something came back.
- **Results stop at 1,000 rows by default.** Page with `.range(from, to)` and an order that ends in a unique column. For totals, use `.select('*', { count: 'exact', head: true })`.
- **Pick columns:** `.select('id, title, author:profiles(name)')` joins in one request, in place of one request per row.
- `.single()` is an error when there is no row. Use `.maybeSingle()` if none is normal.
- **`.upsert()` writes every column you send,** including `id`, so each needs insert and update permission. Set `onConflict` to the unique column you mean.
- **Several writes that belong together** go in one database function called with `.rpc()`. Separate calls can stop halfway.
- **Read, then write** loses updates when two people act at once. For counters and balances, use a function with one `update … set n = n + 1`.
- Text from a user inside `.or()` or `.filter()` strings can change the filter. Use separate methods such as `.eq()` and `.ilike()`.
- Generate types with `supabase gen types typescript`, and pass them to `createClient<Database>()`.
- **Realtime:** follow the same policies, remove the channel when the screen closes, and load the data again after reconnecting.

## When a query returns nothing

1. Print `error`.
2. Check who is calling. A server client without the person's cookies is signed out.
3. Look for a select policy and a select grant on the table.

Fix the missing policy or grant. Switching to the secret key hides the problem and skips all security.

## Before you finish

Run each query as the real kind of user, not with the secret key, including one who should get nothing.
