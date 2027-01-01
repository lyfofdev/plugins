---
name: animation-direction
description: Use before animating a logo, intro, explainer, title or chart in any tool, and when an animation feels cheap, robotic, rushed, messy or hard to follow even though it renders correctly.
---

# Animation that looks directed

## Plan before code

Write a beat list and agree it: time, what moves, what the viewer should notice, what is heard.

| Time | On screen | Viewer notices | Sound |
| --- | --- | --- | --- |
| 0.0-0.4 | Empty background | Nothing yet | Room tone |
| 0.4-1.2 | Ball drops, settles | The ball | Two soft hits |
| 1.3-2.0 | Name arrives | The name | Rise |
| 2.0-3.5 | Nothing moves | **Reads it** | Tail |

- **One thing to notice at a time.** If two things matter, give them different times.
- **Leave time to read.** About 0.3 seconds a word plus half a second, and at least 1.5 seconds of stillness on the final frame of an intro.
- Ask where it will play. Many people watch with the sound off and on a phone, so the message must work silent and small.

## Timing that feels right

These are starting points at normal size. Larger moves need longer.

| Move | Length | Shape |
| --- | --- | --- |
| Small thing appears | 0.2-0.35 s | Fast start, slow end (`outCubic`) |
| Main element arrives | 0.5-0.8 s | Spring with a small overshoot |
| Something leaves | About two thirds of its arrival | Slow start, fast end |
| Travels across the screen | 0.6-1.0 s | Slow at both ends |
| Letters or list items | 0.03-0.08 s apart | Same move, overlapping |

- **Never use constant speed** except for things that truly have it: a clock hand, a scrolling ticker, a spinner.
- **Overlap.** Start the next move before the last one ends. Waiting for each to finish is what looks robotic.
- **Cause and effect.** Something lands, then the next thing reacts a moment later.
- **Overshoot once, by a little.** Use bounce on one hero element, not on everything.
- Move and fade together, and keep the fade shorter than the move.

## Looks

- Two or three colors and one accent, one typeface in two sizes, one consistent light direction.
- Keep important things within the middle 90% of the picture. On vertical video also stay clear of the bottom quarter, the top tenth and the right edge, where apps draw buttons.
- Motion blur on fast moves. Shadows that tighten as an object nears the floor.
- Avoid flashing more than three times a second; it can trigger seizures.

## Check it

1. Look at a sheet of stills. Is the message clear in each one without its neighbors?
2. Look at the frames around every start and stop for jumps.
3. Check the last frame: it is the one people remember, and often the thumbnail.
4. You cannot judge movement from stills. Say so, and ask the user to watch it once and name the moment that feels wrong.
