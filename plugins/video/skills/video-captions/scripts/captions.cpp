// Burns an .srt file into a video without ffmpeg's subtitles or drawtext filters. MIT, Lyfofdev.
// Build: clang++ -std=c++17 -O2 -pthread captions.cpp -o captions      (g++ works too)
// Use:   ./captions in.mp4 captions.srt out.mp4 [--size 64] [--y 0.68] [--color "#ffffff"] [--max-words 0]
//        --y is the middle of the text, as a share of the height. --max-words 4 shows a few words at a time.
// Set FONT=/path/to/font.ttf to choose the typeface.
#include "frames.hpp"
#include <sstream>
using namespace fr;

struct Cue { double from, to; std::string text; std::vector<Text> lines; };

static std::string run(const std::string& cmd) {
  FILE* p = popen(cmd.c_str(), "r"); std::string s; char b[512];
  while (p && fgets(b, sizeof b, p)) s += b;
  if (!p || pclose(p)) throw std::runtime_error("failed: " + cmd);
  return s;
}
static double stamp(const std::string& s) {
  int h = 0, m = 0, sec = 0, ms = 0;
  if (std::sscanf(s.c_str(), " %d:%d:%d%*[,.]%d", &h, &m, &sec, &ms) < 3) throw std::runtime_error("bad time in the .srt file: " + s);
  return h * 3600 + m * 60 + sec + ms / 1000.;
}
static std::vector<Cue> readSrt(const std::string& path) {
  std::ifstream in(path, std::ios::binary); if (!in) throw std::runtime_error("cannot read " + path);
  std::string all((std::istreambuf_iterator<char>(in)), {}), line; if (all.rfind("\xEF\xBB\xBF", 0) == 0) all.erase(0, 3);
  std::vector<Cue> cues; std::istringstream ss(all); bool inCue = false;
  while (std::getline(ss, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    size_t arrow = line.find("-->");
    if (arrow != std::string::npos) { cues.push_back({stamp(line), stamp(line.substr(arrow + 3)), "", {}}); inCue = true; continue; }
    if (line.find_first_not_of(" \t") == std::string::npos) { inCue = false; continue; }
    if (!inCue) continue;
    std::string clean; bool tag = false;  // drop <i>, <b> and similar
    for (size_t i = 0; i < line.size(); i++) { if (line[i] == '<' && i + 1 < line.size() && (std::isalpha((unsigned char)line[i + 1]) || line[i + 1] == '/')) tag = true; if (!tag) clean += line[i]; if (line[i] == '>') tag = false; }
    cues.back().text += (cues.back().text.empty() ? "" : " ") + clean;
  }
  return cues;
}
static std::vector<std::string> words(const std::string& s) { std::istringstream ss(s); std::vector<std::string> w; std::string x; while (ss >> x) w.push_back(x); return w; }

int main(int argc, char** argv) try {
  if (argc < 4) { std::fprintf(stderr, "use: captions in.mp4 captions.srt out.mp4 [--size N] [--y 0.68] [--color #ffffff] [--max-words N]\n"); return 2; }
  std::string in = argv[1], srt = argv[2], out = argv[3], color = "#ffffff"; double size = 0, yShare = -1; int maxWords = 0;
  for (int i = 4; i < argc; i += 2) { std::string a = argv[i]; if (i + 1 >= argc) throw std::runtime_error(a + " needs a value"); std::string val = argv[i + 1];
    if (a == "--size") size = std::stod(val); else if (a == "--y") yShare = std::stod(val); else if (a == "--color") color = val; else if (a == "--max-words") maxWords = std::stoi(val); else throw std::runtime_error("unknown option " + a); }
  if (in == out) throw std::runtime_error("the output must be a different file");

  // ffmpeg turns phone footage upright before drawing, so ask for the size after rotation.
  std::string probe = "ffprobe -v error -select_streams v:0 -of default=nk=1:nw=1 -show_entries ";
  int w = 0, h = 0; std::istringstream(run(probe + "stream=width,height " + quote(in))) >> w >> h;
  double turn = 0; std::istringstream(run(probe + "stream_side_data=rotation " + quote(in))) >> turn; if (std::fabs(std::fmod(turn, 180)) > 45) std::swap(w, h);
  std::string transfer = run(probe + "stream=color_transfer " + quote(in));
  if (transfer.find("smpte2084") != std::string::npos || transfer.find("arib-std-b67") != std::string::npos) throw std::runtime_error("this is HDR video; convert it to SDR first or the colors will be wrong");
  double length = std::stod(run("ffprobe -v error -show_entries format=duration -of default=nk=1:nw=1 " + quote(in)));
  if (w < 16 || h < 16 || w % 2 || h % 2) throw std::runtime_error("unsupported video size");

  bool tall = h > w; if (!size) size = tall ? w * .068 : h * .052; if (yShare < 0) yShare = tall ? .68 : .88;
  Font font = Font::system(); double maxWidth = w * .84, lineHeight = size * 1.22, last = 0; size_t most = 1; int warnings = 0;
  auto warn = [&](const Cue& c, const char* why) { warnings++; std::fprintf(stderr, "check %.2f s \"%.40s\": %s\n", c.from, c.text.c_str(), why); };

  std::vector<Cue> cues;
  for (Cue& c : readSrt(srt)) {
    if (c.text.empty()) continue;
    if (c.to <= c.from) { warn(c, "ends before it starts, skipped"); continue; }
    if (c.from >= length) { warn(c, "starts after the video ends, skipped"); continue; }
    if (c.to > length + .05) warn(c, "runs past the end of the video");
    size_t chars = Font::utf8(c.text).size(); if (chars / (c.to - c.from) > 21) warn(c, "too fast to read (over 21 characters a second)");
    if (maxWords > 0) {  // share the time by characters, which follows speech better than equal parts
      auto ws = words(c.text); double at = c.from, per = (c.to - c.from) / std::max<size_t>(1, chars);
      for (size_t i = 0; i < ws.size();) { std::string part; for (int k = 0; k < maxWords && i < ws.size(); k++) part += (part.empty() ? "" : " ") + ws[i++]; double end = i >= ws.size() ? c.to : at + per * (Font::utf8(part).size() + 1); cues.push_back({at, end, part, {}}); at = end; }
    } else cues.push_back(c);
  }
  if (cues.empty()) throw std::runtime_error("no captions found in " + srt);
  std::sort(cues.begin(), cues.end(), [](const Cue& a, const Cue& b) { return a.from < b.from; });
  for (size_t i = 0; i < cues.size(); i++) {
    Cue& c = cues[i]; if (i && c.from < cues[i - 1].to - .001) { warn(c, "overlapped the caption before, which now ends earlier"); cues[i - 1].to = c.from; }
    auto ws = words(c.text); size_t lines = 1;  // fewest lines that fit, then the most even split
    for (;; lines++) {
      c.lines.clear(); double total = Text(font, c.text, size).width, goal = total / lines; std::string cur;
      for (auto& x : ws) { std::string next = cur.empty() ? x : cur + " " + x; double a = Text(font, cur, size).width, b = Text(font, next, size).width;
        if (!cur.empty() && (b > maxWidth || (c.lines.size() + 1 < lines && b - goal > goal - a))) { c.lines.emplace_back(font, cur, size); cur = x; } else cur = next; }
      c.lines.emplace_back(font, cur, size); if (c.lines.size() <= lines) break;
    }
    for (auto& l : c.lines) { if (l.width > w * .96) warn(c, "one word is wider than the picture; use a smaller --size"); if (l.missing) warn(c, "some characters are missing from the font; set FONT"); }
    if (c.lines.size() > 2) warn(c, "needs more than two lines; split it");
    most = std::max(most, c.lines.size()); last = std::max(last, c.to);
  }

  // Only the strip that holds text is drawn, which is much faster than full frames.
  int band = std::min(h, int(most * lineHeight + size) / 2 * 2 + 2), top = std::max(0, std::min(h - band, int(h * yShare - band / 2.))) / 2 * 2;
  if (band % 2) band--;
  Video v; v.width = w; v.height = band; v.seconds = std::min(last, length) + .1; v.out = out;
  v.ffmpeg = "-i " + quote(in) + " -filter_complex '[0:v]scale=out_color_matrix=bt709:out_range=tv,format=yuva420p[t];[1:v]format=yuv420p[b];[b][t]overlay=0:" + std::to_string(top) +
    ":eof_action=pass[v]' -map '[v]' -map '1:a?' -c:v libx264 -preset medium -crf 17 -c:a copy -movflags +faststart";
  int code = render(v, [&](Canvas& c, double t) {
    for (const Cue& q : cues) { if (t < q.from - 1e-6 || t >= q.to - 1e-6) continue;
      double first = band / 2. - (q.lines.size() - 1) * lineHeight / 2 + size * .35;
      for (size_t i = 0; i < q.lines.size(); i++) { c.outline(q.lines[i], w / 2., first + i * lineHeight, size * .2, Color("#000000").alpha(.92), .5); c.text(q.lines[i], w / 2., first + i * lineHeight, Color(color.c_str()), .5); } }
  });
  if (!code) std::printf("%zu captions on %dx%d, %d warning(s)\n", cues.size(), w, h, warnings);
  return code;
} catch (const std::exception& e) { std::fprintf(stderr, "captions: %s\n", e.what()); return 1; }
