# python

Python for production.

| Skill | Covers |
| --- | --- |
| `python-projects` | uv, lock files, CI, Docker and publishing |
| `python-upgrade` | What breaks or silently changes, up to Python 3.15 |
| `python-untrusted-input` | Uploads, archives, converters and unsafe data |
| `python-async` | Task groups, limits, cancel, retries and finding stuck work |

The skills load by themselves when the work matches.

`python-untrusted-input` shows code for Linux and Mac.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install python@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add python@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install python@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill python-projects
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in January 2027.

## Sources

Written from the official Python and uv documentation, and problems people report. Independent, and not endorsed by any of them.
