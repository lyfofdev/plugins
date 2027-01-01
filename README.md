# Lyfofdev plugins

Skills and plugins for Claude Code, OpenAI Codex and Grok.
Browse them at [marketplace.lyfofdev.com](https://marketplace.lyfofdev.com).

## Install

| Tool | Add the marketplace once | Install a plugin |
| --- | --- | --- |
| Claude Code | `/plugin marketplace add lyfofdev/plugins` | `/plugin install <plugin>@lyfofdev` |
| Codex | `codex plugin marketplace add lyfofdev/plugins` | `codex plugin add <plugin>@lyfofdev` |
| Grok | `grok plugin marketplace add lyfofdev/plugins` | `grok plugin install <plugin>@lyfofdev/plugins` |

### One skill at a time

```
npx skills add lyfofdev/plugins --list
npx skills add lyfofdev/plugins --skill react-effects -a claude-code
```

Use `-a codex` or `-a grok` for the other tools, and `-g` to install for every project. This uses the open source [skills installer](https://github.com/vercel-labs/skills) and needs Node.js 22.20 or later.

A plugin updates as a whole and its skills are called `/react:react-effects`. A single skill is copied into your project and is called `/react-effects`.

All three read the same `.claude-plugin/marketplace.json`. Skills work in each of them. Other plugin parts, such as
hooks, commands and agents, can differ between tools, so test those in each one.

## Categories

`languages`, `frameworks`, `development`, `design`, `video`, `writing`, `social-media`, `marketing-sales`, `personal-finance`, `productivity`

## Add a plugin

```
node scripts/new-plugin.mjs go-reviewer languages "Review Go code for common mistakes" go,review
```

This creates `plugins/go-reviewer/` with a starter skill and lists it in `.claude-plugin/marketplace.json`.
Write the skill in `plugins/go-reviewer/skills/go-reviewer/SKILL.md`, then:

```
node scripts/check.mjs     # finds incomplete entries and unknown categories
claude plugin validate .   # checks the marketplace manifest
```

A plugin holds one or more skills, each in `skills/<name>/SKILL.md`. Every skill can also be installed alone, so its name must be unique in this repository, and it must make sense without the others.

## Add a subcategory

Add it to the category in `categories.json`:

```json
"subcategories": [{ "id": "go", "name": "Go" }]
```

Plugins in that category tagged `go` are then grouped under it.

## Contribute

Open an issue to report a problem or suggest a plugin. Pull requests are checked automatically.

## License

[MIT](LICENSE), unless a plugin folder contains its own license.
