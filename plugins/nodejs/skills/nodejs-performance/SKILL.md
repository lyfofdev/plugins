---
name: nodejs-performance
description: Use before optimizing or load testing a Node.js service, and when it is slow, uses too much CPU or memory, is killed for memory (OOMKilled, "heap out of memory"), leaks or blocks the event loop.
---

# Node.js performance

**Find out which kind of slow it is before changing code.**

| CPU | Event loop delay | Likely cause |
| --- | --- | --- |
| High | High | Your code is computing. Take a CPU profile. |
| Low | Low | Waiting for a database or service. Look at query times and pool waiting. |
| High, in short bursts | Spikes | Large JSON, a slow regular expression, or garbage collection |

Measure under load that looks real, with `autocannon` or `k6` against a production build. Compare 95th and 99th percentiles, not the average.

## CPU

- `node --cpu-prof server.js`, apply load, stop it normally, and open the file in Chrome DevTools. Fix the widest part first.
- One thread serves everyone. Anything over about 50 ms blocks all other requests: move it to a worker thread pool such as `piscina`, or to a queue.
- `*Sync` functions belong in startup code only.
- A regular expression with nested repeats, run on user text, can hang the process. Limit the input length.

## Waiting

- Run independent calls together with `Promise.all`, but **limit how many at once** for lists. A thousand parallel queries exhaust the pool.
- Pool size times the number of copies must stay below the database's limit. A larger pool is often slower.
- Reuse connections and clients. Create them once, not per request.

## Memory

- In a container, tie the heap to its limit and leave room for buffers and native memory: `--max-old-space-size-percentage=75` (24 and later 22 releases), or `--max-old-space-size` in MB. Killed with no Node error means the container limit was hit. "Heap out of memory" means Node's own limit was.
- A leak grows after every garbage collection. Take two heap snapshots under steady load with `--heapsnapshot-signal=SIGUSR2`, and compare them. A snapshot pauses the process and needs about as much memory again, and **contains secrets**.
- Usual leaks: a `Map` used as a cache with no limit, listeners added per request, timers never cleared, and closures that hold a request.
- Stream large files and query results instead of loading them.

## Before you finish

Report the same measurement before and after, with the load used. Undo changes that made no difference. If you could not run it under load, call the change a guess.
