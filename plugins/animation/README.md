# animation

Animated video from C++, with nothing to install except ffmpeg.

| Skill | Covers |
| --- | --- |
| `cpp-animation` | A tested one-file C++ renderer, with an example |
| `animation-direction` | Beats, timing and looks, for any animation tool |

The skills load by themselves when the work matches.

Needs a C++17 compiler (`clang++` or `g++`) and `ffmpeg`. Tested on a Mac; written for Linux too, but not tested there.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install animation@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add animation@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install animation@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill cpp-animation
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in January 2027.

## Sources

Written from the official ffmpeg documentation, and problems people report. Independent, and not endorsed by any of them.
