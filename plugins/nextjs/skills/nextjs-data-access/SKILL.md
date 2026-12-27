---
name: nextjs-data-access
description: Use before adding database queries or data loading to a Next.js app or passing data to client components, and when fixing leaked fields or secrets, scattered permission checks or slow request waterfalls.
---

# Next.js data access

**Everything passed to a client component is sent to the browser,** including fields the component never shows. `<Profile user={row} />` can publish a password hash.

Check `next` in `package.json`. For any API you are unsure of, read the matching page in `node_modules/next/dist/docs/`, which describes the installed version.

## Choose one approach for the project

| Project | Approach |
| --- | --- |
| New, or the app owns its database | A data access layer: one server-only folder, the only place that queries |
| A separate backend exists | Call its API from server components, and let it decide permissions |
| Throwaway prototype | Queries in components |

Follow what the project already does, and avoid mixing them.

## A data access layer

```js
// lib/data/projects.js
import 'server-only';
import { cache } from 'react';

export const getCurrentUser = cache(async () => { /* read and verify the session */ });

export async function getProject(id) {
  const user = await getCurrentUser();
  if (!user) return null;
  const row = await db.projects.findFirst({ id, teamId: user.teamId });
  return row && { id: row.id, name: row.name };   // only what the screen needs
}
```

- `import 'server-only'` turns an accidental import from a client component into a build error.
- Each function finds the current user itself, checks permission, and returns a small new object. Pages and actions cannot forget the check.
- `cache()` from React shares one lookup within a single request. It keeps nothing between requests.
- Read secrets only here. Any variable named `NEXT_PUBLIC_…` is copied into the browser bundle at build time.
- Someone else's record and a missing one give the same answer, so ids cannot be probed.

## Speed

- Start independent loads together with `Promise.all`. One `await` after another adds up the waits.
- Put slow parts in their own component inside `<Suspense>`, so the rest appears first.
- One query for a list, not one per row.
- Call the function directly from a server component. Fetching your own route handler adds a round trip and loses the session.

## Client components

Put `'use client'` as low as possible, on the button and not the page. A server component can still be passed through as `children`.

## Before you finish

Run `next build`. Then view the page source as a normal user and search it for a private field name. Request another team's record by id, and confirm it looks missing.
