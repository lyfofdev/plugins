# web-stack

Six short skills for building web apps. Each one checks which versions your project uses before giving advice, and covers what recent releases changed and what is easy to get wrong. They load by themselves when the work matches.

| Skill | Covers |
| --- | --- |
| `react` | Components, effects, React Compiler, Next.js 16 caching, proxy and server actions |
| `nodejs` | Servers, shutdown, outgoing requests, files and streams, running TypeScript directly |
| `clerk` | Current Clerk components, route protection, organizations, webhooks |
| `supabase` | Grants and row level security, new API keys, CLI v3, storage |
| `postgres` | Table design, SQL traps, slow queries, changing a live table safely |
| `db-check` | Runs your migrations on a throwaway Postgres and tries to break in as a stranger, member and admin |

You can also call one yourself, for example `/web-stack:db-check review supabase/migrations`.

## What db-check runs

`db-check` includes a small Node script that starts a Postgres container with Docker. The container has no network access and is removed at the end, and the script never connects to any other database. It uses a Postgres image you already have, and only downloads one when run with `--pull`. Without Docker, the skill tells you the SQL is untested.

It cannot show lock times on production-sized tables, problems in your existing data, or Supabase settings outside the SQL.

## Tested with

Claude Code, on Sonnet and Haiku, in small sample projects. Not tested in Codex or Grok yet. Version details were checked against official documentation in December 2026.

## Sources

Written from the official React, Next.js, Node.js, Clerk, Supabase and PostgreSQL documentation, and shaped by these skills and the feedback people left on them: [vercel-labs/agent-skills](https://github.com/vercel-labs/agent-skills), [thereactfoundation/react-skills](https://github.com/thereactfoundation/react-skills), [mcollina/skills](https://github.com/mcollina/skills), [clerk/skills](https://github.com/clerk/skills), [supabase/agent-skills](https://github.com/supabase/agent-skills), [timescale/pg-aiguide](https://github.com/timescale/pg-aiguide) and [planetscale/database-skills](https://github.com/planetscale/database-skills). This plugin is independent and not endorsed by any of them.

## Install

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install web-stack@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add web-stack@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install web-stack@lyfofdev/plugins
```
