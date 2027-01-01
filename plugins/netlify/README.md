# netlify

Mockup websites on Netlify, from pitch to live site.

| Skill | Covers |
| --- | --- |
| `mockup-website` | Design a pitch site that is honest about being a mockup |
| `netlify-mockups` | Publish it free, and check that the client can open it |
| `netlify-launch` | Costs, domain, forms and handover when they say yes |

The skills load by themselves when the work matches.

Includes `check-link.mjs`, which opens the link like a stranger would. It needs Node.js 18 or later. Publishing needs the Netlify CLI and your own login.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install netlify@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add netlify@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install netlify@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill mockup-website
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in January 2027.

## Sources

Written from the official Netlify documentation, and problems people report. Independent, and not endorsed by any of them.
