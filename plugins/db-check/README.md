# db-check

Runs your migrations on a throwaway Postgres database, then tries to break in as a stranger, a member and an admin.

| Skill | Covers |
| --- | --- |
| `db-check` | Test migrations, row level security and database functions before you deploy |

The skill loads by itself when the work matches.

## What it runs

A small Node script starts a Postgres container with Docker. The container has no network access and is removed at the end, and the script never connects to any other database. It uses a Postgres image you already have, and downloads one only when run with `--pull`. Without Docker, the skill tells you the SQL is untested.

It cannot show lock times on production-sized tables, problems in your existing data, or Supabase settings outside the SQL.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install db-check@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add db-check@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install db-check@lyfofdev/plugins
```

### As a single skill

```
npx skills add lyfofdev/plugins --skill db-check
```

This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in December 2026.

## Sources

Written from the official Supabase and PostgreSQL documentation and problems people report, and informed by [supabase/agent-skills](https://github.com/supabase/agent-skills). Independent, and not endorsed by any of them.
