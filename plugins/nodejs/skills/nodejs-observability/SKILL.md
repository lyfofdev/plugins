---
name: nodejs-observability
description: Use before adding or changing logs, metrics, traces, request ids, error reporting or alerts in a Node.js service, and when a production problem cannot be explained from what the service records.
---

# Node.js observability

Start from the question someone will ask at 3 a.m.: which requests fail, since when, and because of what? Record what answers it. Use the project's logger and monitoring service if it has them.

## Logs

- **One JSON line per event** to standard output, through a fast logger such as `pino`. The platform collects it. `console.log` of objects is slow and hard to search.
- **One line per finished request:** method, route pattern (`/users/:id`, not the real path), status, duration, request id.
- **The same request id on every line.** Carry it with `AsyncLocalStorage`, so functions need no extra parameter:

```js
import { AsyncLocalStorage } from 'node:async_hooks';
export const context = new AsyncLocalStorage();

app.use((req, res, next) => {
  const requestId = crypto.randomUUID();
  res.setHeader('x-request-id', requestId);
  context.run({ requestId }, next);
});
```

With `pino`, add it to each line with `mixin: () => context.getStore() ?? {}`. Pass the id on in calls to your other services. If you accept one from outside, limit its length and characters.

- **Log an error once,** where it is handled, as an object with its stack and `cause`. Logging and throwing again gives three alerts for one fault.
- **Leave out** passwords, tokens, cookies, `authorization` headers and full bodies. Use the logger's `redact` list, because someone will log a whole request one day.

## Metrics

| Measure | Why |
| --- | --- |
| Rate, errors and duration for each route | What people feel. Use percentiles, because an average hides the slow ones. |
| Event loop delay (`monitorEventLoopDelay`) | Slow code blocking everyone |
| Pool connections in use and waiting | The usual cause of sudden slowness |
| Heap and total memory | Leaks |
| Duration and errors of each outside service | Whether it is you or them |

Labels need few possible values. A user id as a label creates millions of series and a large bill.

## Traces

For several services, use OpenTelemetry's automatic instrumentation. It must load before the app: `node --import ./telemetry.js server.js`. Sample, and always keep errors.

## Alerts

Alert on what people notice, such as the error rate or slow requests over some minutes, not on CPU. Each alert says what to check first.

## Before you finish

Cause one real failure and find it using only the logs and the request id. Then search the output for a token or password you sent.
