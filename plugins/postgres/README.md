# postgres

Postgres from the first table to running it in production. The SQL patterns were tried on a real Postgres 17 database.

| Skill | Covers |
| --- | --- |
| `postgres-tables` | Column types, keys and rules the database enforces |
| `postgres-queries` | Queries that look right and return wrong numbers |
| `postgres-performance` | Read plans, choose indexes and page through large tables |
| `postgres-migrations` | Change a live table while the old app still runs |
| `postgres-concurrency` | Balances, bookings, queues and requests that arrive twice |
| `postgres-operations` | Connections, timeouts, blocked queries, vacuum and backups |

The skills load by themselves when the work matches.

Some skills call `db-check`, which tests SQL on a throwaway database. Claude Code installs it with this plugin. In Codex and Grok, install the `db-check` plugin too.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install postgres@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add postgres@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install postgres@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill postgres-tables
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in December 2026.

## Sources

Written from the official PostgreSQL documentation and problems people report, and informed by [supabase/agent-skills](https://github.com/supabase/agent-skills) and [timescale/pg-aiguide](https://github.com/timescale/pg-aiguide) and [planetscale/database-skills](https://github.com/planetscale/database-skills). Independent, and not endorsed by any of them.
