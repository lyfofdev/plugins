// Measures a finished video and lists problems. Needs ffmpeg and ffprobe. MIT, Lyfofdev.
// node check-video.mjs out.mp4 [--for reel|youtube|web|podcast] [--seconds 11] [--sheet sheet.png]
// Exit code: 0 no problems, 1 problems found, 2 could not check.
import { spawnSync } from "node:child_process";
import { existsSync, openSync, readSync, fstatSync, closeSync } from "node:fs";

const TARGETS = {
  reel: { size: [1080, 1920], lufs: -14, max: 180 },
  youtube: { lufs: -14 },
  web: { lufs: -16 },
  podcast: { lufs: -16 },
};
const args = process.argv.slice(2), file = args.shift(), opt = {};
for (let i = 0; i < args.length; i += 2) opt[args[i].replace(/^--/, "")] = args[i + 1];
const stop = (why) => { console.error(why); process.exit(2); };
if (!file || !existsSync(file)) stop("use: node check-video.mjs out.mp4 [--for reel|youtube|web|podcast] [--seconds N] [--sheet sheet.png]");
if (opt.for && !TARGETS[opt.for]) stop(`unknown target "${opt.for}"`);
const input = file.startsWith("-") ? `./${file}` : file;
const run = (cmd, a) => { const r = spawnSync(cmd, a, { encoding: "utf8", maxBuffer: 1 << 28 }); if (r.error) stop(`cannot run ${cmd}: ${r.error.message}`); return r; };

const problems = [], notes = [];
const bad = (x) => problems.push(x), note = (x) => notes.push(x);
const probe = run("ffprobe", ["-v", "error", "-show_streams", "-show_format", "-of", "json", input]);
if (probe.status !== 0) { console.error(`PROBLEM  the file does not open: ${probe.stderr.trim().split("\n")[0]}`); process.exit(1); }
const info = JSON.parse(probe.stdout), v = info.streams.find((s) => s.codec_type === "video" && !s.disposition?.attached_pic), a = info.streams.find((s) => s.codec_type === "audio");
if (!v) { console.error("PROBLEM  no picture"); process.exit(1); }
const ratio = (s) => { const [n, d] = String(s).split("/").map(Number); return d ? n / d : n; };
const turn = Math.abs(v.side_data_list?.find((d) => d.rotation !== undefined)?.rotation ?? 0) % 180 === 90;
const [w, h] = turn ? [v.height, v.width] : [v.width, v.height], fps = ratio(v.avg_frame_rate), length = Number(info.format.duration), target = TARGETS[opt.for];
console.log(`${w}x${h}  ${fps.toFixed(2)} fps  ${length.toFixed(2)} s  ${(info.format.size / 1e6).toFixed(1)} MB  ${v.codec_name}/${v.pix_fmt}  ${a ? `${a.codec_name} ${a.sample_rate} Hz ${a.channels} ch` : "no sound"}`);

if (opt.seconds && Math.abs(length - Number(opt.seconds)) > 0.15) bad(`length is ${length.toFixed(2)} s, expected ${opt.seconds} s`);
if (target?.size && (w !== target.size[0] || h !== target.size[1])) bad(`size is ${w}x${h}, expected ${target.size.join("x")}`);
if (target?.max && length > target.max) note(`longer than ${target.max} s; check the current limit of the app`);
if (v.pix_fmt !== "yuv420p") bad(`pixel format ${v.pix_fmt}: many players and browsers need yuv420p`);
if (v.codec_name === "hevc" && v.codec_tag_string !== "hvc1") bad("HEVC without the hvc1 tag does not play in QuickTime or Safari");
if (v.sample_aspect_ratio && !["1:1", "0:1", "N/A"].includes(v.sample_aspect_ratio)) bad(`pixels are not square (${v.sample_aspect_ratio}); add setsar=1`);
if (Math.abs(ratio(v.r_frame_rate) - fps) / fps > 0.02) note("frame rate varies; convert with fps= before editing");
if (!v.color_space || v.color_space === "unknown") note("colors are not labelled; players may guess wrong");
if (["smpte2084", "arib-std-b67"].includes(v.color_transfer)) note("HDR: looks wrong on many screens unless converted to SDR");
if (!a) (opt.for && opt.for !== "web" ? bad : note)("there is no sound track");
if (a && v.duration && a.duration && Math.abs(v.duration - a.duration) > 0.1) bad(`sound is ${Number(a.duration).toFixed(2)} s but picture is ${Number(v.duration).toFixed(2)} s`);

// In a web-ready mp4 the index (moov) comes before the data (mdat).
if (/\.(mp4|m4v|mov)$/i.test(file)) {
  const fd = openSync(file, "r"), size = fstatSync(fd).size, b = Buffer.alloc(16), order = [];
  for (let at = 0; at + 8 <= size && order.length < 50;) { readSync(fd, b, 0, 16, at); let n = b.readUInt32BE(0); const t = b.toString("latin1", 4, 8); order.push(t); if (n === 1) n = Number(b.readBigUInt64BE(8)); if (n < 8) break; at += n; }
  closeSync(fd); if (order.indexOf("mdat") < order.indexOf("moov")) bad("starts slowly on the web; add -movflags +faststart");
}

// One pass for picture problems and one for sound, each over the whole file.
const span = (log, name) => [...log.matchAll(new RegExp(`${name}_start: ?([\\d.]+)[\\s\\S]*?(?:${name}_end: ?([\\d.]+)|$)`, "g"))].map((m) => [Number(m[1]), m[2] ? Number(m[2]) : length]);
const pic = run("ffmpeg", ["-hide_banner", "-nostdin", "-i", input, "-map", "0:v:0", "-vf", "scale=320:-2,blackdetect=d=0.1:pix_th=0.08,freezedetect=n=0.0005:d=2", "-f", "null", "-"]).stderr;
for (const m of pic.matchAll(/black_start:([\d.]+) black_end:([\d.]+)/g)) { const [s, e] = [Number(m[1]), Number(m[2])]; (s > 0.05 && e < length - 0.05 ? bad : note)(`black picture ${s.toFixed(2)}-${e.toFixed(2)} s`); }
for (const [s, e] of span(pic, "freeze")) note(`picture does not move ${s.toFixed(2)}-${e.toFixed(2)} s; fine for a title, wrong for footage`);
if (/error while decoding|corrupt|Invalid data/i.test(pic)) bad("parts of the picture are damaged");
if (a) {
  const snd = run("ffmpeg", ["-hide_banner", "-nostdin", "-i", input, "-map", "0:a:0", "-af", "silencedetect=n=-50dB:d=1,ebur128=peak=true", "-f", "null", "-"]).stderr;
  const sum = snd.slice(snd.lastIndexOf("Summary:")), lufs = Number(sum.match(/I:\s+(-?[\d.]+) LUFS/)?.[1]), peak = Number(sum.match(/Peak:\s+(-?[\d.]+|-inf) dBFS/)?.[1]);
  console.log(`loudness ${lufs} LUFS, true peak ${peak} dBTP`);
  if (lufs <= -69) bad("the sound track is silent");
  else if (target && Math.abs(lufs - target.lufs) > 1.5) bad(`loudness ${lufs} LUFS, aim for about ${target.lufs}`);
  if (peak > -0.9) bad(`peaks at ${peak} dBTP and may distort; keep it at -1 or lower`);
  for (const [s, e] of span(snd, "silence")) note(`silence ${s.toFixed(2)}-${e.toFixed(2)} s`);
}
if (opt.sheet) { const r = run("ffmpeg", ["-v", "error", "-nostdin", "-y", "-i", input, "-vf", `fps=${12 / length},scale=${w > h ? 480 : 270}:-2,tile=${w > h ? "4x3" : "6x2"}:padding=6:color=gray`, "-frames:v", "1", opt.sheet]); r.status ? bad(`could not make the sheet: ${r.stderr.trim()}`) : console.log(`wrote ${opt.sheet}: 12 moments, ${(length / 12).toFixed(2)} s apart. Look at it.`); }
for (const x of problems) console.log(`PROBLEM  ${x}`);
for (const x of notes) console.log(`note     ${x}`);
console.log(problems.length ? `${problems.length} problem(s)` : "no problems found by measuring; you still need to look and listen");
process.exit(problems.length ? 1 : 0);
