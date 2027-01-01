---
name: video-captions
description: Use before adding captions, subtitles or on-screen text to a video, and when ffmpeg says "No such filter" for subtitles or drawtext, captions are late, hidden by app buttons, unreadable, or the render never ends.
---

# Captions

## Which way

| Situation | Do |
| --- | --- |
| The player supports captions (YouTube, a website) | Ship a separate `.srt` or `.vtt`. Viewers can turn it off, translate it and search it |
| Social apps, or it must always show | Burn it in, below |

## Burn in

Many ffmpeg builds, including Homebrew's normal one, have no `subtitles` or `drawtext`. This skill includes a renderer that does not need them. It needs a C++ compiler and `ffmpeg`:

```
S=<this skill's folder>/scripts
clang++ -std=c++17 -O2 -pthread "$S/captions.cpp" -o captions      # or g++
./captions edited.mp4 captions.srt final.mp4
```

Options: `--size 72`, `--y 0.68` (middle of the text as a share of the height), `--color "#ffd23f"`, `--max-words 4` for short bursts, and `FONT=/path/font.ttf` in front to change the typeface. It handles rotation, wrapping, quotes and accents, copies the sound untouched, and warns about text that is too fast, too long, overlapping, or missing from the font. Act on every `check` line.

If a script must run on its own later, **copy `captions.cpp` and `frames.hpp` next to it**.

Already have `subtitles`? Confirm with `ffmpeg -hide_banner -filters | grep -w subtitles`; then libass is fine too. On a Mac, `brew install ffmpeg-full` adds it, but it is large and not on the `PATH`, so ask first. Do not overlay one looping image per caption: it is slow, and may never end.

## Getting the words

- Transcribe on this computer if a tool is already installed (`whisper-cli`, `whisper`). Online services receive the recording: name the service and ask first. Never take an API key in chat.
- Ask for word timings. Caption times must match the **finished** edit, so burn captions last. If footage was cut, new time = old time - cut start + where the piece begins.
- Read the text through for names, numbers and prices. Ask about anything uncertain instead of guessing.

## Good captions

- One or two lines, at most about 21 characters a second, shown for at least 0.8 s.
- Break lines at natural pauses, not inside a name or after "the".
- Vertical video: keep text out of the bottom quarter and right edge, where the app puts its buttons. The default position does this.
- For deaf viewers, include sounds that matter, such as [phone rings], and who is speaking when it is unclear.

## Check

Save a frame from the middle of the first, the longest and the last caption, and look at them:
`ffmpeg -v error -y -ss 4.2 -i final.mp4 -frames:v 1 check.png`
