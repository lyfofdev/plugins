---
name: nodejs-servers
description: Use before writing or changing a Node.js HTTP server, API or worker, such as Express or Fastify, and when fixing shutdown, SIGTERM, health checks, random 502s, overload or Kubernetes problems.
---

# Node.js servers

Read `engines`, `.nvmrc`, the Dockerfile and `"type"` in `package.json`. Use the project's own framework, logger and validator, and add a dependency only when Node has nothing built in. As of December 2026, use Node 24 or 26 for new work. Node 22 ends in April 2027, and 20 has ended.

- **Shutdown.** On `SIGTERM`: start failing the readiness check, `server.close()`, finish current requests, close the database pool, then exit. With nothing in progress it should exit within a second or two. Set a deadline shorter than the platform's kill timeout, with an `unref()`ed timer, and clear intervals.
- **Rolling deploys on Kubernetes.** Traffic keeps arriving for a few seconds after `SIGTERM`. Add a `preStop` sleep of about 5 seconds in the pod settings, and keep the process's own shutdown quick.
- **Random 502s behind a load balancer.** Node closes idle connections after 5 seconds, often before the balancer does. Set `server.keepAliveTimeout` above the balancer's idle timeout (for example 65 seconds against 60).
- **Overload.** Refuse early with 503 or 429 when the queue or pool is full. Waiting without limit turns a slow minute into an outage.
- **Repeats.** Clients retry. For orders and payments, accept an idempotency key and store it under a unique constraint.
- **Health.** Liveness says the process responds. Leave other services out of it, or their outage restarts every copy.
- **Errors.** Express 5 forwards rejected promises to the error handler. Express 4 does not, so wrap async handlers. Send clients a short message, and log the full error once. After an `uncaughtException`, log and exit.
- **Limits.** Cap the request body size. Behind a proxy, tell the framework which proxies to trust, or client addresses are wrong.
- **Several copies.** Memory and local disk belong to one copy. Sessions, rate limits, locks and saved files need shared storage. If you leave them local, tell the user.
- **Outgoing calls.** Every `fetch` gets a deadline, `signal: AbortSignal.timeout(ms)`. If a user supplies the address, refuse private and loopback addresses after the DNS lookup and on every redirect.
- **File names from users.** Resolve the path and confirm it is still inside the folder. If you also limit the characters, the files already there must still match.
- **Slow work** such as image processing or large JSON blocks every other request. Move it to a worker thread or a queue.

## Before you finish

Start the program and try it: one good request, one bad one, a dependency that hangs, and `SIGTERM` while a request is running. Report which of these you ran.
