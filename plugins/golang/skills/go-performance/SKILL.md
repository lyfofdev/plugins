---
name: go-performance
description: Use before optimizing Go code, reducing CPU, memory, allocations or latency, writing Go benchmarks or setting memory limits, and when a Go service is slow, killed for memory, or slower after a change.
---

# Make Go faster, with proof

**Measure, change one thing, measure again.** Keep a change only if the numbers say so.

## 1. Choose the right picture

| Problem | Look at |
| --- | --- |
| Busy processor | `go tool pprof -http=: "http://localhost:6060/debug/pprof/profile?seconds=30"` |
| Memory grows | `heap` twice, some minutes apart, compared with `-diff_base` |
| Too much garbage collection | `allocs` |
| Slow but the processor is idle | `block` and `mutex` (switch them on first), then a trace |
| Rare slow requests | `runtime/trace.FlightRecorder` (1.25): keeps the last seconds, save it when a request is slow |
| Goroutines pile up | `goroutineleak` (1.27) |

Profile under realistic load, in production if allowed: the processor profile is cheap. Look for the widest block that belongs to your code. If the time is in the database or network, faster Go will not help.

## 2. Measure with a benchmark

```go
func BenchmarkEncode(b *testing.B) {
	v := sample() // not measured
	b.ReportAllocs()
	for b.Loop() {
		encode(v)
	}
}
```

```
go test -run '^$' -bench Encode -count 10 > old.txt
# make the change
go test -run '^$' -bench Encode -count 10 > new.txt
go run golang.org/x/perf/cmd/benchstat@latest old.txt new.txt
```

One run proves nothing. `~` in the result means no reliable difference, so drop the change.

## 3. Changes that usually pay

In this order:

1. Do less: fewer queries and calls, no repeated work, a better data structure.
2. Allocate less in hot loops: `make([]T, 0, n)`, `strings.Builder` with `Grow`, `strconv` instead of `fmt`, reading in a stream instead of `io.ReadAll`.
3. **Profile-guided build:** save a production processor profile as `default.pgo` next to `main.go`. `go build` uses it with no code change, often for a few percent. Refresh it every release.
4. Newer Go. Each recent version lowered memory or collector cost.

Avoid `unsafe`, hand-written assembly and `sync.Pool` until a profile shows allocation is the problem. Objects from a pool keep old data; reset them.

## Containers

- Set `GOMEMLIMIT` to about 90% of the container's memory limit. It makes the collector work harder **before** the system kills the program. It cannot fix a leak.
- From 1.25, `GOMAXPROCS` follows the CPU limit. Remove `automaxprocs`, and do not set it by hand.
- Short pauses that come in waves are often CPU throttling. Check the container's throttling numbers before changing code.

## Before you finish

Show the before and after table, the command that produced it and the computer. Say what got worse, such as memory or readability.
