---
name: react-components
description: Use before writing or refactoring any React component, and when reviewing props, state, lists or keys, or splitting up a large component.
---

# React components

Check `react` in `package.json` first, and leave out any API newer than that version. Follow the project's own patterns for styling, state and file layout.

- **Keep the least state that works.** Compute anything that follows from props or other state while rendering. Store an id, not a copy of the selected object.
- **Reset with a key.** To start a form or panel fresh for another record, give it `key={id}`.
- **Keys come from the data.** An array index breaks lists that can be sorted, filtered or added to.
- **Define components at module level.** A component defined inside another loses its state on every render of the parent.
- **Rendering changes nothing.** Copy before sorting (`toSorted`, or `[...items].sort()`), and leave writes, requests and ref changes to handlers and effects.
- **Update from the previous value** with `setCount(c => c + 1)` when one update depends on another.
- **Pass the smallest props that work.** `<Avatar name src />` can be reused and tested; `<Avatar user />` ties it to one shape of data. For many variations, accept `children` instead of adding flags.
- **Make impossible states impossible.** One `status` of `idle`, `loading`, `error` or `ready` beats three booleans that can disagree.
- **Say what is happening.** Show loading, empty and error states. Use a real `<button>`, `<a>` or `<label>` so keyboards and screen readers work.
- `{count && <List />}` prints `0`. Write `{count > 0 && <List />}`.

When splitting a component, move one piece at a time and run the type check after each. A new `const` must sit above its first use.

## Before you finish

Run the type check, tests and build. If `eslint-plugin-react-hooks` is installed, run it and fix what it reports in the lines you changed.

When reviewing, report bugs with the file, line and the situation that triggers them. Leave out style preferences.
