---
name: video-editing
description: Use before cutting, joining, trimming, cropping, speeding up, reframing or overlaying video with ffmpeg, and when an edit is out of sync, has black or frozen frames, pops at cuts, never finishes, or is rotated wrongly.
---

# Video editing with ffmpeg

## First

1. **Never change or overwrite the originals.** Write to new files.
2. Inspect every input: size, rotation, frame rate, pixel format, and **whether it has sound at all**.
   ```
   ffprobe -v error -show_entries stream=codec_type,codec_name,width,height,pix_fmt,r_frame_rate,avg_frame_rate,sample_rate,channels,duration:stream_side_data=rotation -of default=nw=1 in.mp4
   ```
3. Agree the cut list (start, end, why) before rendering anything long.
4. **Keep footage on this computer.** Transcription and other online services receive the recording, so name the service and ask first. Never ask for an API key in chat; have the user set it as an environment variable.

## Cut and join in one pass

Make every piece identical, then join. This avoids the usual causes of drift and broken joins.

```
ffmpeg -y -i a.mp4 -i b.mp4 -filter_complex "
[0:v]trim=2:5,setpts=PTS-STARTPTS,scale=1080:1920:force_original_aspect_ratio=increase,crop=1080:1920,setsar=1,fps=30,format=yuv420p[v0];
[0:a]atrim=2:5,asetpts=PTS-STARTPTS,aresample=48000,aformat=channel_layouts=stereo,afade=t=in:d=0.02,afade=t=out:st=2.98:d=0.02[a0];
[1:v]trim=0:4,setpts=PTS-STARTPTS,scale=1080:1920:force_original_aspect_ratio=increase,crop=1080:1920,setsar=1,fps=30,format=yuv420p[v1];
anullsrc=r=48000:cl=stereo:d=4[a1];
[v0][a0][v1][a1]concat=n=2:v=1:a=1[v][a]" -map "[v]" -map "[a]" \
-c:v libx264 -crf 18 -preset medium -c:a aac -b:a 192k -movflags +faststart out.mp4
```

- **A clip without sound** needs `anullsrc` of the same length, or the join fails or drifts.
- The 20 ms fades stop clicks at cuts. For speech, cut in a pause and leave about 0.1 s around words.
- **`-c copy` can only start cleanly at a keyframe.** Use it for rough trims; re-encode for exact ones.
- Encode once. If you need steps, keep the middle files at `-crf 12`.

## Traps

| Symptom | Cause and fix |
| --- | --- |
| Never finishes, file keeps growing | A still image with `-loop 1`, or `anullsrc` without a length. Do not loop images for `overlay`: a single image already stays on screen. Otherwise add `-t` |
| Overlay shows its middle, not its start | `setpts=PTS-STARTPTS+T/TB` on the overlay, where T is when it appears |
| Sound drifts on phone or screen recordings | Variable frame rate. Add `fps=` before any cut |
| Very slow | `-ss` before `-i` for long inputs; scale 4K down first; `-preset veryfast` for drafts |
| Washed-out phone footage | It is HDR. Convert it on purpose; if the build lacks `zscale`, say so |
| Script hangs or eats input in a loop | Add `-nostdin` |

## Prove it

```
node <this skill's folder>/scripts/check-video.mjs out.mp4 --for reel --seconds 11 --sheet sheet.png
```

It measures length, sync, format, loudness, black and frozen parts. Fix every PROBLEM, **open the sheet and look at it**, and look at a frame just before and after each cut. You cannot hear the result: say so, and report the numbers.
