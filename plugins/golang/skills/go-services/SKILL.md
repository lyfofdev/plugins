---
name: go-services
description: Use before writing a Go HTTP server, API, client or Kubernetes service, and when requests drop during deploys, connections pile up, a slow dependency takes the service down, or handlers leak errors or memory.
---

# Go services that survive production

## Server

`http.ListenAndServe` has no time limits. Always build the server:

```go
srv := &http.Server{
	Handler:           mux,
	ReadHeaderTimeout: 5 * time.Second,
	ReadTimeout:       15 * time.Second,
	WriteTimeout:      30 * time.Second, // longer than the slowest handler
	IdleTimeout:       120 * time.Second, // longer than the load balancer's
}
```

`WriteTimeout` ends long downloads and streams. For those, set a limit per request with `http.NewResponseController`.

## Stop without dropping requests

Kubernetes sends the stop signal and removes the address **at the same time**, so new requests still arrive for a few seconds.

1. On the signal, make the readiness check fail and **keep serving for about 5 seconds**. Keep the liveness check passing.
2. Call `srv.Shutdown(ctx)` with a limit.
3. **Wait for `Shutdown` to return before `main` ends.** `ListenAndServe` returns immediately with `http.ErrServerClosed`; leaving then cuts off open requests.
4. Close the database and flush logs after that.
5. `terminationGracePeriodSeconds` must be longer than all of it together.

`Shutdown` does not wait for WebSockets or your own goroutines. Track those yourself.

## Calling others

- One shared `http.Client` with a `Timeout`, and `http.NewRequestWithContext(r.Context(), …)` so work stops when the user leaves.
- Raise `MaxIdleConnsPerHost` for a busy dependency. The default of 2 opens a new connection for most parallel calls.
- Close the body, check the status, and limit the size with `io.LimitReader`.
- **Set a limit on parallel calls and on how many items one request may ask for.** Otherwise one request with 10,000 ids becomes 10,000 calls.
- Escape user values in addresses with `url.PathEscape`, or check them against a strict pattern.
- Retry only safe or idempotent calls, a few times, with growing random waits, inside the same overall limit.

## Requests and errors

- `r.Body = http.MaxBytesReader(w, r.Body, 1<<20)` before reading.
- Return general messages to users. Log the detail once, at the top, with the request id. Logging **and** returning the same error fills the log with copies.
- Return after `http.Error`; it does not stop the handler.
- Keep business errors as values, and turn them into status codes in one place.

## Database

Set `SetMaxOpenConns`, `SetMaxIdleConns` and `SetConnMaxLifetime`. The default has no upper limit and can use every connection the database has. Use the `Context` methods, `defer rows.Close()`, and check `rows.Err()`. Inside a transaction, use only `tx`: using `db` there can lock the pool up.

## Watch it

`log/slog` as JSON, request time and error rate per route (use the pattern, not the raw path), and `net/http/pprof` on a **private** address only. Importing it adds it to the default mux, so do not serve that one publicly.

## Before you finish

Run it with `-race` against a test server that hangs, fails and answers slowly. Then send the stop signal during a slow request, and confirm that request completes and the program exits. Report which of these you ran.
