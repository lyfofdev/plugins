// Usage: node scripts/new-plugin.mjs <name> <category> "<description>" [tag,tag]
import { existsSync, mkdirSync, readFileSync, writeFileSync } from "node:fs";

const [name, category, description, tags = ""] = process.argv.slice(2);
const categories = JSON.parse(readFileSync("categories.json", "utf8")).map((c) => c.id);
const repo = "lyfofdev/plugins";
const fail = (message) => {
  console.error(message);
  process.exit(1);
};

if (!name || !category || !description) fail('Usage: node scripts/new-plugin.mjs <name> <category> "<description>" [tag,tag]');
if (!/^[a-z0-9]+(-[a-z0-9]+)*$/.test(name)) fail("Name must be kebab-case, for example go-reviewer.");
if (!categories.includes(category)) fail(`Unknown category. Choose one of: ${categories.join(", ")}`);

const dir = `plugins/${name}`;
if (existsSync(dir)) fail(`${dir} already exists.`);

const json = (value) => `${JSON.stringify(value, null, 2)}\n`;
const manifestPath = ".claude-plugin/marketplace.json";
const manifest = JSON.parse(readFileSync(manifestPath, "utf8"));

mkdirSync(`${dir}/.claude-plugin`, { recursive: true });
mkdirSync(`${dir}/skills/${name}`, { recursive: true });
writeFileSync(
  `${dir}/.claude-plugin/plugin.json`,
  json({ name, version: "0.1.0", description, author: manifest.owner, license: "MIT" }),
);
writeFileSync(
  `${dir}/skills/${name}/SKILL.md`,
  `---\nname: ${name}\ndescription: ${JSON.stringify(description)}\n---\n\n# ${name}\n\nTODO: write the instructions Claude should follow.\n`,
);
writeFileSync(`${dir}/README.md`, `# ${name}\n\n${description}\n\n## Install\n\n\`\`\`\n# Claude Code\n/plugin marketplace add ${repo}\n/plugin install ${name}@lyfofdev\n\n# Codex\ncodex plugin marketplace add ${repo}\ncodex plugin add ${name}@lyfofdev\n\n# Grok\ngrok plugin marketplace add ${repo}\ngrok plugin install ${name}@${repo}\n\`\`\`\n`);

manifest.plugins.push({
  name,
  source: `./${dir}`,
  description,
  category,
  tags: tags.split(",").map((t) => t.trim()).filter(Boolean),
});
writeFileSync(manifestPath, json(manifest));
console.log(`Created ${dir}. Next: write ${dir}/skills/${name}/SKILL.md`);
