# video

Video editing with ffmpeg. Your footage stays on your computer.

| Skill | Covers |
| --- | --- |
| `video-editing` | Cut, join, crop and overlay without drift or broken joins |
| `video-captions` | Readable captions, even when ffmpeg has no text support |
| `video-audio` | Loudness, music under a voice, cleaning |
| `video-export` | Files that play everywhere, and targets for each app |

The skills load by themselves when the work matches.

Needs `ffmpeg`. `video-captions` also needs a C++ compiler (`clang++` or `g++`), and the checker needs Node.js.

## Install

### The whole plugin

```
# Claude Code
/plugin marketplace add lyfofdev/plugins
/plugin install video@lyfofdev

# Codex
codex plugin marketplace add lyfofdev/plugins
codex plugin add video@lyfofdev

# Grok
grok plugin marketplace add lyfofdev/plugins
grok plugin install video@lyfofdev/plugins
```

### One skill

```
npx skills add lyfofdev/plugins --skill video-editing
```

Use any name from the table. It asks which tool to install for; add `-a claude-code`, `-a codex` or `-a grok` to skip the question. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

## Tested with

Claude Code, on small sample tasks. Not tested in Codex or Grok yet. Version details were checked against official documentation in January 2027.

## Sources

Written from the official ffmpeg documentation, and informed by [video-use](https://github.com/browser-use/video-use), and problems people report. Independent, and not endorsed by any of them.
