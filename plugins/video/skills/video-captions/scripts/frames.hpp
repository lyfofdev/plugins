// frames.hpp: draw animated video in C++17 with no libraries. Needs ffmpeg on PATH to encode.
// Every frame is a pure function of time, so results repeat exactly. MIT, Lyfofdev.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

namespace fr {

// ---------- Timing ----------
inline double clamp01(double x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
inline double lerp(double a, double b, double p) { return a + (b - a) * p; }
// 0 before `start`, 1 after `start + length`.
inline double progress(double t, double start, double length) { return length <= 0 ? (t >= start) : clamp01((t - start) / length); }
inline double inCubic(double p) { return p * p * p; }
inline double outCubic(double p) { p = 1 - p; return 1 - p * p * p; }
inline double inOutCubic(double p) { return p < .5 ? 4 * p * p * p : 1 - std::pow(-2 * p + 2, 3) / 2; }
inline double outExpo(double p) { return p >= 1 ? 1 : 1 - std::pow(2, -10 * p); }
inline double outBack(double p, double overshoot = 1.4) { p -= 1; return 1 + (overshoot + 1) * p * p * p + overshoot * p * p; }
// 0 to 1 with a natural settle. `t` is seconds since it began. bounce 0 = none, 0.6 = lively.
inline double spring(double t, double settleSeconds = .6, double bounce = .25) {
  if (t <= 0) return 0;
  double z = std::max(.05, 1 - bounce), w = 5 / (z * settleSeconds);
  if (z >= .999) return 1 - std::exp(-w * t) * (1 + w * t);
  double d = w * std::sqrt(1 - z * z);
  return 1 - std::exp(-z * w * t) * (std::cos(d * t) + z * w / d * std::sin(d * t));
}
// Height (1 to 0) of a dropped ball. `fall` = seconds of the first fall, `keep` = speed kept per bounce.
inline double bounceHeight(double t, double fall, double keep = .6) {
  if (t <= 0) return 1;
  if (t < fall) return 1 - (t / fall) * (t / fall);
  t -= fall;
  for (double v = keep; v > .04; v *= keep) {
    double air = 2 * fall * v;
    if (t < air) { double x = t / air; return 4 * v * v * x * (1 - x); }
    t -= air;
  }
  return 0;
}
// Repeatable "random" number from 0 to 1. Use this, never rand() or the clock.
inline double rnd(uint32_t a, uint32_t b = 0) {
  uint32_t h = a * 374761393u + b * 668265263u + 1274126177u;
  h = (h ^ (h >> 13)) * 1274126177u; h ^= h >> 16; h *= 2246822519u; h ^= h >> 13;
  return h / 4294967296.0;
}

// ---------- Color: linear light inside, sRGB outside ----------
inline float toLinear(float c) { return c <= .04045f ? c / 12.92f : std::pow((c + .055f) / 1.055f, 2.4f); }
inline float toSrgb(float c) { return c <= .0031308f ? c * 12.92f : 1.055f * std::pow(c, 1 / 2.4f) - .055f; }
struct Color {
  float r = 0, g = 0, b = 0, a = 1;
  Color() = default;
  Color(float r_, float g_, float b_, float a_ = 1) : r(r_), g(g_), b(b_), a(a_) {}
  // "#ff7a1a", or "#ff7a1a80" with alpha.
  Color(const char* hex) {
    std::string s = hex; if (!s.empty() && s[0] == '#') s.erase(0, 1);
    if ((s.size() != 6 && s.size() != 8) || s.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos) throw std::runtime_error(std::string("bad color ") + hex);
    auto at = [&](int i) { return std::stoi(s.substr(i, 2), nullptr, 16) / 255.f; };
    r = toLinear(at(0)); g = toLinear(at(2)); b = toLinear(at(4)); a = s.size() == 8 ? at(6) : 1;
  }
  Color alpha(double k) const { return {r, g, b, float(a * clamp01(k))}; }
};
inline Color mix(Color x, Color y, double p) { float q = float(clamp01(p)); return {x.r + (y.r - x.r) * q, x.g + (y.g - x.g) * q, x.b + (y.b - x.b) * q, x.a + (y.a - x.a) * q}; }

struct Paint {
  Color c0, c1; int kind = 0; double x0 = 0, y0 = 0, x1 = 0, y1 = 0;  // 0 solid, 1 linear, 2 radial
  Paint(Color c) : c0(c), c1(c) {}
  Paint(const char* hex) : Paint(Color(hex)) {}
  Color at(double x, double y) const {
    if (!kind) return c0;
    double dx = x1 - x0, dy = y1 - y0;
    double p = kind == 1 ? ((x - x0) * dx + (y - y0) * dy) / std::max(1e-9, dx * dx + dy * dy) : std::hypot(x - x0, y - y0) / std::max(1e-9, x1);
    return mix(c0, c1, p);
  }
};
// Gradient points are in final frame pixels.
inline Paint linear(double x0, double y0, Color a, double x1, double y1, Color b) { Paint p(a); p.c1 = b; p.kind = 1; p.x0 = x0; p.y0 = y0; p.x1 = x1; p.y1 = y1; return p; }
inline Paint radial(double x, double y, double radius, Color inside, Color outside) { Paint p(inside); p.c1 = outside; p.kind = 2; p.x0 = x; p.y0 = y; p.x1 = radius; return p; }

// ---------- Shapes ----------
struct Pt { double x, y; };
struct Path {
  std::vector<std::vector<Pt>> lines;  // curves are flattened as they are added
  Path& move(double x, double y) { lines.push_back({{x, y}}); return *this; }
  Path& line(double x, double y) { if (lines.empty()) return move(x, y); lines.back().push_back({x, y}); return *this; }
  Path& quad(double cx, double cy, double x, double y, int n = 12) {
    if (lines.empty()) move(cx, cy);
    Pt a = lines.back().back();
    for (int i = 1; i <= n; i++) { double t = double(i) / n, u = 1 - t; line(u * u * a.x + 2 * u * t * cx + t * t * x, u * u * a.y + 2 * u * t * cy + t * t * y); }
    return *this;
  }
  Path& cubic(double ax, double ay, double bx, double by, double x, double y, int n = 24) {
    if (lines.empty()) move(ax, ay);
    Pt p = lines.back().back();
    for (int i = 1; i <= n; i++) { double t = double(i) / n, u = 1 - t, c0 = u * u * u, c1 = 3 * u * u * t, c2 = 3 * u * t * t, c3 = t * t * t; line(c0 * p.x + c1 * ax + c2 * bx + c3 * x, c0 * p.y + c1 * ay + c2 * by + c3 * y); }
    return *this;
  }
  Path& close() { if (!lines.empty() && !lines.back().empty()) lines.back().push_back(lines.back().front()); return *this; }
};
inline Path circle(double x, double y, double r) { Path p; for (int i = 0; i <= 96; i++) { double a = i * 2 * M_PI / 96; p.line(x + r * std::cos(a), y + r * std::sin(a)); } return p; }
inline Path ellipse(double x, double y, double rx, double ry) { Path p = circle(0, 0, 1); for (auto& q : p.lines[0]) q = {x + q.x * rx, y + q.y * ry}; return p; }
// x, y is the top left corner.
inline Path rect(double x, double y, double w, double h, double r = 0) {
  Path p; r = std::max(0., std::min(r, std::min(w, h) / 2));
  if (r <= 0) return p.move(x, y).line(x + w, y).line(x + w, y + h).line(x, y + h).close();
  const double cx[4] = {x + w - r, x + w - r, x + r, x + r}, cy[4] = {y + r, y + h - r, y + h - r, y + r};
  for (int k = 0; k < 4; k++) for (int i = 0; i <= 16; i++) { double a = (k - 1 + i / 16.) * M_PI / 2; p.line(cx[k] + r * std::cos(a), cy[k] + r * std::sin(a)); }
  return p.close();
}
// The part of a path between two fractions of its length, for lines that draw themselves.
inline Path trim(const Path& p, double from, double to) {
  double total = 0; for (auto& l : p.lines) for (size_t i = 1; i < l.size(); i++) total += std::hypot(l[i].x - l[i - 1].x, l[i].y - l[i - 1].y);
  double a = clamp01(from) * total, b = clamp01(to) * total, at = 0; Path out;
  for (auto& l : p.lines) { bool open = false; for (size_t i = 1; i < l.size(); i++) {
    double d = std::hypot(l[i].x - l[i - 1].x, l[i].y - l[i - 1].y), s = std::max(a, at), e = std::min(b, at + d);
    if (d > 0 && e > s) { auto f = [&](double q) { q = (q - at) / d; return Pt{lerp(l[i - 1].x, l[i].x, q), lerp(l[i - 1].y, l[i].y, q)}; };
      Pt u = f(s), v = f(e); if (!open) { out.move(u.x, u.y); open = true; } out.line(v.x, v.y); }
    at += d; } }
  return out;
}

// ---------- Fonts: TrueType outlines (.ttf, and the first face of .ttc) ----------
class Font {
  std::vector<uint8_t> d; uint32_t base = 0; std::map<std::string, uint32_t> tab; int longLoca = 0, nHm = 0, nGlyphs = 0; uint32_t cmap4 = 0, cmap12 = 0;
  uint32_t u8(uint32_t o) const { return o < d.size() ? d[o] : 0; }
  uint32_t u16(uint32_t o) const { return u8(o) << 8 | u8(o + 1); }
  int s16(uint32_t o) const { return int16_t(u16(o)); }
  uint32_t u32(uint32_t o) const { return u16(o) << 16 | u16(o + 2); }
  uint32_t T(const char* n) const { auto i = tab.find(n); return i == tab.end() ? 0 : i->second; }
  void outline(int g, Path& out, double a, double b, double c, double e, double dx, double dy, int depth) const {
    if (g < 0 || g >= nGlyphs || depth > 6) return;
    uint32_t l = T("loca"), o0 = longLoca ? u32(l + g * 4) : u16(l + g * 2) * 2, o1 = longLoca ? u32(l + g * 4 + 4) : u16(l + g * 2 + 2) * 2;
    if (o1 <= o0) return;
    uint32_t p = T("glyf") + o0; int nc = s16(p); p += 10;
    auto X = [&](double x, double y) { return Pt{a * x + c * y + dx, b * x + e * y + dy}; };
    if (nc < 0) {
      for (uint32_t fl = 32; fl & 32;) {
        fl = u16(p); int sub = u16(p + 2); p += 4; double tx, ty, m[4] = {1, 0, 0, 1};
        if (fl & 1) { tx = s16(p); ty = s16(p + 2); p += 4; } else { tx = int8_t(u8(p)); ty = int8_t(u8(p + 1)); p += 2; }
        if (!(fl & 2)) tx = ty = 0;
        if (fl & 8) { m[0] = m[3] = s16(p) / 16384.; p += 2; }
        else if (fl & 64) { m[0] = s16(p) / 16384.; m[3] = s16(p + 2) / 16384.; p += 4; }
        else if (fl & 128) { for (int i = 0; i < 4; i++) m[i] = s16(p + i * 2) / 16384.; p += 8; }
        Pt t = X(tx, ty);
        outline(sub, out, a * m[0] + c * m[1], b * m[0] + e * m[1], a * m[2] + c * m[3], b * m[2] + e * m[3], t.x, t.y, depth + 1);
      }
      return;
    }
    std::vector<int> ends; for (int i = 0; i < nc; i++, p += 2) ends.push_back(u16(p));
    int n = ends.empty() ? 0 : ends.back() + 1; p += 2 + u16(p);
    std::vector<uint8_t> f; while (int(f.size()) < n && p < d.size()) { uint8_t v = u8(p++); f.push_back(v); if (v & 8) for (int r = u8(p++); r > 0; r--) f.push_back(v); }
    f.resize(n); std::vector<double> x(n), y(n); int v = 0;
    for (int i = 0; i < n; i++) { if (f[i] & 2) { int q = u8(p++); v += f[i] & 16 ? q : -q; } else if (!(f[i] & 16)) { v += s16(p); p += 2; } x[i] = v; }
    v = 0; for (int i = 0; i < n; i++) { if (f[i] & 4) { int q = u8(p++); v += f[i] & 32 ? q : -q; } else if (!(f[i] & 32)) { v += s16(p); p += 2; } y[i] = v; }
    for (int s = 0, k = 0; k < nc; s = ends[k++] + 1) {
      int m = ends[k] - s + 1; if (m < 2) continue;
      auto on = [&](int i) { return (f[s + i % m] & 1) != 0; }; auto P = [&](int i) { return X(x[s + i % m], y[s + i % m]); };
      auto mid = [](Pt q, Pt r) { return Pt{(q.x + r.x) / 2, (q.y + r.y) / 2}; };
      int st = 0; while (st < m && !on(st)) st++;
      Pt start = st < m ? P(st) : mid(P(0), P(m - 1)); if (st == m) st = m - 1;
      out.move(start.x, start.y);
      for (int i = 1; i <= m; i++) { if (on(st + i)) { Pt q = P(st + i); out.line(q.x, q.y); } else { Pt c1 = P(st + i), e1 = i == m ? start : on(st + i + 1) ? P(st + i + 1) : mid(c1, P(st + i + 1)); out.quad(c1.x, c1.y, e1.x, e1.y, 8); } }
      out.close();
    }
  }
 public:
  std::string file; double unitsPerEm = 1000, ascent = 0, descent = 0;
  explicit Font(const std::string& path) : file(path) {
    std::ifstream in(path, std::ios::binary); d.assign(std::istreambuf_iterator<char>(in), {});
    if (d.size() < 12) throw std::runtime_error("cannot read font " + path);
    if (!std::memcmp(d.data(), "ttcf", 4)) base = u32(12);
    for (uint32_t i = 0, n = u16(base + 4); i < n; i++) { uint32_t r = base + 12 + i * 16; if (r + 16 <= d.size()) tab[std::string(d.begin() + r, d.begin() + r + 4)] = u32(r + 8); }
    for (const char* t : {"glyf", "loca", "cmap", "head", "hhea", "hmtx", "maxp"}) if (!T(t)) throw std::runtime_error(path + " has no TrueType outlines; use a .ttf file");
    unitsPerEm = u16(T("head") + 18); longLoca = u16(T("head") + 50); nGlyphs = u16(T("maxp") + 4); nHm = u16(T("hhea") + 34);
    ascent = s16(T("hhea") + 4) / unitsPerEm; descent = -s16(T("hhea") + 6) / unitsPerEm;
    for (uint32_t c = T("cmap"), i = 0, n = u16(c + 2); i < n; i++) { uint32_t o = c + u32(c + 4 + i * 8 + 4), pl = u16(c + 4 + i * 8); if (pl != 0 && pl != 3) continue; if (u16(o) == 4) cmap4 = o; if (u16(o) == 12) cmap12 = o; }
  }
  int glyph(uint32_t cp) const {
    if (cmap12) for (uint32_t i = 0, n = u32(cmap12 + 12); i < n; i++) { uint32_t g = cmap12 + 16 + i * 12; if (cp >= u32(g) && cp <= u32(g + 4)) return int(u32(g + 8) + cp - u32(g)); }
    if (cmap4 && cp < 65536) { uint32_t n = u16(cmap4 + 6), e = cmap4 + 14, s = e + n + 2; for (uint32_t i = 0; i < n; i += 2) if (cp <= u16(e + i)) {
      uint32_t st = u16(s + i), ro = u16(s + 2 * n + i); if (cp < st) return 0; if (!ro) return (cp + u16(s + n + i)) & 65535;
      uint32_t g = u16(s + 2 * n + i + ro + 2 * (cp - st)); return g ? (g + u16(s + n + i)) & 65535 : 0; } }
    return 0;
  }
  double advance(int g) const { return u16(T("hmtx") + std::min(g, nHm - 1) * 4) / unitsPerEm; }
  double kern(int l, int r) const {
    uint32_t k = T("kern"); if (!k || u16(k) != 0) return 0; uint32_t s = k + 4; if ((u16(s + 4) >> 8) != 0) return 0;
    uint32_t key = uint32_t(l) << 16 | uint32_t(r); int lo = 0, hi = int(u16(s + 6)) - 1;
    while (lo <= hi) { int m = (lo + hi) / 2; uint32_t o = s + 14 + m * 6, v = u32(o); if (v == key) return s16(o + 4) / unitsPerEm; if (v < key) lo = m + 1; else hi = m - 1; }
    return 0;
  }
  Path shape(int g, double x, double y, double size) const { Path p; double k = size / unitsPerEm; outline(g, p, k, 0, 0, -k, x, y, 0); return p; }
  static std::vector<uint32_t> utf8(const std::string& s) {
    std::vector<uint32_t> out; for (size_t i = 0; i < s.size();) { uint8_t c = s[i++]; int n = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0; uint32_t v = n ? c & (0x3F >> n) : c; while (n-- && i < s.size()) v = v << 6 | (uint8_t(s[i++]) & 0x3F); out.push_back(v); }
    return out;
  }
  // First usable bold sans font on this computer, or the one named by the FONT variable.
  static Font system() {
    std::vector<std::string> names; if (const char* f = std::getenv("FONT")) names = {f};
    else names = {"/System/Library/Fonts/Supplemental/Arial Bold.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf", "/usr/share/fonts/dejavu-sans-fonts/DejaVuSans-Bold.ttf", "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf", "C:/Windows/Fonts/arialbd.ttf"};
    for (auto& n : names) if (std::ifstream(n).good()) return Font(n);
    throw std::runtime_error("no font found; set FONT=/path/to/font.ttf");
  }
};
struct Glyph { int id; double x, width; };  // x from the start of the text
struct Text {
  const Font* font; double size, width = 0; std::vector<Glyph> glyphs; int missing = 0;
  Text(const Font& f, const std::string& s, double size_, double tracking = 0) : font(&f), size(size_) {
    int prev = -1; for (uint32_t cp : Font::utf8(s)) { int g = f.glyph(cp); if (!g && cp > 32) missing++; if (prev >= 0) width += f.kern(prev, g) * size; double w = f.advance(g) * size; glyphs.push_back({g, width, w}); width += w + tracking; prev = g; }
    if (!glyphs.empty()) width -= tracking;
    if (missing) { static std::mutex lock; static std::set<std::string> told; std::lock_guard<std::mutex> hold(lock); if (told.insert(s).second) std::fprintf(stderr, "frames: %d character(s) of \"%s\" are not in %s\n", missing, s.c_str(), f.file.c_str()); }
  }
};

// ---------- Canvas ----------
class Canvas {
  std::vector<float> acc; struct M { double a = 1, b = 0, c = 0, d = 1, x = 0, y = 0; } m; std::vector<M> saved;
 public:
  int w, h; std::vector<float> px;  // premultiplied linear RGBA
  Canvas(int w_, int h_) : w(w_), h(h_), px(size_t(w_) * h_ * 4) {}
  void reset(double scale) { std::fill(px.begin(), px.end(), 0.f); m = M(); m.a = m.d = scale; saved.clear(); }
  // Inside the function, 0,0 is the point x,y of the outside. Draw the object around 0,0.
  void at(double x, double y, double scale, double degrees, const std::function<void()>& draw) { stretch(x, y, scale, scale, degrees, draw); }
  // Camera move: scale or turn the whole scene around a point. Positions inside stay the same as outside.
  void zoom(double x, double y, double scale, double degrees, const std::function<void()>& draw) { at(x, y, scale, degrees, [&] { at(-x, -y, 1, 0, draw); }); }
  void stretch(double x, double y, double sx, double sy, double degrees, const std::function<void()>& draw) {
    saved.push_back(m); M o = m; double r = degrees * M_PI / 180, c = std::cos(r), s = std::sin(r);
    m.x = o.a * x + o.c * y + o.x; m.y = o.b * x + o.d * y + o.y; m.a = (o.a * c + o.c * s) * sx; m.b = (o.b * c + o.d * s) * sx; m.c = (o.c * c - o.a * s) * sy; m.d = (o.d * c - o.b * s) * sy;
    draw(); m = saved.back(); saved.pop_back();
  }
  void blend(size_t i, Color c, float k) { float a = c.a * k, q = 1 - a; px[i] = c.r * a + px[i] * q; px[i + 1] = c.g * a + px[i + 1] * q; px[i + 2] = c.b * a + px[i + 2] * q; px[i + 3] = a + px[i + 3] * q; }
  void background(const Paint& p) { Color c = p.at(0, 0); for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { if (p.kind) { Color g = p.at((x + .5) / m.a, (y + .5) / m.a); blend((size_t(y) * w + x) * 4, g, 1); } else blend((size_t(y) * w + x) * 4, c, 1); } }
  void fill(const Path& path, const Paint& paint) {
    std::vector<std::vector<Pt>> L; L.reserve(path.lines.size()); double x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9;
    for (auto& l : path.lines) { L.emplace_back(); for (auto& p : l) { Pt q{m.a * p.x + m.c * p.y + m.x, m.b * p.x + m.d * p.y + m.y}; L.back().push_back(q); x0 = std::min(x0, q.x); x1 = std::max(x1, q.x); y0 = std::min(y0, q.y); y1 = std::max(y1, q.y); } }
    if (x1 < x0) return;
    shapes++; if (!(x1 > 0 && y1 > 0 && x0 < w && y0 < h)) { outside++; return; }
    int X0 = std::max(0, int(std::floor(x0))), Y0 = std::max(0, int(std::floor(y0))), X1 = std::min(w, int(std::ceil(x1)) + 1), Y1 = std::min(h, int(std::ceil(y1)) + 1), W = X1 - X0, H = Y1 - Y0, S = W + 2;
    acc.assign(size_t(S) * H, 0.f);
    for (auto& l : L) for (size_t i = 0; i < l.size(); i++) edge(l[i], l[(i + 1) % l.size()], X0, Y0, W, H, S);
    double k = 1 / std::max(1e-9, scale0);
    for (int y = 0; y < H; y++) { float sum = 0; for (int x = 0; x < W; x++) { sum += acc[size_t(y) * S + x]; float c = std::min(1.f, std::fabs(sum)); if (c > .002f) blend((size_t(Y0 + y) * w + X0 + x) * 4, paint.kind ? paint.at((X0 + x + .5) * k, (Y0 + y + .5) * k) : paint.c0, c); } }
  }
  // Round ends and corners.
  void stroke(const Path& path, double width, const Paint& paint) {
    Path o; double r = width / 2;
    for (auto& l : path.lines) for (size_t i = 0; i < l.size(); i++) {
      for (int k = 0; k <= 20; k++) { double a = k * 2 * M_PI / 20; Pt q{l[i].x + r * std::cos(a), l[i].y + r * std::sin(a)}; k ? o.line(q.x, q.y) : o.move(q.x, q.y); }
      if (i) { Pt a = l[i - 1], b = l[i]; double n = std::hypot(b.x - a.x, b.y - a.y); if (n < 1e-9) continue; double dx = (b.y - a.y) / n * r, dy = -(b.x - a.x) / n * r; o.move(a.x + dx, a.y + dy).line(b.x + dx, b.y + dy).line(b.x - dx, b.y - dy).line(a.x - dx, a.y - dy).close(); }
    }
    fill(o, paint);
  }
  // Blurry ellipse for shadows and glows: solid in the middle, gone at the edge.
  void soft(double x, double y, double rx, double ry, Color c) {
    double X = m.a * x + m.c * y + m.x, Y = m.b * x + m.d * y + m.y; rx *= std::hypot(m.a, m.b); ry *= std::hypot(m.c, m.d); if (rx < .5 || ry < .5) return;
    for (int j = std::max(0, int(Y - ry)); j < std::min(h, int(Y + ry) + 1); j++) for (int i = std::max(0, int(X - rx)); i < std::min(w, int(X + rx) + 1); i++) { double q = 1 - std::hypot((i + .5 - X) / rx, (j + .5 - Y) / ry); if (q > 0) blend((size_t(j) * w + i) * 4, c, float(q * q * (3 - 2 * q))); }
  }
  // y is the baseline. align: 0 left, 0.5 center, 1 right.
  void text(const Text& t, double x, double y, const Paint& paint, double align = 0) { for (auto& g : t.glyphs) fill(t.font->shape(g.id, x - t.width * align + g.x, y, t.size), paint); }
  void outline(const Text& t, double x, double y, double width, const Paint& paint, double align = 0) { for (auto& g : t.glyphs) stroke(t.font->shape(g.id, x - t.width * align + g.x, y, t.size), width, paint); }
  double scale0 = 1; long shapes = 0, outside = 0;
 private:
  void edge(Pt p, Pt q, int X0, int Y0, int W, int H, int S) {
    p.x -= X0; q.x -= X0; p.y -= Y0; q.y -= Y0; if (p.y == q.y) return; float dir = 1; if (p.y > q.y) { std::swap(p, q); dir = -1; }
    double k = (q.x - p.x) / (q.y - p.y); if (p.y < 0) { p.x -= p.y * k; p.y = 0; } if (q.y > H) { q.x -= (q.y - H) * k; q.y = H; } if (p.y >= q.y) return;
    double x = p.x;
    for (int y = int(p.y); y < std::min(H, int(std::ceil(q.y))); y++) {
      double top = std::max(double(y), p.y), bot = std::min(double(y + 1), q.y), dy = bot - top, nx = x + k * dy; if (dy <= 0) continue;
      double a = std::min(std::max(std::min(x, nx), 0.), double(W)), b = std::min(std::max(std::max(x, nx), 0.), double(W)); x = nx;
      float* r = &acc[size_t(y) * S]; double area = dir * dy; int i0 = int(a), i1 = int(std::ceil(b));
      if (i1 <= i0 + 1) { double mx = (a + b) / 2 - i0; r[i0] += float(area * (1 - mx)); r[i0 + 1] += float(area * mx); }
      else { double s = 1 / (b - a), x0f = a - i0, a0 = .5 * s * (1 - x0f) * (1 - x0f), x1f = b - i1 + 1, am = .5 * s * x1f * x1f; r[i0] += float(area * a0);
        if (i1 == i0 + 2) r[i0 + 1] += float(area * (1 - a0 - am)); else { double a1 = s * (1.5 - x0f); r[i0 + 1] += float(area * (a1 - a0)); for (int i = i0 + 2; i < i1 - 1; i++) r[i] += float(area * s); double a2 = a1 + (i1 - i0 - 3) * s; r[i1 - 1] += float(area * (1 - a2 - am)); }
        r[i1] += float(area * am); }
    }
  }
};

// ---------- Rendering ----------
struct Video {
  int width = 1920, height = 1080, fps = 30; double seconds = 5; std::string out = "out.mp4", audio;
  int blur = 1;           // motion blur samples per frame: 1 is off, 8 is smooth and about 8 times slower
  double shutter = .5;    // share of the frame time the "camera" is open
  std::string ffmpeg;     // replaces the encoder arguments; frames arrive as input "-" in straight-alpha RGBA
};
using Draw = std::function<void(Canvas&, double t)>;

inline std::string quote(const std::string& s) { std::string o = "'"; for (char c : s) { if (c == '\'') o += "'\\''"; else o += c; } return o + "'"; }
inline void encode(const Video& v, const Draw& draw, const std::string& command, int w, int h, double scale, int frames, const std::function<double(int)>& timeOf) {
  std::signal(SIGPIPE, SIG_IGN);
  static const std::vector<uint8_t> lut = [] { std::vector<uint8_t> l(65536 * 4); for (size_t i = 0; i < l.size(); i++) l[i] = uint8_t(std::min(255.f, toSrgb(i / float(l.size() - 1)) * 255)); return l; }();
  static const std::vector<float> gap = [] { std::vector<float> g(257); for (int i = 0; i < 257; i++) g[i] = toLinear(std::min(1.f, i / 255.f)); return g; }();
  int n = std::max(1, std::min(8, int(std::thread::hardware_concurrency()))); std::vector<std::vector<uint8_t>> out(n, std::vector<uint8_t>(size_t(w) * h * 4));
  std::vector<std::unique_ptr<Canvas>> can; for (int i = 0; i < n; i++) { can.push_back(std::make_unique<Canvas>(w, h)); can[i]->scale0 = scale; }
  FILE* pipe = popen(command.c_str(), "w"); if (!pipe) throw std::runtime_error("cannot start ffmpeg");
  bool ok = true;
  for (int f = 0; f < frames && ok; f += n) {
    std::vector<std::thread> pool; std::vector<std::string> err(n); int k = std::min(n, frames - f);
    for (int j = 0; j < k; j++) pool.emplace_back([&, j] { try {
      Canvas& c = *can[j]; int s = std::max(1, v.blur); std::vector<float> sum; double t = timeOf(f + j);
      for (int q = 0; q < s; q++) { c.reset(scale); draw(c, t + q * v.shutter / (double(v.fps) * s)); if (s > 1) { if (!q) sum.assign(c.px.size(), 0.f); for (size_t i = 0; i < sum.size(); i++) sum[i] += c.px[i] / s; } }
      const std::vector<float>& p = s > 1 ? sum : c.px; uint8_t* o = out[j].data();
      for (size_t i = 0; i < p.size(); i += 4) { float a = std::min(1.f, p[i + 3]), inv = a > 1e-6f ? 1 / a : 0; float noise = float(rnd(uint32_t(i / 4), uint32_t(f + j)));  // noise hides bands in gradients
        for (int ch = 0; ch < 3; ch++) { float x = std::min(1.f, std::max(0.f, p[i + ch] * inv)); int lo = lut[size_t(x * (lut.size() - 1))]; float g0 = gap[lo], g1 = gap[lo + 1]; o[i + ch] = uint8_t(std::min(255, lo + ((g1 > g0 && (x - g0) / (g1 - g0) > noise * .998f + .001f) ? 1 : 0))); }
        o[i + 3] = uint8_t(a * 255 + .5f); }
    } catch (const std::exception& e) { err[j] = e.what(); } });
    for (auto& t : pool) t.join();
    for (int j = 0; j < k; j++) { if (!err[j].empty()) { pclose(pipe); throw std::runtime_error(err[j]); } if (ok) ok = fwrite(out[j].data(), 1, out[j].size(), pipe) == out[j].size(); }
  }
  long shapes = 0, outside = 0; for (auto& c : can) { shapes += c->shapes; outside += c->outside; }
  if (outside * 5 > shapes) std::fprintf(stderr, "frames: CHECK: %ld%% of the shapes were drawn outside the picture. Inside c.at() and c.stretch(), 0,0 is the point you gave; use c.zoom() to scale a whole scene\n", outside * 100 / shapes);
  int code = pclose(pipe); if (!ok || code) throw std::runtime_error("ffmpeg failed, see its message above");
}
// Renders the video. Command line: --sheet sheet.png (12 moments in one picture), --at 2.5 still.png, --draft (half size).
inline int render(Video v, const Draw& draw, int argc = 0, char** argv = nullptr) try {
  std::string mode, file; double at = 0, scale = 1;
  for (int i = 1; i < argc; i++) { std::string a = argv[i]; if (a == "--sheet" && i + 1 < argc) { mode = "sheet"; file = argv[++i]; } else if (a == "--at" && i + 2 < argc) { mode = "at"; at = std::atof(argv[++i]); file = argv[++i]; } else if (a == "--draft") scale = .5; else throw std::runtime_error("unknown option " + a); }
  if (v.width % 2 || v.height % 2 || v.width < 16 || v.height < 16) throw std::runtime_error("width and height must be even");
  int frames = int(std::lround(v.seconds * v.fps)); if (frames < 1) throw std::runtime_error("seconds is too short");
  if (mode == "sheet") scale = 480. / v.width;
  int w = int(v.width * scale) / 2 * 2, h = int(v.height * scale) / 2 * 2;
  std::string in = "ffmpeg -hide_banner -loglevel error -y -f rawvideo -pix_fmt rgba -s " + std::to_string(w) + "x" + std::to_string(h) + " -r " + std::to_string(v.fps) + " -i - ";
  if (mode == "sheet") { encode(v, draw, in + "-vf tile=4x3:padding=6:color=gray -frames:v 1 " + quote(file), w, h, scale, 12, [&](int i) { return (i + .5) * v.seconds / 12; }); std::printf("wrote %s: 12 moments, %.2f s apart, left to right\n", file.c_str(), v.seconds / 12); return 0; }
  if (mode == "at") { encode(v, draw, in + "-frames:v 1 " + quote(file), w, h, scale, 1, [&](int) { return at; }); std::printf("wrote %s\n", file.c_str()); return 0; }
  size_t dot = v.out.rfind('.'); std::string tmp = v.out.substr(0, dot) + ".part" + (dot == std::string::npos ? ".mp4" : v.out.substr(dot));
  std::string enc = v.ffmpeg.empty() ? (v.audio.empty() ? "" : "-i " + quote(v.audio) + " -map 0:v -map 1:a -af apad -c:a aac -b:a 192k -ar 48000 ") + std::string("-t ") + std::to_string(double(frames) / v.fps) +
    " -vf scale=out_color_matrix=bt709:out_range=tv,format=yuv420p,setparams=color_primaries=bt709:color_trc=bt709:colorspace=bt709:range=tv -c:v libx264 -preset medium -crf 16 -movflags +faststart" : v.ffmpeg;
  encode(v, draw, in + enc + " " + quote(tmp), w, h, scale, frames, [&](int i) { return double(i) / v.fps; });
  if (std::rename(tmp.c_str(), v.out.c_str())) throw std::runtime_error("cannot write " + v.out);
  std::printf("wrote %s: %d frames, %dx%d, %d fps, %.2f s\n", v.out.c_str(), frames, w, h, v.fps, double(frames) / v.fps); return 0;
} catch (const std::exception& e) { std::fprintf(stderr, "frames: %s\n", e.what()); return 1; }

}  // namespace fr
