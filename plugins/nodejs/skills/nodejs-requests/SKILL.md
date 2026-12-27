---
name: nodejs-requests
description: Use before writing Node.js code that calls another service or fetches a URL, especially one a user supplied (SSRF), and when adding timeouts, retries or response caching.
---

# Outgoing requests in Node.js

- **Every request gets a deadline:** `fetch(url, { signal: AbortSignal.timeout(5000) })`. Without one, a service that hangs takes yours down too. The signal covers reading the body as well.
- **Check `res.ok`** before reading the body. `fetch` does not throw on 404 or 500.
- **Retry only what is safe to repeat:** reads, or writes that carry an idempotency key. Retry network errors, 429 and 5xx a few times with growing random delays, and respect `Retry-After`. Keep one deadline for all the tries together.
- **Read or cancel every body,** including on errors, so the connection can be reused.

## When a user supplies the URL

Your server can reach things the user cannot, such as cloud credentials and internal services.

1. Use an allowlist of hosts if at all possible.
2. Otherwise allow only `http` and `https`, look up the address, and refuse private, loopback, link-local and other reserved ranges, for IPv4 and IPv6, including IPv4 written inside IPv6.
3. Connect to the address you checked. A second lookup can return a different one.
4. Set `redirect: 'manual'` and repeat the check on every redirect, up to a small limit.
5. Cap the size while streaming, because `Content-Length` can be missing or wrong.
6. Return a general error, not the internal response.

## Caching a lookup

Store the promise, so simultaneous callers share one request. Drop it if it fails, and limit the number of entries. When a refresh fails, serving the last good value for a while is often better than an error.

## Before you finish

Test against a small local server that hangs, returns 500, redirects to `http://127.0.0.1`, and sends too much data. Report which of these you ran.
