---
name: clerk-organizations
description: Use before writing any code with Clerk organizations, teams, roles, permissions or multi-tenant data, including admin-only pages and actions, and when one customer could see another customer data.
---

# Clerk organizations

Check the version of `@clerk/nextjs` (or the Clerk package in use) first. This describes the current release, version 7, also called Core 3; Clerk's older examples differ. For anything not covered, add `.md` to any `https://clerk.com/docs/…` address.

**Every query for organization data includes `orgId` from `auth()`,** never an id sent by the browser. A role check alone lets an admin of one organization change another's records:

```js
'use server';
import { auth } from '@clerk/nextjs/server';

export async function deleteProject(id) {
  const { orgId } = await auth.protect({ role: 'org:admin' });
  return db.projects.delete({ id, orgId }); // the organization is part of the query
}
```

- **Pages:** `await auth.protect({ role: 'org:admin' })` on the first line of every admin page. A layout check is not enough.
- **Interface:** `<Show when={{ role: 'org:admin' }}>` hides a button. It does not protect the action behind it. On version 6 or earlier this is `<Protect role="org:admin">`.
- **No active organization:** `orgId` is empty for people who belong to none or have not chosen one. Send them to `<OrganizationSwitcher />` or `<OrganizationList />`, and never run the query without it.
- **Roles or permissions:** prefer a permission such as `org:projects:delete` when several roles may do something. Built-in roles are `org:admin` and `org:member`; the rest are created in the dashboard.
- **Roles in the session can be about a minute old.** Before something serious, such as deleting the organization or moving money, ask Clerk's backend for the current membership.
- **Second lock:** where the database supports it, add row level security on `orgId`, so one forgotten filter does not expose every customer.
- **Storage:** save `orgId` on each record when it is created, and index it.
- **Cached functions:** read `auth()` outside `'use cache'` and pass `orgId` in, or organizations can share a cached answer.
- With `cacheComponents: true`, wrap `<Show>` and the organization components in `<Suspense>`, or the build fails.

## Before you finish

Run the build. Then check each read and write: could an admin of organization A reach a record of organization B by changing an id? Tell the user to enable organizations in the Clerk dashboard, and to create any role or permission you used.
