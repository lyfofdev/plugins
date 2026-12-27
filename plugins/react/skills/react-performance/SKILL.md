---
name: react-performance
description: Use before adding useMemo, useCallback or React.memo, and when a React screen is slow, re-renders too often, ships too much JavaScript, or React Compiler is involved.
---

# React performance

Measure before changing anything, and again after. Use the React DevTools Profiler for slow updates, and the bundler's report for slow loads. If you cannot measure, say so and present your ideas as guesses.

## Memoization

Look for `reactCompiler` in the framework config, or `babel-plugin-react-compiler`.

| Compiler | What to do |
| --- | --- |
| On | Write plain code. Add `useMemo` or `useCallback` only when an effect needs a stable value. |
| Off | Add them when a measured slow calculation or a memoized child needs them |

In both cases leave existing ones alone unless asked: removing them can change when effects run. The compiler skips components that break the Rules of React, so fix what `eslint-plugin-react-hooks` reports first.

## Usual causes, cheapest fix first

1. **State kept too high.** Move it into the component that uses it, or pass the slow part as `children`.
2. **A context value that changes on every render.** Split contexts by how often they change.
3. **A very long list.** Show fewer rows, or render only the visible ones with a virtual list.
4. **Typing that lags.** Pass the value through `useDeferredValue`, or wrap the slow update in `startTransition`.
5. **Requests one after another.** Start independent ones together with `Promise.all`.
6. **A large first load.** Load heavy, rarely used parts with `lazy` and `<Suspense>`, and import only what is used.

## Before you finish

Report the numbers before and after, and how you measured them. Undo any change that made no difference.
