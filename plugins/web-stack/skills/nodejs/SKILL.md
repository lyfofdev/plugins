---
name: nodejs
description: Use when writing or reviewing Node.js servers, workers, scripts or CLIs, including Express or Fastify APIs, outgoing requests, file uploads and downloads, streams, graceful shutdown, running TypeScript directly, or a process or test run that will not exit.
---

# Node.js

## Check first

Read `engines`, `.nvmrc`, the Dockerfile and `"type"` in `package.json`. Use the project's framework, logger, validator and test runner; add a dependency only when Node has no built-in for the job. As of December 2026, use Node 24 or 26 for new work. Node 22 ends in April 2027, and 20 has ended.

| Built in | Since |
| --- | --- |
| `node file.ts` | On by default from 22.18 and 23.6. It strips types only: no enums, namespaces or parameter properties, `import type` for types, `.ts` in import paths, no `tsconfig` paths. Run `tsc --noEmit` separately. |
| `--experimental-transform-types` | Removed in 26. Use `tsx` if you need enums. |
| `node --env-file=.env`, `node --test`, `node --watch` | 22 |

## Servers

- **Shutdown.** On `SIGTERM`: start failing the readiness check, `server.close()`, finish current requests, close the database pool, then exit. With nothing in progress it should exit within a second or two. Set a deadline shorter than the platform's kill timeout, with an `unref()`ed timer, and clear intervals.
- **Health.** Liveness says the process responds. Leave other services out of it, or their outage restarts every copy.
- **Errors.** Express 5 forwards rejected promises to the error handler; Express 4 does not, so wrap async handlers. Send clients a short message, and log the full error once. After an `uncaughtException`, log and exit.
- **Several copies.** Memory and local disk belong to one copy. Sessions, rate limits, locks and saved files need shared storage. If you leave them local, tell the user.

## Outgoing requests

- Give every `fetch` a deadline: `signal: AbortSignal.timeout(ms)`. Check `res.ok` before reading the body.
- Retry only calls that are safe to repeat, a few times, with growing random delays.
- **When a user supplies the URL**, allow only `http` and `https`, use an allowlist of hosts if possible, otherwise refuse private, loopback and link-local addresses **after DNS lookup and on every redirect**, connect to the address you checked, and cap the size while streaming.
- For a cached lookup, store the promise so simultaneous callers share one request. Drop it if it fails, and limit the number of entries.

## Files and streams

- Join chains with `pipeline` from `node:stream/promises`. `.pipe()` loses errors and leaks files.
- **When a user supplies a file name**, resolve it and confirm it is still inside the folder. If you also limit the characters, the files already there must still match.
- Write to a temporary file in the same folder, then `rename`, so readers never see half a file.
- Set limits on body, upload and decompressed sizes.

## A process or test run that will not exit

Run one file with `node --test --test-timeout=15000 <file>`, then print `process.getActiveResourcesInfo()` to see what is open. Usual causes are a server, database pool, interval or watcher that was never closed. Close it in the same test that opened it. `--test-force-exit` and `process.exit()` hide the leak.

## Before you finish

Start the program and try it: one good request, one bad one, a dependency that hangs, and `SIGTERM` while a request is running. Report which of these you ran.
