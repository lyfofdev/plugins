---
name: python-async
description: Use before writing asyncio code such as workers, queues, parallel requests or FastAPI handlers, and when async Python freezes, loses background work, ignores cancel, leaks tasks or slows everything down under load.
---

# asyncio in production

## Rules

- **Start tasks in a `TaskGroup`.** A bare `create_task` whose result nobody keeps can disappear halfway, and its error is lost.
  ```python
  async with asyncio.TaskGroup() as tg:
      for _ in range(limit):
          tg.create_task(worker(queue))
  ```
- **One failure cancels the whole group.** If items are independent, catch the error inside each worker and store it as a result.
- **For many items, start a few workers, not a task for each.** A semaphore limits work, but 100,000 waiting tasks still use memory. Give the queue a `maxsize`.
- **Every wait on the outside world has a limit:** `async with asyncio.timeout(5):`. Add one overall limit if you retry.
- **Nothing slow and blocking on the loop.** `requests`, `time.sleep`, large JSON, password hashing and normal file reads stop every user. Use an async library, or `await asyncio.to_thread(fn)`. For heavy calculation use a process pool.

## Cancel properly

- `except Exception` is safe; `except BaseException` or a bare `except:` swallows cancel. If you catch `CancelledError` to clean up, raise it again.
- Cleanup that waits needs its own short limit.
- **A thread cannot be cancelled.** After a timeout on `to_thread`, the work continues and may still write. Make it safe to finish late.

## Retry

Retry only what is safe to repeat. Wait longer each time with some randomness, and **do not hold a worker or connection slot while waiting** if other work could use it. Turn an empty error into something readable: `str(TimeoutError())` is `""`, so use `repr(e)` or the type name.

## Web handlers

- In FastAPI, a plain `def` handler runs in a thread; `async def` runs on the loop. Blocking code belongs in `def`.
- Work that must survive a restart belongs in a job queue, not in a background task.
- Create one HTTP client and one database pool when the app starts, and close them when it stops.

## Find the problem

| Sign | Look with |
| --- | --- |
| Everything is slow together | `PYTHONASYNCIODEBUG=1` logs steps over 0.1 s |
| Stuck | `python -m asyncio pstree <pid>` (3.14 and later) shows who waits for whom |
| Slow in production | `python -m profiling.sampling attach --async-aware <pid>` (3.15), or `py-spy` |

Both tools may need administrator rights. Ask first on a live server.

## Before you finish

Test four things: the limit is never exceeded, one failure behaves as intended, cancelling halfway leaves no running work, and a stuck call ends on time.
