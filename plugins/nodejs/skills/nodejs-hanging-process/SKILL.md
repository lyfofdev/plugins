---
name: nodejs-hanging-process
description: Use when a Node.js script, test run, CLI or worker will not exit, hangs in CI, needs --test-force-exit or process.exit, or ignores SIGTERM or Ctrl+C.
---

# A Node.js process that will not exit

Node exits when nothing is left open. If it stays, something still is. `process.exit()` and `--test-force-exit` hide the leak and can cut off output.

1. **Narrow it down.** For tests, run one file at a time: `node --test --test-timeout=15000 <file>`.
2. **See what is open.** Print this after the work should be done:

```js
setTimeout(() => console.log(process.getActiveResourcesInfo()), 1000).unref();
```

| It shows | Usually |
| --- | --- |
| `TCPServerWrap` | A server that was never closed |
| `TCPSocketWrap`, `TLSWrap` | A database pool, Redis client or keep-alive connection |
| `Timeout` | A `setInterval` or a long `setTimeout` |
| `FSEventWrap` | A file watcher |
| `MessagePort`, `Worker` | A worker thread |

3. **Close it where it was opened.** In tests, close it in the same test or its `after` hook, also when the test fails. Importing a module should not start a server or a timer: move that into a function the program calls.
4. For a background timer that should not keep the process alive, call `.unref()` on it.

## If it ignores SIGTERM

- Adding a `SIGTERM` handler turns off the default exit, so the handler must finish the job: close the server and pools, then let the process end.
- `npm start` or a shell as the container's first process may not pass the signal on. Start `node` directly.
- `server.close()` waits for requests in progress. Set a deadline with an `unref()`ed timer, then `server.closeAllConnections()`.

## Before you finish

Run it again and confirm it exits by itself, with the right exit code. Name the thing that was left open.
