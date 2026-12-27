---
name: clerk
description: Use when adding or changing Clerk authentication, such as sign-in pages, route protection, organizations and roles, server actions, webhooks that sync users, or Clerk with Supabase, and when fixing Clerk redirects, missing sessions, webhook failures or build errors after an upgrade.
---

# Clerk

Clerk's API changed in its current release ("Core 3"), and older examples are everywhere. Check the installed version before writing code.

## Check first

| Package | Older (Core 2) | Current |
| --- | --- | --- |
| `@clerk/nextjs` | 5, 6 | 7 |
| React | `@clerk/clerk-react` 5 | `@clerk/react` 6 |
| Expo | `@clerk/clerk-expo` 2 | `@clerk/expo` 3 |

Core 2 support ends in January 2027. Keep a project on its version unless asked to upgrade.

| Older | Current |
| --- | --- |
| `<SignedIn>`, `<SignedOut>` | `<Show when="signed-in">`, `<Show when="signed-out">` |
| `<Protect role="…">` | `<Show when={{ role: 'org:admin' }}>`, or `permission`, `plan`, `feature` |
| `createRouteMatcher` deciding what is protected | `await auth.protect()` inside each page, route and action |

If a project already uses `createRouteMatcher`, keep it working and mention that it is deprecated.

For anything not covered here, read the current page: add `.md` to any `https://clerk.com/docs/…` address.

## Next.js

`proxy.js` (`middleware.js` on Next.js 15 and earlier) only lets Clerk read the session:

```js
import { clerkMiddleware } from '@clerk/nextjs/server';
export default clerkMiddleware();
export const config = {
  matcher: [
    '/((?!_next|[^?]*\\.(?:html?|css|js(?!on)|jpe?g|webp|png|gif|svg|ttf|woff2?|ico|csv|docx?|xlsx?|zip|webmanifest)).*)',
    '/(api|trpc)(.*)',
  ],
};
```

- **Pages:** `await auth.protect()` first, in every protected page. A layout check is not enough, because layouts do not run again on each navigation.
- **Server actions and routes** are public endpoints, so each checks for itself:

```js
const { userId, orgId } = await auth.protect({ role: 'org:admin' });
await db.projects.delete({ id, orgId }); // the organization is part of the query
```

- **Every query for organization data includes `orgId` from `auth()`**, never an id sent by the browser. A role check alone lets an admin of one organization change another's records.
- `<Show>` only hides interface. The server check is what protects data.

**If the Next config has `cacheComponents: true`** (the default for new apps), the build fails when a session is read outside `<Suspense>`:

- Wrap server-rendered `<Show>`, and any component that calls `auth()` to display something, in `<Suspense>`. In a header, one boundary around both `<Show>` blocks is enough.
- Wrap `<SignIn />` and `<SignUp />` on catch-all pages in `<Suspense>`.
- A page that starts with `auth.protect()` stays as it is, with a `loading.jsx` beside it.
- Read `auth()` outside `'use cache'` functions and pass the id in.

## Webhooks

- Verify with `verifyWebhook(req)` from `@clerk/nextjs/webhooks` (or your framework's package). It reads `CLERK_WEBHOOK_SIGNING_SECRET`. In Express, that route needs `express.raw({ type: 'application/json' })`.
- Leave the route without a login check; the signature is the check.
- Deliveries repeat and can arrive out of order. Upsert by Clerk's id, and handle `user.updated` and `user.deleted` as well as `user.created`.
- Return an error status when saving fails, so Clerk retries.
- A new user can reach your app before the webhook does. Handle a missing row.

## Before you finish

Run the build. Then list for the user what only they can do in the Clerk dashboard: enable organizations, add the webhook endpoint, and set the keys. Write variable names in `.env.example`, and leave real keys to them.
