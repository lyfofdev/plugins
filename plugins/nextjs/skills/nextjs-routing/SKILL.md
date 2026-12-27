---
name: nextjs-routing
description: Use before writing or changing any Next.js App Router page, layout, header, middleware or proxy file, or anything that reads cookies, params or a session, and when moving to Next.js 16 or fixing "uncached or runtime data" build errors.
---

# Next.js routing

Check `next` in `package.json`. For any API you are unsure of, read the matching page in `node_modules/next/dist/docs/`, which describes the installed version.

## Version 16 and later

- Route interception lives in `proxy.js`, exporting `proxy`. `middleware.js` is deprecated.
- `cookies()`, `headers()`, `params` and `searchParams` must be awaited.
- `next lint` is gone, and `next build` no longer lints. Run ESLint directly.

## Pages that read the request

If the config has `cacheComponents: true` (the default for new apps), reading `cookies`, `headers`, `params`, `searchParams`, a session or uncached data outside `<Suspense>` fails the build with an "uncached or runtime data" error. Keep the page itself synchronous, and pass the promise down:

```jsx
export default function Page({ params }) {
  return <Suspense fallback={<p>Loading…</p>}><Project params={params} /></Suspense>;
}
async function Project({ params }) {
  const { id } = await params;
  // load and render
}
```

A header in the root layout that shows the signed-in person needs its own `<Suspense>` too, or every page fails.

## Protecting a route

The proxy is good for a quick redirect before the page renders. It is not the lock: check the session again where the data is read, and in every server action and route handler. A check in a layout is not enough, because layouts do not run again on each navigation.

- Limit the proxy with `config.matcher`, and keep it fast: read a cookie, not the database.
- Call `redirect()` and `notFound()` outside `try`, because they work by throwing.
- Missing records call `notFound()`.

## Before you finish

Run `next build`, not only the dev server. Open one protected page signed out and signed in.
