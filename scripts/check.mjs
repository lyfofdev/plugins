// Fails when a listed plugin is incomplete, uses an unknown category, or has no matching plugin.json,
// or when a skill cannot be installed on its own.
import { existsSync, readdirSync, readFileSync } from "node:fs";

const readJson = (path) => JSON.parse(readFileSync(path, "utf8"));
const categories = readJson("categories.json").map((c) => c.id);
const errors = [];
const seen = new Set();
const skills = new Map();
const scripts = new Map(); // skills install alone, so shared scripts are copied and must stay identical

for (const { name, source, description, category } of readJson(".claude-plugin/marketplace.json").plugins) {
  const label = name ?? "unnamed plugin";
  if (!name || !source || !description || !category) errors.push(`${label}: needs name, source, description and category`);
  if (seen.has(name)) errors.push(`${label}: listed twice`);
  seen.add(name);
  if (category && !categories.includes(category)) errors.push(`${label}: unknown category "${category}"`);
  const manifest = `${source}/.claude-plugin/plugin.json`;
  if (!existsSync(manifest) || readJson(manifest).name !== name) errors.push(`${label}: needs a matching ${manifest}`);
  for (const skill of existsSync(`${source}/skills`) ? readdirSync(`${source}/skills`) : []) {
    const path = `${source}/skills/${skill}/SKILL.md`;
    if (!existsSync(path)) continue;
    const head = readFileSync(path, "utf8").match(/^---\n([\s\S]*?)\n---/)?.[1] ?? "";
    if (head.match(/^name: (.+)$/m)?.[1] !== skill) errors.push(`${path}: name must match its folder`);
    const about = head.match(/^description: (.+)$/m)?.[1] ?? "";
    if (!about || about.length > 1024) errors.push(`${path}: needs a description of at most 1024 characters`);
    if (skills.has(skill)) errors.push(`${path}: "${skill}" is already used by ${skills.get(skill)}`);
    skills.set(skill, name);
    const folder = `${source}/skills/${skill}/scripts`;
    for (const file of existsSync(folder) ? readdirSync(folder) : []) {
      const text = readFileSync(`${folder}/${file}`, "utf8");
      const first = scripts.get(file) ?? { folder, text };
      if (first.text !== text) errors.push(`${folder}/${file}: differs from the copy in ${first.folder}`);
      scripts.set(file, first);
    }
  }
}

if (errors.length > 0) {
  console.error(errors.join("\n"));
  process.exit(1);
}
console.log(`${seen.size} plugins, ${skills.size} skills, no problems.`);
