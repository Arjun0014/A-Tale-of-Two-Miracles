# Cloud studio • start from a clean Linux folder

The lightweight baseline uses Node, a native Canvas 2D implementation and FFmpeg. No browser, GUI, audio device, game install or CUDA requirement. The baseline contains an encoder and a moving bar probe only. Author all actual drawing code. A different engine is welcome when you can prove a better result and repeatable export. Keep interfaces simple and every dependency local.

## Setup

From the package root check Node (prefer 22 or 24), npm, Python 3, ffmpeg, ffprobe, free space and libx264. Use locally available binaries first. On a fresh connected machine run:

    npm install --no-audit --no-fund
    npm run probe
    python3 tools/check.py out/probe.mp4 --probe

Keep the generated lockfile with the production source. No external service key is needed. If package downloads are restricted, use available local equivalents such as Cairo, native C++ drawing or Blender's bundled Python. Do not delete useful previous renders. The original package does not include Node binaries or dependencies. If FFmpeg is absent obtain a local executable through normal approved package sources. Record versions and paths. Check the encoder supports the colorspace filter.

## Baseline film interface

Create src/film.cjs. Export an optional async init({width,height,fps}) and a renderFrame(canvas,frame) drawing the complete picture into the supplied fresh sRGB canvas. Frame numbers are absolute. The harness calls frame N once with a new canvas. Retain immutable caches across frames. Never rely on real time. Use local vector layers, procedural textures and geometry. For WebGL or Blender, adapt the export interface and keep the checker. Log a random-access test near the end.

    node tools/render.cjs film 1704 1752
    npm run render
    npm run verify

A range uses inclusive start and exclusive end. It writes out/part-START-END.mp4. For resumable production use adjacent ranges with identical settings. Start with 192 frames per part and measure. A full run writes out/miracles.mp4. Both save representative PNGs. Only completed segments lose the .partial suffix. Keep failed or obsolete parts out of the merge. Build a concat file with paths relative to out/ and numeric order, e.g. a line reading file 'part-0-192.mp4' followed by file 'part-192-384.mp4' and so on through 2304. For presentation timestamps at 24 fps use segment lengths divisible by 24 where possible.

    ffmpeg -v error -f concat -safe 0 -i out/list.txt -map 0:v:0 -c copy -an -movflags +faststart out/miracles.mp4
    python3 tools/check.py out/miracles.mp4

If concat changes timestamps, rerender a single stream or combine lossless intermediate frames at 24 fps. Recheck the final master. Keep files local. Use the spare storage for detail studies rather than duplicate entire PNG runs. Profile the worst 48 frames. Cull invisible sheets by camera bounds. Cache deterministic painted tiles with generous bleed beyond seams. Use higher-resolution authored marks for the zoom. Optimise before lowering quality.

## Recovery

Write RUN.md with decisions, scene completeness, current seed, source revision, cache versions, segment ranges, last inspection and next command. On resume verify that source and dependencies still match previous sections. Remake adjacent sections when camera or lighting changes cross their borders. Save the film on this machine only. A final report should name the exact output directory.
