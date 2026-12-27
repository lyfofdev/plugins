---
name: clerk-upgrade
description: Use before upgrading Clerk to Core 3 or @clerk/nextjs 7, and when a build fails because SignedIn, SignedOut or Protect is missing, or createRouteMatcher is deprecated.
---

# Upgrade Clerk

| Package | Older (Core 2) | Current (Core 3) |
| --- | --- | --- |
| `@clerk/nextjs` | 5, 6 | 7 |
| React | `@clerk/clerk-react` 5 | `@clerk/react` 6 |
| Expo | `@clerk/clerk-expo` 2 | `@clerk/expo` 3 |

Core 2 support ends in January 2027. Upgrade when the user asks; otherwise mention the date and keep the project on its version.

| Older | Current |
| --- | --- |
| `<SignedIn>` | `<Show when="signed-in">` |
| `<SignedOut>` | `<Show when="signed-out">` |
| `<Protect role="org:admin">` | `<Show when={{ role: 'org:admin' }}>`, or `permission`, `plan`, `feature` |
| `createRouteMatcher` deciding what is protected | `await auth.protect()` inside each page, route and action |

## Steps

1. Make sure the project builds before you start. Work on a branch.
2. Read the current guide at `https://clerk.com/docs/upgrade` (add `.md` for plain text), and check its Node.js and Next.js requirements against the project.
3. Update every Clerk package together, including themes and localizations.
4. Search the whole project for the names in the table, and for the old package names in imports.
5. Move protection out of `createRouteMatcher` **one route at a time**. Add `auth.protect()` to a page and to its actions, confirm it, and only then remove the pattern. Removing the patterns first leaves pages open.
6. With `cacheComponents: true` in the Next config, wrap server-rendered `<Show>`, `<SignIn />` and `<SignUp />` in `<Suspense>`, or the build fails.

## Before you finish

Run the build. List every route that was protected before, and the check that protects it now. Open one signed out.
