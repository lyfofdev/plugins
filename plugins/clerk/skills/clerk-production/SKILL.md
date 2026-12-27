---
name: clerk-production
description: Use before taking a Clerk app live or moving to production keys, and when fixing Clerk 429 rate limits, azp warnings, stale roles or metadata, large session cookies, slow currentUser calls or sign-in that works only locally.
---

# Clerk in production

## Going live

A production instance is separate from development. **Users, SSO connections, integrations and paths do not copy over.** The user does these in the Clerk dashboard:

1. Create the production instance and add the DNS records. Behind Cloudflare, set the Clerk record to "DNS only", or the check fails.
2. Add their own OAuth credentials for each social sign-in. Development uses shared ones.
3. Set `pk_live_…` and `sk_live_…` in the host's settings, and add the webhook endpoint again with its new secret.

Keep all environments' keys apart. A live publishable key with a test secret gives endless redirects.

## Set allowed origins

```js
export default clerkMiddleware({ authorizedParties: ['https://example.com', 'https://www.example.com'] });
```

Without this, an app on another subdomain can use a cookie meant for yours. List every real address, including preview addresses, or those people are signed out. Read them from configuration, and do the same in every service that verifies Clerk tokens.

## Rate limits and speed

| Call | Cost |
| --- | --- |
| `auth()` | Reads the token. No request to Clerk. Use it everywhere. |
| `currentUser()`, `clerkClient()` | A request to Clerk, counted against the limit of the **whole app** |

- As of December 2026 the backend limit is 2,000 requests per 10 seconds in production and 100 in development. On a 429, wait for `Retry-After`.
- Need a name or role on every page? Add a small custom claim to the session token. Keep all custom claims under about 1.2 KB, because the token travels in a cookie.
- For a list of people, use one `getUserList({ userId: ids })`, not one request each.

## What can be out of date

Session tokens last about a minute. After a role, plan or metadata change, the old value stays until the token refreshes. Call `getToken({ skipCache: true })` in the browser when the person must see it at once, and ask the backend before serious actions.

Clocks matter: "token expired" or "not active yet" on one server usually means its clock is wrong.

## If Clerk is unreachable

Verifying with `CLERK_JWT_KEY` needs no network request. Existing sessions still need Clerk to refresh. Show a clear message instead of a redirect loop, and never skip the check.

## Before you finish

Search the code for `currentUser(` and `clerkClient(` in layouts, loops and the proxy, and report each. List the dashboard steps still open for the user.
