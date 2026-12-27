---
name: clerk-protect-routes
description: Use before protecting any page, API route or server action with Clerk or reading the current user, and when fixing Clerk redirects, missing sessions or createRouteMatcher warnings.
---

# Protect routes with Clerk

Check the version of `@clerk/nextjs` (or the Clerk package in use) first. This describes the current release, version 7, also called Core 3; Clerk's older examples differ. For anything not covered, add `.md` to any `https://clerk.com/docs/…` address.

Protect each thing where it runs. The proxy file only lets Clerk read the session:

| What | How |
| --- | --- |
| Page | `await auth.protect()` as the first line of **every** protected page |
| Role or permission | `await auth.protect({ role: 'org:admin' })` or `{ permission: 'org:projects:delete' }` |
| Server action | The same call as its first line. It is a public endpoint, whatever page shows the button. |
| Route handler | `const { userId } = await auth()`, and return 401 when it is missing |
| Part of a page | `<Show when="signed-in">`, `<Show when={{ role: 'org:admin' }}>`. This only hides interface. |

Import `auth` from `@clerk/nextjs/server`.

- A check in a layout is not enough, because layouts do not run again on each navigation.
- Signed in is not the same as allowed. Put `userId` or `orgId` from `auth()` in the query, never an id sent by the browser.
- If the project already uses `createRouteMatcher`, keep it working and mention that it is deprecated. New code uses the calls above.

## With `cacheComponents: true` (the default for new Next.js 16 apps)

- A page that starts with `auth.protect()` stays as it is, with a `loading.jsx` beside it.
- A component that calls `auth()` only to display something goes inside `<Suspense>`, or the build fails.
- Read `auth()` outside `'use cache'` functions and pass the id in.

## If a session is missing

Check that the proxy file has the right name for the Next.js version (`proxy.js` from 16, `middleware.js` before), sits beside `app` (inside `src` if you use it), and that its matcher includes the route.

## Before you finish

Run the build. Search for every page, route and action under the protected area, and list which check each one has.
