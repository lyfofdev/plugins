---
name: go-concurrency
description: Use before writing Go with goroutines, channels, worker pools, errgroup or background loops, or tests for them, and when goroutines leak, tests are flaky or use time.Sleep, or there is a data race or deadlock.
---

# Go concurrency

## Before typing `go`

Answer three questions in the code: **who waits for it, what stops it, where does its error go?** If one has no answer, do the work directly instead.

## Parallel work with a limit

```go
g, ctx := errgroup.WithContext(ctx)
g.SetLimit(workers) // must be at least 1: 0 blocks forever
out := make([]R, len(items))
for i, item := range items {
	if ctx.Err() != nil {
		break // stop starting work after the first failure
	}
	g.Go(func() error {
		r, err := fn(ctx, item)
		if err != nil {
			return fmt.Errorf("item %d: %w", i, err)
		}
		out[i] = r
		return nil
	})
}
if err := g.Wait(); err != nil {
	return nil, err
}
return out, parent.Err() // parent is the caller's ctx, kept before WithContext
```

- `Wait` returns the **first** error, so the real cause is not hidden by the "context canceled" that follows.
- Return an error when the caller cancelled. A short or half-empty result with a nil error is the worst outcome.
- A panic inside a goroutine ends the whole program. Recover at the edge if `fn` is not your code, and turn it into an error.
- Without dependencies, use `sync.WaitGroup` with `wg.Go` (1.25) and keep the first error with `sync.Once`.

## Leaks

The usual leak is a send nobody receives, because the reader returned early:

```go
select {
case ch <- v:
case <-ctx.Done():
	return ctx.Err()
}
```

- Give a one-answer channel room for one: `make(chan result, 1)`.
- Only the sender closes a channel, once.
- Call `cancel` on every path, and stop tickers that end early.
- **Find leaks:** from Go 1.27, `curl localhost:6060/debug/pprof/goroutineleak?debug=1` lists goroutines that can never wake. Before that, compare two `goroutine` profiles some minutes apart. Keep pprof on a private port.
- Leaks through global variables do not show up there; the goroutine count does.

## Locks

Keep the lock next to what it protects, and do not hold it during network or disk work. Do not copy a struct that contains one. Use a mutex for shared state and channels to hand work over.

## Tests

- Always `go test -race`. It reports only what actually ran, so the test must really run things at the same time.
- **No `time.Sleep` to wait for something.** Use `testing/synctest` (1.25): time inside is fake and jumps forward when everything is waiting.
  ```go
  synctest.Test(t, func(t *testing.T) {
  	c := NewCache(10 * time.Minute)
  	c.Set("a", 1)
  	time.Sleep(10*time.Minute + time.Second) // takes no real time
  	synctest.Wait()
  	if _, ok := c.Get("a"); ok {
  		t.Fatal("still there")
  	}
  })
  ```
  Everything must be created inside the function. Real network calls do not work with it; use `httptest.NewTestServer` (1.27) or `net.Pipe`. `synctest.Test` also fails if goroutines are left blocked, which makes it a leak test.
- Test: the limit, the first error, a context cancelled before and during, no items, and that nothing still runs after return.
- Run new concurrent tests many times: `go test -race -count=50 -run TestName`.
