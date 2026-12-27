---
name: react-reliability
description: Use before launching a React app or adding error boundaries, retries or error reporting, and when fixing a blank screen, crash, hydration mismatch or "Maximum update depth exceeded".
---

# React reliability

One uncaught error while rendering removes the whole screen. Decide what may fail alone, and what the person sees when it does.

## Contain failures

- **Put error boundaries around parts that can fail alone:** each route, and each independent panel. One at the top is the last resort, not the plan.
- Boundaries catch errors while rendering. They do **not** catch errors in event handlers, timers or most async code: handle those where they happen, and show the result in state.
- Offer a way forward: retry, go back, or reload. Reset the boundary when the route or record changes (`key` or `resetKeys`), or the error stays after the person moves on.
- After a deploy, an old tab can fail to load a chunk that no longer exists. Catch that error and reload **once**, remembering that you did.

## Report failures

From React 19, `createRoot` and `hydrateRoot` accept `onUncaughtError`, `onCaughtError` and `onRecoverableError`. Send them to the project's error service with the release version and `componentStack`, and without form contents or tokens. Upload source maps to the error service instead of serving them publicly.

## Hydration mismatch

The server and the first browser render must produce the same HTML.

| Cause | Fix |
| --- | --- |
| `Date.now()`, `Math.random()`, the browser's time zone or language | Render a fixed value first and update after mounting, or format on the server |
| `window` or `localStorage` read while rendering | `useSyncExternalStore` with a server snapshot |
| Invalid nesting, such as `<div>` inside `<p>` | Correct the HTML |
| Ids that differ | `useId` |
| Browser extensions | Confirm in a clean profile, then ignore |

`suppressHydrationWarning` hides one element's text difference. Use it only for something that is meant to differ, such as a clock.

## Protect the server

- Limit retries, and add a growing random delay. Thousands of tabs retrying together keep a service down.
- Stop polling when the tab is hidden, and refresh when it returns.
- Ignore or abort answers that arrive after a newer request.

## Before you finish

Prove it on a production build: throw inside one panel and see the rest keep working, block the API and see an error with a retry, and reload with the console open to confirm there are no hydration errors.
