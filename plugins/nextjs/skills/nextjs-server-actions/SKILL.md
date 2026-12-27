---
name: nextjs-server-actions
description: Use before writing or changing any Next.js server action ("use server"), form mutation or route handler, and when reviewing their permission checks, validation, errors or refresh after saving.
---

# Next.js server actions

**A server action is a public endpoint.** Anyone can call it with any arguments. A check in the proxy, the page or a hidden button does not cover it.

Check `next` in `package.json`. For any API you are unsure of, read the matching page in `node_modules/next/dist/docs/`, which describes the installed version.

## In every action, in this order

```js
'use server';

export async function renameProject(prevState, formData) {
  const user = await getUser();                          // 1. who is calling
  if (!user) return { error: 'Sign in to continue.' };
  const id = String(formData.get('id') ?? '');
  const name = String(formData.get('name') ?? '').trim(); // 2. is the input valid
  if (!name || name.length > 100) return { error: 'Enter a name of up to 100 characters.', name };
  const changed = await db.projects.rename({ id, ownerId: user.id, name }); // 3. may they touch this record
  if (!changed) return { error: 'Project not found.', name };
  updateTag(`project-${id}`);                            // 4. show the change (16+)
  return { ok: true };
}
```

- Put the owner or organization in the query itself. Take it from the session, never from the form.
- Values bound with `.bind(null, id)` and hidden fields can be changed by the caller, so check them too.
- Limit how often costly or sensitive actions can run, such as sending email or trying a code.
- Actions can run twice after a double click or a lost connection. For payments and orders, send an id made when the form opened, and store it under a unique constraint.
- Return expected problems as values, together with what was typed. Throw only for real faults, and keep database messages out of the reply.
- A `'use server'` file turns every export into an endpoint. Keep helpers elsewhere.
- Call `redirect()` last and outside `try`, because it works by throwing.
- Before version 16, refresh with `revalidatePath` or `revalidateTag(tag)`.

Use a route handler instead for webhooks, other clients and file downloads. The same checks apply.

## Before you finish

Run `next build`. Then try the action signed out, with someone else's record id, and with empty input, and report what happened.
