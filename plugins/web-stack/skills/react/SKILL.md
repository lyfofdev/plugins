---
name: react
description: Use when writing, reviewing or refactoring React components, hooks or effects, or Next.js App Router pages, server actions, caching and route protection, including questions about useMemo, useEffect, React Compiler or "uncached or runtime data" build errors.
---

# React and Next.js

Newer versions changed several defaults. Check the project first, then follow only the parts that apply.

## Check first

| Look at | It decides |
| --- | --- |
| `react`, `next` in `package.json` | Which APIs exist. Leave out anything newer than the installed version. |
| `reactCompiler` in the Next config, or `babel-plugin-react-compiler` | Memoization rules below |
| `cacheComponents` in the Next config | Caching rules below |
| `next` missing | It is a client app: skip the Next.js section |
| `node_modules/next/dist/docs/` | Docs for the exact installed version. Read the matching page before using a Next.js API you are unsure of. |

## Components

- **Memoization.** Compiler on: write plain code; add `useMemo` or `useCallback` only when an effect needs a stable value. Compiler off: add them when a measured slow render or a memoized child needs it. In both cases leave existing ones alone unless asked.
- **Effects are for outside systems** such as sockets, timers and browser APIs. Compute derived values while rendering. Put the result of a click in its handler. Reset a form for a new record with `key={id}`.
- **Fetching in an effect** needs cleanup that ignores or aborts the old request, and an error state. Prefer the project's data library if it has one.
- **`useEffectEvent`** (19.2+) reads the latest props inside an effect. Call it only from effects, and leave it out of dependency arrays.
- **Forms:** disable or guard against a second submit, keep what the person typed when saving fails, and show the error.
- Keys come from the data. Define components at module level. Copy before sorting (`toSorted`).

When replacing effects with derived values across many files, go one file at a time and run the type check after each: a new `const` must sit above its first use.

## Next.js 16 and later

- Route interception lives in `proxy.js`, exporting `proxy`. `middleware.js` is deprecated.
- `cookies()`, `headers()`, `params` and `searchParams` must be awaited.
- After a write in a server action, `updateTag(tag)` shows the person their own change at once. `revalidateTag(tag, 'max')` needs its second argument and serves old data while it refreshes.
- `next lint` is gone, and `next build` no longer lints. Run ESLint directly.

**With `cacheComponents: true`** (the default for new apps):

- Reading request data (`cookies`, `headers`, `params`, `searchParams`, a session) or uncached data outside `<Suspense>` fails the build. Move the read into a small async child inside `<Suspense>`, and keep the page itself synchronous.
- Cache with `'use cache'` plus `cacheLife()` and `cacheTag()`, in place of `unstable_cache` and `export const revalidate`.
- Read the session outside a `'use cache'` function and pass the user's id in, so it becomes part of the cache key.

**Server actions are public endpoints.** In each one, check the session, check that this person may touch this record, and validate the input. A check in the proxy or the page does not cover them.

## Before you finish

Run the project's type check, tests and build. If `eslint-plugin-react-hooks` is installed, run it and fix what it reports in the lines you changed; its `recommended` preset covers the Rules of React.

When reviewing, report bugs with the file, line and the situation that triggers them. Leave out style preferences and unmeasured performance advice.
