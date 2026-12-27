# workflow

Three small skills for the start, middle and end of a piece of work. They run only when you call them, keep everything in plain Markdown files in your project, and add no hooks or background processes.

| Skill | Use it to |
| --- | --- |
| `right-size` | Decide how much planning a task deserves. Small tasks just get done; large or risky ones get a plan and questions before any file changes. |
| `decision-trail` | Give each decision an ID in `decisions.md`, then find decisions that are missing, weakened or out of date in your spec, tickets and tests. |
| `handoff` | Check what is really finished, update your plan, and write `HANDOFF.md` so another session, tool or person can continue. |

## Use

In Claude Code:

```
/workflow:right-size add discount codes to the cart
/workflow:decision-trail record notes.md
/workflow:decision-trail check
/workflow:handoff
/workflow:handoff resume
```

`handoff` replaces an existing `HANDOFF.md` in the project root and ticks or unticks items in your plan files. None of the skills commit for you.

## Tested with

Claude Code, on Sonnet and Haiku, in small sample projects. The skills are plain instructions, so they should work in Codex and Grok too, but have not been tested there yet.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install workflow@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add workflow@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install workflow@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill right-size
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.
