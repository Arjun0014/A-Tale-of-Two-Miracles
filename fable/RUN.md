# RUN - The Heron and the Crow

## State
FINISHED (see QA.md for what was verified). Film one is backed up read-only in `../backup/film-one_handscroll_2026-12-24` and was not touched.

## Files
| file | what |
|---|---|
| `out/heron_and_crow_4k60.mp4` | master, 3840x2160, 60 fps, 7,200 frames, 120 s, silent |
| `out/heron_and_crow_1080p60.mp4` | same frames at 1920x1080, for ordinary screens |
| `out/heron_and_crow_1080p24.mp4` | drawn separately at 24 fps (2,880 frames) for the game pipeline of film one |
| `out/last.png`, `out/paper.png`, `out/coin.json` | last decoded frame, the bare sheet behind it, coin motion (543 poses at 60 fps, throw to apex) |
| `out/contact.png`, `out/review/` | one frame every 3 s; 26 full 4K stills decoded from the master |
| `FABLE.md` | the story, second by second |
| `PAINTERS.md` | how to draw with the engine |

## How it is made
C++20, CPU only, no image inputs, no models, no baked paintings. `src/fude.*` evaluates every brush mark analytically per pixel, per frame: bristles, ink load, flying white, wet edge, side loading, bleed, paper tooth. `src/bird.*` is one 3D skeleton for both birds, one stroke per feather. Everything is a pure function of film time `t`, seeds are fixed, no state between frames, so any frame can be drawn alone and in any order.

| s | source |
|---|---|
| 0-17 | `stroke.cpp` |
| 17-41 | `world.cpp world_wash.cpp world_crag.cpp world_bamboo.cpp` |
| 41-74 | `tree.cpp treekit.cpp people.cpp` |
| 74-92 | `night.cpp` |
| 92-120 | `finale.cpp toss.cpp`, with `coin.cpp`, `people.cpp`, `treekit.cpp` |

## Rebuild
    export FUDE_TMP=<any writable folder>        # caches the paper texture
    make -j8 && cp bin/fable bin/final
    tools/render.sh 3840 60 4                     # resumable sections in out/parts_3840_60
    PRESET=medium tools/encode.sh 3840 60 3840 17 out/heron_and_crow_4k60.mp4
    tools/encode.sh 3840 60 1920 14 out/heron_and_crow_1080p60.mp4
    tools/render.sh 1920 24 4 && tools/encode.sh 1920 24 1920 14 out/heron_and_crow_1080p24.mp4
    python3 tools/check.py out/heron_and_crow_4k60.mp4 3840 2160 60
    tools/deliver.sh

To change one passage: edit it, `make`, look with `bin/fable still|strip|crop`, draft with `tools/draft.sh`, audit with `tools/audit.py`, delete the touched sections in `out/parts_3840_60` (120 frames each, named by first frame) and run the render, encode and deliver steps again.

## Decisions
- 60 fps and no motion blur: blur smeared the drawn feathers (compared at 97 s). Frame n is drawn at n/60 s; t is held at 2879/24 s for the last frames so the coin rests exactly on edge.
- 120 s instead of the 96 s of film one: this story needs it, and the user gave complete freedom apart from the coin ending. No text and no audio were kept.
- Sections are RGB H.264 at crf 4 (visually lossless; true lossless would have been about 60 GB).

## Conditions
8 vCPU AMD EPYC 9B45, 62 GB RAM, no GPU, g++ 13.3, ffmpeg 6.1.1, FILM_SEED 20481225. Three subagents painted (flight; tree and people; night and coin); a fourth, shown only the draft, wrote the critique. The lead wrote the engine, birds, opening, dance and finale, and integrated.
