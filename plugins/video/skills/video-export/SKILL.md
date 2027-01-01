---
name: video-export
description: Use before exporting, compressing or converting video for Instagram, TikTok, YouTube, a website or a client, and when a file will not play in Safari or QuickTime, looks washed out, is too large, starts slowly or gets rejected.
---

# Export video that plays everywhere

## The safe file

```
ffmpeg -y -i master.mov -vf "scale=1080:1920:flags=lanczos:out_color_matrix=bt709:out_range=tv,setsar=1,fps=30,format=yuv420p,setparams=color_primaries=bt709:color_trc=bt709:colorspace=bt709" \
-c:v libx264 -crf 20 -preset slow -c:a aac -b:a 192k -ar 48000 -movflags +faststart out.mp4
```

| Part | Without it |
| --- | --- |
| `format=yuv420p` | Plays in VLC, not in Safari or QuickTime |
| `+faststart` | The web page waits for the whole file |
| BT.709 conversion and labels | Colors shift between players. Labels alone do not convert anything |
| Even width and height | The encoder refuses, or players show a green edge |
| `-tag:v hvc1` (only for HEVC) | Apple devices will not open it |

`setparams` is right only for normal (SDR) footage. Check `color_transfer` first: `smpte2084` or `arib-std-b67` means HDR, which needs tone mapping.

## For each place

Limits change, so check the current help page before relying on a number.

| Place | Start with |
| --- | --- |
| Reels, TikTok, Shorts | 1080x1920, 30 fps, H.264, `-crf 18`, about -14 LUFS |
| YouTube | Native size and frame rate, `-crf 16`; upload quality because it is compressed again |
| Website background | 1280 wide, no sound (`-an`), `-crf 28`, under about 3 MB, `muted playsinline` and a `poster` image |
| Website player | H.264 mp4 as the fallback; AV1 or VP9 first if size matters |
| Client or editor | ProRes (`-c:v prores_ks -profile:v 3 -pix_fmt yuv422p10le`) in `.mov` |

- **Never raise the frame rate or size** to meet a spec; it adds size, not quality.
- Turning wide into tall: crop around the subject. If the subject would be cut off, put the video over a blurred copy of itself.
- **Too large?** Raise `-crf` by 2-4 first, then reduce size. For a hard limit, use two passes with video bitrate = limit in bits × 0.95 ÷ seconds − sound bitrate.
- Hardware encoders (`h264_videotoolbox`, `h264_nvenc`) are fast but need more bits. Use them for drafts.
- Phone files can contain location. Remove it before publishing: `-map_metadata -1`.

## Check the real file

```
node <this skill's folder>/scripts/check-video.mjs out.mp4 --for reel --sheet sheet.png
```

Targets: `reel`, `youtube`, `web`, `podcast`. Fix every PROBLEM, open the sheet and look, then ask the user to play it once on the device it is for.
