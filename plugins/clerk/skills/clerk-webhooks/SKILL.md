---
name: clerk-webhooks
description: Use before saving or syncing Clerk users or organizations to a database, and when handling user.created, user.updated or user.deleted, or fixing webhook signature or delivery failures.
---

# Clerk webhooks

Use a webhook only if you need your own copy of the data. For the signed-in person, `auth()` and `currentUser()` need no sync.

```js
// app/api/webhooks/clerk/route.js
import { verifyWebhook } from '@clerk/nextjs/webhooks';

export async function POST(req) {
  let event;
  try {
    event = await verifyWebhook(req);
  } catch {
    return new Response('Invalid signature', { status: 400 });
  }
  if (event.type === 'user.created' || event.type === 'user.updated') await upsertUser(event.data);
  if (event.type === 'user.deleted') await deleteUser(event.data.id);
  return new Response('OK');
}
```

- `verifyWebhook` reads `CLERK_WEBHOOK_SIGNING_SECRET`. Other frameworks import it from their own Clerk package. In Express the route needs `express.raw({ type: 'application/json' })`, because the signature covers the exact bytes.
- **No login check on this route.** The signature is the check. If an existing proxy or middleware protects `/api`, exclude this path.
- **Deliveries repeat and can arrive out of order.** Upsert by Clerk's id, and skip an update whose `updated_at` is older than the one you saved. A late update must not bring back a deleted user.
- **Return an error status when saving fails,** so Clerk tries again. Let the exception through instead of catching and logging it.
- **A new user can reach your app before the webhook does.** Handle a missing row, for example by creating it from `currentUser()`.
- **Deliveries can also be lost.** If the data matters, add a scheduled job that compares your table with Clerk's user list, and keep it safe to run twice.
- Answer quickly, and move slow work such as emails to a queue.
- Copy only the fields you use. Each copied field is personal data to protect and delete.
- The main address is the entry in `email_addresses` whose id is `primary_email_address_id`. It can be missing.

## Before you finish

Run the build, and post an unsigned request to the route: it must return 400. Tell the user to add the endpoint in the Clerk dashboard, choose the three user events, and set the signing secret themselves.
