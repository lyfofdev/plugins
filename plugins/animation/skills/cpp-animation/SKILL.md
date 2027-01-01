---
name: cpp-animation
description: Use before writing C++ that makes an animated video, motion graphics, an intro, an explainer or a data animation, and when fixing C++ video output that stutters, flickers, has wrong colors, or differs between runs.
---

# Animated video from C++

`scripts/frames.hpp` in this skill's folder is a tested, single-file renderer: shapes, real fonts, gradients, easing, springs, motion blur, threads and encoding. It needs a C++17 compiler and `ffmpeg`, nothing else. **Copy it next to the new program and use it.** Writing your own rasterizer, letter shapes or ffmpeg pipe costs hours and is where the bugs are.

## Steps

1. Agree the story first: length, size, and what is on screen at each second. If timing or feel matters, also use the `animation-direction` skill.
2. Copy `frames.hpp` next to the program and write `#include "frames.hpp"`. If you cannot copy files, keep that line and add `-I <this skill's folder>/scripts` to the build command instead. Read `scripts/example.cpp`: it shows every main feature in 40 lines.
3. Write one function that draws the frame for time `t`.
4. Build and check a picture of 12 moments before rendering everything. **Open the picture and look at it:**
   ```
   clang++ -std=c++17 -O2 -pthread anim.cpp -o anim     # or g++
   ./anim --sheet sheet.png      # about a second
   ./anim --at 1.2 still.png     # one full-size frame
   ./anim --draft                # half size, to judge movement
   ./anim                        # final
   ```
5. Act on any `CHECK` line the program prints. If you cannot run it or open pictures, say that nobody has looked at the result yet.
6. Render the final and report its length, size and frame count from the program's own output.

## The rules that keep it correct

- **A frame depends only on `t`.** No clock, no `rand()`, no variable that carries over from the last frame. Frames are drawn on several threads and out of order. For randomness use `rnd(i)`. For physics use a formula (`bounceHeight`, `spring`), or simulate once into a `std::vector` before `render` and read from it.
- **Load fonts and build `Text` before `render`**, not inside the frame function.
- **Count time in seconds, not frames,** so changing the frame rate does not change the speed.
- Width and height must be even.
- Turn on `blur = 8` for the final only. It draws every frame eight times.

## What is in the header

| Need | Use |
| --- | --- |
| Share of a move that is done | `progress(t, start, length)`, then `outCubic`, `inOutCubic`, `outExpo`, `outBack` |
| Natural arrival | `spring(t - start, settleSeconds, bounce)` |
| Shapes | `circle`, `ellipse`, `rect(x, y, w, h, radius)`, `Path().move().line().quad().cubic().close()` |
| Draw | `c.background`, `c.fill`, `c.stroke`, `c.soft` (shadow or glow), `c.text`, `c.outline` |
| A line that draws itself | `c.stroke(trim(path, 0, p), width, color)` |
| Move, scale, turn one object | `c.at(x, y, scale, degrees, [&]{ ... })`, or `c.stretch` for squash. **Inside, 0,0 is that point**: draw `circle(0, 0, r)`, not `circle(x, y, r)` |
| Zoom or turn the whole scene | `c.zoom(x, y, scale, degrees, [&]{ ... })`. Positions inside do not change |
| Color | `"#ff8a1f"`, `Color("#fff").alpha(p)`, `mix(a, b, p)`, `linear(...)`, `radial(...)` |
| Letters one by one | `text.glyphs[i]` gives `id` and `x`; draw with `font.shape(id, x, y, size)` |
| Sound | `v.audio = "music.wav"`; it is cut or padded to the video length |

Text `y` is the baseline. Hex colors need six or eight digits. Choose a typeface with `Font("/path/file.ttf")`; the default is a bold system font.

## Limits

- Fonts must have TrueType outlines (`.ttf`, most `.ttc`), not `.otf`. Letters are placed left to right without shaping, so Arabic, Hindi and color emoji need another tool. The program says when characters are missing.
- It draws on the processor: good for graphics and text, not for 3D scenes or heavy video layers.
- If the project already uses another graphics library, keep it and apply the rules above.
