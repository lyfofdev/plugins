// Opens a link the way the client will: not logged in, no cookies. Node.js 18 or later, nothing to install. MIT, Lyfofdev.
// node check-link.mjs https://site.netlify.app --expect "Rosa's Oven" [--password]
// --expect is text from your own page. --password means a shared password is set on purpose.
// Exit code: 0 ready to send, 1 problems found, 2 wrong use.
const args = process.argv.slice(2), url = args.shift(), expect = args.includes("--expect") ? args[args.indexOf("--expect") + 1] : undefined, locked = args.includes("--password");
if (!/^https?:\/\//.test(url ?? "") || !expect) { console.error('use: node check-link.mjs https://site.netlify.app --expect "text on your page" [--password]'); process.exit(2); }

const problems = [], notes = [];
const get = async (u, method = "GET") => { const r = await fetch(u, { method, redirect: "follow", signal: AbortSignal.timeout(15000), headers: { "user-agent": "Mozilla/5.0 (iPhone; CPU iPhone OS 18_0 like Mac OS X) AppleWebKit/605.1.15 Mobile/15E148 Safari/604.1", accept: "text/html,*/*" } }); return { r, body: method === "GET" ? await r.text() : "" }; };
const decode = (s) => s.replace(/&#(\d+);/g, (_, n) => String.fromCodePoint(n)).replace(/&#x([\da-f]+);/gi, (_, n) => String.fromCodePoint(parseInt(n, 16))).replace(/&(rsquo|lsquo|apos);/g, "'").replace(/&quot;/g, '"').replace(/&nbsp;/g, " ").replace(/&amp;/g, "&");
const plain = (s) => decode(s).replace(/[\u2018\u2019]/g, "'").replace(/[\u201c\u201d]/g, '"').replace(/\s+/g, " ").toLowerCase();

let page;
try { page = await get(url); } catch (e) { console.log(`PROBLEM  cannot open the link: ${e.cause?.code ?? e.message}`); process.exit(1); }
const { r, body } = page, seen = plain(body.replace(/<(script|style)[\s\S]*?<\/\1>/gi, " ").replace(/<[^>]+>/g, " ")), found = seen.includes(plain(expect)) || plain(body).includes(plain(expect));
console.log(`${r.status} ${r.url}`);

if (locked) {
  if (found) problems.push("the page opens without the password");
  else if (r.status === 404) problems.push("nothing is published here yet, or the address is wrong");
  else console.log("a password or login is required, as intended; open it once with the password in a private window");
} else if (!found) {
  if (r.status === 404) problems.push("nothing is published here yet, or the address is wrong");
  else if (r.status === 401 || r.status === 403 || /log ?in|password|access|private/.test(seen)) problems.push("the client will see a login or no-access page. In Netlify: Project configuration > General > Visitor access > Project visibility. Production and previews are set separately");
  else if (/site not available|usage.{0,20}exceeded|paused/.test(seen)) problems.push("Netlify has paused the site, usually because the team is out of credits");
  else problems.push(`the page opens but does not contain "${expect}"`);
}
if (found && !r.ok) problems.push(`the page answers with status ${r.status}`);

if (found) {
  const meta = [...body.matchAll(/<meta\b[^>]*>/gi)].map((m) => m[0]);
  const robots = `${r.headers.get("x-robots-tag") ?? ""} ${meta.filter((m) => /name=["']?(robots|googlebot)/i.test(m)).join(" ")}`;
  if (!/noindex|\bnone\b/i.test(robots)) problems.push("search engines may list this mockup; add <meta name=\"robots\" content=\"noindex\"> and the X-Robots-Tag header");
  if (!meta.some((m) => /name=["']?viewport/i.test(m))) problems.push("no viewport tag, so phones show a tiny desktop page");
  if (!/\b(mock-?up|concept|draft|proposal|prototype|demo)\b/.test(seen)) problems.push("nothing on the page says it is a mockup");
  if (!meta.some((m) => /og:title/i.test(m))) notes.push("no og:title, so the link preview in chat apps will look bare");
  if (/lorem ipsum|\btodo\b|\{\{|undefined|\[object/.test(seen)) problems.push("leftover filler text such as lorem ipsum or TODO");
  const refs = new Set();
  for (const m of body.matchAll(/<(img|script|source|video|link)\b[^>]*?\b(?:src|href)=["']([^"']+)["'][^>]*>/gi)) if (m[1].toLowerCase() !== "link" || /rel=["']?(stylesheet|icon|preload)/i.test(m[0])) refs.add(decode(m[2]));
  const files = [...refs].filter((x) => !/^(data|blob|javascript|#)/i.test(x)).slice(0, 60);
  await Promise.all(files.map(async (x) => { let u; try { u = new URL(x, r.url); } catch { return; }
    if (u.protocol === "file:" || (/^(localhost|127\.)/.test(u.hostname) && u.host !== new URL(r.url).host)) return problems.push(`points at your own computer: ${x}`);
    if (u.protocol === "http:" && r.url.startsWith("https:")) problems.push(`insecure file, browsers block it: ${x}`);
    try { let h = (await get(u, "HEAD")).r; if (!h.ok) h = (await get(u)).r; if (!h.ok) problems.push(`missing file (${h.status}): ${x}`); } catch { problems.push(`file does not load: ${x}`); } }));
  for (const f of body.matchAll(/<form\b[^>]*>/gi)) { if (/netlify/i.test(f[0])) notes.push("a form stores real submissions in Netlify; use it only if you mean to receive them"); else if (/action=["']?https?:/i.test(f[0])) notes.push(`a form sends data elsewhere: ${f[0].slice(0, 90)}`); }
  console.log(`${Math.round(Buffer.byteLength(body) / 1024)} KB page, ${files.length} linked files checked`);
}
for (const x of problems) console.log(`PROBLEM  ${x}`);
for (const x of new Set(notes)) console.log(`note     ${x}`);
console.log(problems.length ? `${problems.length} problem(s): do not send the link yet` : locked ? "locked for strangers" : "opens for a stranger; now look at it on a real phone");
process.exitCode = problems.length ? 1 : 0;
