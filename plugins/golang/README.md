# golang

Go for production, current to Go 1.27.

| Skill | Covers |
| --- | --- |
| `go-services` | Servers, clients, shutdown, limits and databases |
| `go-concurrency` | Goroutines, leaks, locks and tests without sleeping |
| `go-upgrade` | What changes from 1.24 to 1.27, and how to move safely |
| `go-performance` | Profiles, benchmarks, memory limits and containers |

The skills load by themselves when the work matches.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install golang@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add golang@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install golang@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill go-services
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in January 2027.

## Sources

Written from the official Go documentation and release notes, and informed by [samber/cc-skills-golang](https://github.com/samber/cc-skills-golang), and problems people report. Independent, and not endorsed by any of them.
