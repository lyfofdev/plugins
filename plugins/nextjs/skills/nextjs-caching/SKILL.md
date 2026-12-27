---
name: nextjs-caching
description: Use before caching or refreshing any data in Next.js, with use cache, cacheLife, cacheTag, updateTag, revalidateTag, revalidatePath or unstable_cache, and when a page shows old data or a build fails with "uncached or runtime data".
---

# Next.js caching

Check `next` in `package.json`. For any API you are unsure of, read the matching page in `node_modules/next/dist/docs/`, which describes the installed version. Then look for `cacheComponents` in the config, because the rules differ.

| `cacheComponents` | How to cache |
| --- | --- |
| `true` (default for new apps) | `'use cache'` with `cacheLife()` and `cacheTag()`, in place of `unstable_cache` and `export const revalidate` |
| Off or missing | Keep what the project uses: `fetch` options, `unstable_cache`, `revalidate` |

## With `cacheComponents: true`

```js
import { cacheLife, cacheTag } from 'next/cache';

async function getProject(id) {
  'use cache';
  cacheLife('minutes');
  cacheTag(`project-${id}`);
  return db.projects.find(id);
}
```

- Everything passed in becomes part of the cache key. **Read the session outside, and pass the user's id in,** or one person's data can be shown to another. `cookies()` and `headers()` do not work inside.
- Cached data is shared by everyone who sends the same arguments. Check permission before calling, outside the cached function.
- For an exact time, use `cacheLife({ stale, revalidate, expire })`, in seconds.
- Uncached or request data belongs in a small async child inside `<Suspense>`, with the page itself synchronous. Outside it, the build fails.

## After a change (version 16)

| Situation | Call |
| --- | --- |
| The person must see their own change at once, in a server action | `updateTag(tag)` |
| Others may see old data briefly while it refreshes | `revalidateTag(tag, 'max')`. Leaving out the second argument is deprecated. |
| In a route handler, such as a webhook | `revalidateTag`, because `updateTag` works only in server actions. Add `{ expire: 0 }` as the second argument if old data must not be served even once. |

The tag must match the one in the cached function exactly.

**Several copies of the app** each keep their own cache by default, so a refresh reaches only one of them. Set up a shared `cacheHandlers` store, or keep cache times short.

Older 16 releases had bugs that leaked `use cache` data between users. Use at least 16.4.5 with it.

## Before you finish

Run `next build`. Then change a record and confirm the person who changed it sees the new value on the next page.
