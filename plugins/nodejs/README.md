# nodejs

Node.js services that hold up in production.

| Skill | Covers |
| --- | --- |
| `nodejs-servers` | Shutdown, health checks, load balancers, overload and errors |
| `nodejs-requests` | Deadlines, retries, caching and URLs from users (SSRF) |
| `nodejs-files` | Uploads, downloads, streams and unsafe file names |
| `nodejs-typescript` | Run TypeScript directly, or know why not to |
| `nodejs-hanging-process` | Find what keeps a script or test run alive |
| `nodejs-observability` | Logs, request ids, metrics, traces and alerts |
| `nodejs-performance` | CPU, event loop, memory and containers, measured first |

The skills load by themselves when the work matches.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install nodejs@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add nodejs@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install nodejs@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill nodejs-servers
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in December 2026.

## Sources

Written from the official Node.js documentation and problems people report, and informed by [mcollina/skills](https://github.com/mcollina/skills). Independent, and not endorsed by any of them.
