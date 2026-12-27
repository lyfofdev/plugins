---
name: react-effects
description: Use before writing or changing any React useEffect or fetching data in a component, and when fixing stale values, race conditions, repeated requests, endless re-renders or exhaustive-deps warnings.
---

# React effects

An effect connects a component to something outside React, such as a socket, timer, browser API or non-React widget. Most other effects can go.

| The effect does this | Do this instead |
| --- | --- |
| Computes a value from props or state | Compute it while rendering |
| Resets state when a prop changes | Put `key={id}` on the component |
| Reacts to a click or submit | Put the code in that event's handler |
| Tells the parent about a change | Call the parent's function in the same handler |
| Loads data | The project's data library or framework loader, if it has one |

## When you do need one

- **Clean up everything you start:** listeners, timers, subscriptions, requests. Development mode runs each effect twice to expose missing cleanup, so fix the cleanup and leave Strict Mode on.
- **Fetching** needs cleanup, or a slow old answer replaces a newer one. It also needs an error state:

```js
useEffect(() => {
  const controller = new AbortController();
  setError(null);
  loadUser(id, { signal: controller.signal })
    .then(setUser)
    .catch((e) => { if (!controller.signal.aborted) setError(e); });
  return () => controller.abort();
}, [id]);
```

- **Dependencies** list every changing value the effect reads. An object, array or function created while rendering is new every time, so an effect that depends on it and sets state **loops and floods your own API**. Such a loop took down the Cloudflare dashboard in 2025. Depend on `user.id`, not `user`, or build the object inside the effect. Silencing the lint rule leaves a stale value behind.
- **Retries** need a limit and a growing, random delay, or every open tab hits a recovering server at once.
- **`useEffectEvent`** (React 19.2 and later) reads the latest props without re-running the effect. Call it only from effects, and leave it out of dependency arrays.

When removing effects across many files, do one file at a time and run the type check after each: a new `const` must sit above its first use.

## Before you finish

Open the network panel and confirm the request count is what you expect, once per change. Then try the case that broke: switch quickly between records, leave the screen during a request, and make the request fail. Run the project's type check, tests and `eslint-plugin-react-hooks` if installed.
