# react

React skills for senior-level work: they check which React version you use, name the failure each rule prevents, and end with a check that proves the result.

| Skill | Covers |
| --- | --- |
| `react-components` | Structure components, props, state and lists without hidden bugs |
| `react-effects` | Remove effects you do not need, and fix loops, races and stale values |
| `react-forms` | Forms that keep input, stop double submits and explain errors |
| `react-performance` | Find the real cause of slowness, and decide on memoization with or without React Compiler |
| `react-reliability` | Error boundaries, hydration mismatches, retries and error reporting |

The skills load by themselves when the work matches.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install react@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add react@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install react@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill react-components
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in December 2026.

## Sources

Written from the official React documentation and problems people report, and informed by [vercel-labs/agent-skills](https://github.com/vercel-labs/agent-skills) and [thereactfoundation/react-skills](https://github.com/thereactfoundation/react-skills). Independent, and not endorsed by any of them.
