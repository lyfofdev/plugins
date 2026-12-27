# supabase

Build on Supabase without leaving your data open.

| Skill | Covers |
| --- | --- |
| `supabase-security` | Tables, policies, grants, views and functions |
| `supabase-auth` | Sessions in server-rendered apps, and the new API keys |
| `supabase-queries` | Missing rows, silent failures, paging and joins |
| `supabase-storage` | Private files, storage policies and signed links |
| `supabase-edge-functions` | Check each caller, handle webhooks, CORS and background work |
| `supabase-cli` | Migrations and CLI v3 without touching production by accident |
| `supabase-production` | Connections, fast policies and a launch list |

The skills load by themselves when the work matches.

Some skills call `db-check`, which tests SQL on a throwaway database. Claude Code installs it with this plugin. In Codex and Grok, install the `db-check` plugin too.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install supabase@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add supabase@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install supabase@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill supabase-security
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in December 2026.

## Sources

Written from the official Supabase documentation and problems people report, and informed by [supabase/agent-skills](https://github.com/supabase/agent-skills). Independent, and not endorsed by any of them.
