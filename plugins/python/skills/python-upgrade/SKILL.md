---
name: python-upgrade
description: Use before moving a project to a newer Python such as 3.13, 3.14 or 3.15, and when something breaks, hangs, uses more memory or behaves differently after a Python upgrade.
---

# Upgrade Python

Checked against the official release notes in January 2027. The newest version is 3.15 (October 2026).

## Order

1. On the **old** version, run the tests with warnings as errors: `python -W error::DeprecationWarning -m pytest`. Most removals were announced there.
2. Check that compiled packages have builds for the new version: `uv sync --python 3.15 --no-build --no-install-project`. A missing wheel is the most common blocker.
3. Go through the tables below for every version you cross. **Search the code for each one.**
4. Run the tests on both versions until the switch. Then one service first, watching memory and errors.

## Changes without an error message

| From | Change | Look for |
| --- | --- | --- |
| 3.15 | Files open as UTF-8 on every system | `open(`, `read_text(` without `encoding=`, above all on Windows. Old files may need `encoding="locale"` once |
| 3.15 | `argparse`: with `-f` and `-foo`, the value is stored as `foo`, not `f` | `add_argument` without `dest` |
| 3.15 | `base64.urlsafe_b64decode` accepts missing padding | Code that relied on the error to reject input |
| 3.14 | On Linux, new processes start with `forkserver`, not `fork` | `multiprocessing`, `ProcessPoolExecutor`: missing globals, "cannot pickle", no `if __name__ == "__main__"` |
| 3.14 | Annotations are evaluated only when read | Code reading `__annotations__` directly; use `annotationlib` or `typing.get_type_hints`. Update Pydantic, SQLAlchemy, attrs |
| 3.14.0-3.14.4 | New garbage collector, high memory in production | Use 3.14.5 or later, where it was taken back |
| 3.14 | `tarfile` extraction uses the safe `data` filter | Archives with links, devices or odd permissions |

Set the old process start on purpose only if you must: `multiprocessing.get_context("fork")`. It can deadlock in programs with threads.

## Changes that raise an error

| From | Gone or stricter |
| --- | --- |
| 3.15 | `datetime.strptime` with a day but no year; `sqlite3.connect` options must be named; `http.server` CGI |
| 3.14 | `asyncio.get_event_loop()` without a running loop; `ast.Num`, `ast.Str`; `pkgutil.find_loader`. `return` inside `finally` warns |
| 3.13 | `cgi`, `crypt`, `telnetlib`, `imghdr` and other old modules |
| 3.12 | `distutils`, `imp`, `asyncore` |

## Worth using afterwards

- 3.15: `lazy import heavy` for faster startup, `frozendict`, `TaskGroup.cancel()`, and a profiler that attaches to a running program: `python -m profiling.sampling attach <pid>`.
- 3.14: supported free-threaded builds. Use one only after measuring your workload and checking every compiled package.

Do not rewrite working code only to use new syntax, and keep syntax within the oldest version in `requires-python`.

## Before you finish

Report which versions you ran the tests on, which search results you checked by hand, and what you could not test.
