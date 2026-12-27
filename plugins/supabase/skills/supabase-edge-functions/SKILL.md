---
name: supabase-edge-functions
description: Use before writing, changing or deploying a Supabase Edge Function, including Stripe and other webhooks, cron jobs and background work, and when fixing CORS, verify_jwt, 401, 546 or timeout errors.
---

# Supabase Edge Functions

First decide whether you need one. Reading and writing your own data belongs in the database, with policies or an `.rpc()` function. Use an edge function for secrets, outside services and webhooks.

## Who is calling?

| Caller | Check |
| --- | --- |
| A signed-in person | `withSupabase({ auth: 'user' }, …)`. Use `ctx.supabase`, which follows their policies, and `ctx.userClaims.id`. |
| Another service's webhook | Turn off `verify_jwt` for this function in `config.toml`, and verify the service's signature on the **raw** body, before parsing |
| A cron job or your own server | `withSupabase({ auth: 'secret' }, …)` with a secret key on the `apikey` header, and `verify_jwt` off |

`withSupabase` comes from the official `npm:@supabase/server@1`:

```ts
import { withSupabase } from 'npm:@supabase/server@1';
export default {
  fetch: withSupabase({ auth: 'user' }, async (req, ctx) => {
    const { data, error } = await ctx.supabase.from('notes').select('id, title');
    return error ? Response.json({ error: 'Could not load notes' }, { status: 500 }) : Response.json(data);
  }),
};
```

`auth: 'user'` rejects projects that still sign tokens with the old shared secret. There, or in a function that already does it by hand, create the client with the caller's `Authorization` header and check `auth.getUser()`. Use separate functions for different kinds of caller. In Deno, verify Stripe with `constructEventAsync`; the synchronous version fails.

**`ctx.supabaseAdmin`, or any client with the secret key, skips every policy.** Use it only after you know who is calling and have checked that they may touch that record. Take their id from the verified token, not from the body. `verify_jwt` alone proves only that some valid token was sent.

## Make it dependable

- **Webhooks repeat.** Save the event id under a unique constraint first, and return 200 if it was there already. Return an error when your work fails, so the sender tries again.
- **Answer fast.** Hand slow work to `EdgeRuntime.waitUntil(…)` or, if it must not be lost, to a queue table.
- **Give every outside `fetch` a deadline** with `AbortSignal.timeout(ms)`.
- **CORS:** answer `OPTIONS` before any other check, and send the same headers on success **and** error. A missing header on an error shows up in the browser as a CORS problem and hides the real one. Name your own site as the origin when the function uses the caller's session.
- **Database connections:** prefer supabase-js. With a direct driver, use the transaction pooler (port 6543), one connection, and prepared statements off.
- Return a short message, and log the detail with a request id. Never log tokens.
- Pin dependency versions, and keep one shared folder, `_shared/`, for CORS and client helpers.

Set secrets with `supabase secrets set`, and let the user type the values.

For limits on time, memory and size, read `https://supabase.com/docs/guides/functions/limits.md`.

## Before you finish

Run it with `supabase functions serve` and try: no token, another person's record, a browser preflight, a bad signature, and the same webhook twice. Say which of these you ran. Leave the deploy command for the user.
