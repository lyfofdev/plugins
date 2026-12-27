# nextjs

Next.js 15 and 16 for production: what recent versions changed, what breaks builds, and what goes wrong after launch.

| Skill | Covers |
| --- | --- |
| `nextjs-routing` | Pages, params, `proxy.js` and route protection |
| `nextjs-caching` | `use cache`, tags, and showing fresh data after a change |
| `nextjs-server-actions` | Permission checks, validation and safe repeats in every action |
| `nextjs-data-access` | One safe place for queries, and nothing private sent to the browser |
| `nextjs-production` | Security patch level, several servers, self-hosting and launch |

The skills load by themselves when the work matches.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install nextjs@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add nextjs@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install nextjs@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill nextjs-routing
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in December 2026.

## Sources

Written from the official Next.js documentation and problems people report, and informed by [vercel-labs/agent-skills](https://github.com/vercel-labs/agent-skills). Independent, and not endorsed by any of them.
