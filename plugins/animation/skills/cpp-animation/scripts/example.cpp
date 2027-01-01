// A 5 second logo intro. Build: clang++ -std=c++17 -O2 -pthread example.cpp -o example && ./example
#include "frames.hpp"
using namespace fr;

int main(int argc, char** argv) {
  Video v;
  v.seconds = 5;
  v.blur = 4;
  const Font font = Font::system();
  const Text title(font, "Studio", 200, -4);  // laid out once, drawn many times
  const double floorY = 640, radius = 74, gap = 50, left = (v.width - (radius * 2 + gap + title.width)) / 2;

  return render(v, [&](Canvas& c, double t) {
    c.background(radial(960, 480, 1200, "#26304d", "#0d1122"));

    // Ball: falls, squashes on contact, settles.
    double y = bounceHeight(t - .2, .45, .55), x = left + radius;
    double hit = std::exp(-std::pow((t - .65) / .045, 2)) * .28;
    c.soft(x, floorY + 6, radius * (1.5 - .6 * clamp01(y)), 20, Color("#000000").alpha(.55 * (1 - .7 * clamp01(y))));
    c.stretch(x, floorY, 1 + hit, 1 - hit, 0, [&] { c.fill(circle(0, -radius - y * 700, radius), "#ff8a1f"); });

    // Letters: each starts a little after the one before.
    for (size_t i = 0; i < title.glyphs.size(); i++) {
      double since = t - 1.5 - i * .07, p = spring(since, .55, .35);
      const Glyph& g = title.glyphs[i];
      c.at(x + radius + gap + g.x, floorY + (1 - p) * 90, 1, 0, [&] { c.fill(font.shape(g.id, 0, 0, title.size), Color("#fff6ea").alpha(since / .15)); });
    }

    // An underline that draws itself, then everything fades.
    Path line; line.move(left, floorY + 70).line(left + radius * 2 + gap + title.width, floorY + 70);
    c.stroke(trim(line, 0, inOutCubic(progress(t, 2.1, .7))), 8, "#ff8a1f");
    c.fill(rect(0, 0, v.width, v.height), Color("#0d1122").alpha(inOutCubic(progress(t, 4.4, .55))));
  }, argc, argv);
}
