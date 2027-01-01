---
name: python-projects
description: Use before starting a Python project, adding dependencies, writing pyproject.toml, a Dockerfile or CI for Python, and when installs differ between computers, imports fail, or the wrong Python or package version is used.
---

# Python projects that install the same everywhere

**Follow the tool the project already uses.** For a new project use `uv`; it handles Python versions, dependencies and the lock file.

```
uv init --package my-service && cd my-service      # src layout, so tests use the installed package
uv python pin 3.14
uv add httpx
uv add --dev pytest ruff mypy
uv run pytest
```

- **Commit `uv.lock` and `.python-version`.** Libraries too: the lock is for your own tests, and is not published.
- **Never use bare `pip install` in a uv project.** It changes the environment but not the lock file, so it works only for you.
- Look a package up before adding it. Similar and invented names are a known way to ship malware. Check its home page, last release and downloads.
- Version: one release behind the newest is the safe default, once your key packages support it. In January 2027 the newest is 3.15. Avoid 3.14.0 to 3.14.4: their garbage collector caused high memory use in production and was replaced in 3.14.5.
- Libraries: wide ranges (`httpx>=0.27`), and test the lowest with `uv run --resolution lowest-direct pytest`.

## CI

```
uv sync --locked          # fails if the lock file is out of date
uv run ruff check .
uv run ruff format --check .
uv run mypy src
uv run pytest
```

`--locked` is the important word. Without it CI quietly updates the lock file and tests something you do not have. Turn strict typing on for new modules first instead of silencing a whole old project.

## Docker

```
FROM python:3.14-slim
COPY --from=ghcr.io/astral-sh/uv:0.11 /uv /bin/
WORKDIR /app
ENV UV_COMPILE_BYTECODE=1 UV_LINK_MODE=copy
COPY pyproject.toml uv.lock ./
RUN uv sync --locked --no-dev --no-install-project
COPY . .
RUN uv sync --locked --no-dev --no-editable
USER 1000
CMD ["/app/.venv/bin/my-service"]
```

- Dependencies are copied first, so a code change does not reinstall them.
- **Start the program directly,** not with `uv run`, so it receives the stop signal and nothing is installed at startup.
- Add `.venv`, `.git`, `.env` to `.dockerignore`. A copied `.venv` from a Mac breaks the image.
- Pin exact image versions or digests for releases.

## Publishing a package

Use trusted publishing from CI, not a stored token. Build, install the built wheel into an empty environment and import it before publishing. Ask the user before publishing; a version number can never be reused.

## Before you finish

Prove it from a clean copy: clone into a temporary folder, `uv sync --locked`, run the tests. State what ran.
