---
name: supabase-auth
description: Use before adding or changing Supabase sign-in, sessions, protected pages, @supabase/ssr or API keys, and when sessions vanish, getSession warns or users see each other data.
---

# Supabase sign-in and keys

Check the versions of `@supabase/supabase-js` and `@supabase/ssr`. For a feature you are unsure of, read the current page: add `.md` to any `https://supabase.com/docs/…` address.

| Older | Current |
| --- | --- |
| `anon` key in the browser | `sb_publishable_…` |
| `service_role` key on the server | `sb_secret_…` |
| `getSession()` to check who someone is on a server | `getClaims()`, or `getUser()` for a fresh record |
| `@supabase/auth-helpers-*` | `@supabase/ssr` |

The old keys are being retired in early 2027. A secret key skips every policy: never put it in browser code or in a variable that starts with `NEXT_PUBLIC_` or `VITE_`.

## Server-rendered apps

- **Create a new client for each request.** One shared client mixes up people's sessions.
- Give `createServerClient` cookie functions `getAll` and `setAll`, not single-cookie versions.
- Refresh the session in the proxy or middleware by calling `getClaims()` right after creating the client. Return the **same response** the cookies were written to, or people are signed out at random.
- "Refresh Token Not Found" in the logs usually means two requests refreshed at once, or the new cookies never reached the browser. Treat it as signed out, and check the point above before anything else.
- Do not call other Supabase functions with `await` inside `onAuthStateChange`. It can freeze the client. Start them after the callback returns.
- Keep responses that set cookies out of shared caches and CDNs.
- Check the person again in each server action and route. The proxy is only a quick redirect.

## Authorization

- Signed in is not the same as allowed. Row level security decides which rows a person reaches.
- Decide roles from `app_metadata` or a table. Users can edit their own `user_metadata`.
- A role inside the token stays until it refreshes, so check the table for anything sensitive.
- After sign-in, redirect only to paths on your own site, not to any address in the link.

## Before you finish

Sign in as two people in two browsers and confirm each sees only their own data. Tell the user which redirect addresses to add in the Supabase dashboard, and let them set the real keys.
