---
name: video-audio
description: Use before mixing music under a voice, leveling loudness, cleaning or replacing sound in a video, and when sound is too quiet, distorted, drowned by music, out of sync, or jumps between clips.
---

# Sound for video

Viewers forgive a soft picture sooner than bad sound. Fix in this order: sync, voice, music, final loudness.

## Measure first

```
ffmpeg -hide_banner -nostdin -i in.mp4 -af ebur128=peak=true -f null - 2>&1 | tail -14
```

`I` is overall loudness, `Peak` the highest point. Common targets, which platforms can change: **-14 LUFS** for YouTube and social, **-16** for podcasts and the web, and peaks no higher than **-1 dBTP**.

## Final loudness: two passes

One pass of `loudnorm` guesses and can pump up and down. Measure, then apply:

```
ffmpeg -hide_banner -nostdin -i mix.wav -af loudnorm=I=-14:TP=-1.5:LRA=11:print_format=json -f null - 2> ln.txt
# put the five values from ln.txt here
ffmpeg -y -i mix.wav -af "loudnorm=I=-14:TP=-1.5:LRA=11:measured_I=…:measured_TP=…:measured_LRA=…:measured_thresh=…:offset=…:linear=true,aresample=48000" final.wav
```

- Keep `aresample=48000`; `loudnorm` can otherwise output 192 kHz.
- If very quiet speech cannot reach the target without hitting the peak limit, it switches to changing the level as it goes. Compress the voice gently first.
- Do this **once, on the finished mix**, not on each clip and again at the end.

## Music under a voice

Lower the music only while someone speaks:

```
[1:a]volume=0.35[m];[0:a]asplit=2[voice][key];
[m][key]sidechaincompress=threshold=0.03:ratio=8:attack=20:release=400[duck];
[voice][duck]amix=inputs=2:duration=first:normalize=0[mix]
```

- **`normalize=0` matters.** Without it `amix` lowers every input.
- Music should sit roughly 15-20 dB below the voice while it speaks. Measure both separately.
- Fade music in and out (`afade`). Use `duration=first` so it ends with the video.
- Check the user has the right to use the music. Apps mute or remove videos over it.

## Voice

- Light cleaning only: `highpass=f=80`, then `afftdn=nr=10` for steady hiss. Strong noise removal sounds watery.
- Mono recordings: convert to stereo so the voice is not only on the left.
- Match clips to each other before mixing, so the level does not jump at cuts.

## Keep the picture untouched

When only the sound changes: `-map 0:v -map "[mix]" -c:v copy -c:a aac -b:a 192k`.

## Before you finish

Measure again and compare sound length with picture length (within 0.1 s). You cannot hear it. Say that, give the numbers, and ask the user to listen once on phone speakers and once on headphones.
