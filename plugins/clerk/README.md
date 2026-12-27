# clerk

Clerk for real products, on the current release (`@clerk/nextjs` 7, "Core 3").

| Skill | Covers |
| --- | --- |
| `clerk-setup` | Provider, sign-in pages and header that pass a Next.js 16 build |
| `clerk-protect-routes` | Protect each page, action and API route where it runs |
| `clerk-organizations` | Roles, and keeping one customer from reaching another's data |
| `clerk-webhooks` | Sync users to your database despite repeats, reordering and losses |
| `clerk-upgrade` | Move from Core 2 without leaving pages open |
| `clerk-production` | Going live, allowed origins, rate limits and out-of-date sessions |

The skills load by themselves when the work matches.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install clerk@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add clerk@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install clerk@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill clerk-setup
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in December 2026.

## Sources

Written from the official Clerk documentation and problems people report, and informed by [clerk/skills](https://github.com/clerk/skills). Independent, and not endorsed by any of them.
