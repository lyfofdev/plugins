// Fails when a listed plugin is incomplete, uses an unknown category, or has no matching plugin.json.
import { existsSync, readFileSync } from "node:fs";

const readJson = (path) => JSON.parse(readFileSync(path, "utf8"));
const categories = readJson("categories.json").map((c) => c.id);
const errors = [];
const seen = new Set();

for (const { name, source, description, category } of readJson(".claude-plugin/marketplace.json").plugins) {
  const label = name ?? "unnamed plugin";
  if (!name || !source || !description || !category) errors.push(`${label}: needs name, source, description and category`);
  if (seen.has(name)) errors.push(`${label}: listed twice`);
  seen.add(name);
  if (category && !categories.includes(category)) errors.push(`${label}: unknown category "${category}"`);
  const manifest = `${source}/.claude-plugin/plugin.json`;
  if (!existsSync(manifest) || readJson(manifest).name !== name) errors.push(`${label}: needs a matching ${manifest}`);
}

if (errors.length > 0) {
  console.error(errors.join("\n"));
  process.exit(1);
}
console.log(`${seen.size} plugins, no problems.`);
