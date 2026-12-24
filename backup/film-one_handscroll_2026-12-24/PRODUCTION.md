# Production contract (read after CLAUDE.md, docs/01, docs/02, docs/04 and skills/)

One film, 96 s, 24 fps, 1920x1080, painted entirely by the C++ engine in `src/`. No external art. `references/*.png` are art direction only: look at them, never load them. No text, no audio.

## Engine in five minutes
- `src/engine/core.h` maths, seeded noise (`gn`, `fbm`, `fbm01`, `worley`), `Rng`, palette `pal::`, keyframes `curve()`.
- `src/engine/paint.h` the brush. `Painter p; p.stroke(cr({{x,y,halfwidth,load},...}), Brush{...}); p.line(points, halfwidth, colour); p.fill(path, Fill{...}); p.func(bbox, shader)`. Pigment is transmittance (stains multiply, `body=1` is opaque gouache/gofun/gold). Every texel has an ARRIVAL value 0..1.
- A `Sheet` is a baked painting: `static Reg r("w_name", {x0,y0,x1,y1}, texelsPerUnit, [](Painter& p){...});` stored in `cache/`, sampled with mips through a real perspective camera at elevation `elev` (world units above the page; negative = behind). Parallax comes from `elev`.
- A passage `void passXxx(Scene& s, float t)` appends `Layer`s each frame: `Layer l = sheetLayer("w_name", elev, order); l.reveal = true; l.tau = <ink clock 0..1>; l.soft = .05; l.warp = [t](V2 w){ return V2{dx,dy}; }; s.layers.push_back(l);`
  `reveal`: ink appears where arrival < tau, darker and wet at the front. `warp`: sampling displacement (wind, breathing). `mask`: extra opacity. `shader`: procedural pigment on a lattice. `light=true`: multiplicative light (lamp glow >1, dusk <1).
- Live drawing (figures, birds, thread): build a `Painter` per frame, `s.layers.push_back(liveLayer(p, s, bbox, elev, order));`. All animation is a pure function of t. Seed by object id. No state between frames.
- Elevation rule: camera height is 2304/zoom units above the page. Elevations near that height fly past the lens.
- Transparent washes over dark marks do not lighten them. For something in FRONT of dark bark put an opaque paper-coloured or pigment underlayer (`body` .85-1) first.
- Scale: adult = 10 units. Coordinates and shared splines live in `src/scenes/geo.h`. Camera in `src/scenes/film.cpp` (lead owns it; ask for changes in your report).

## Commands (this machine is shared: 8 busy cores, no GPU. Use `--threads 3`, bake only what changed, iterate with `--q 0.4`, keep every command under about a minute)
- Whole film: `make -j4` -> `bin/miracles`; sheets live in `cache/` (`SUMI_CACHE` selects another folder; leave it and `SIS_Q` unset for final work). Animatic: `tools/animatic.sh start end out.mp4 width`; pops and freezes: `tools/motion_audit.py file firstframe`; finished lossless sections with their seams: `tools/audit_parts.sh [first last]`; encode against lossless: `tools/psnr_parts.sh`; hashes: `tools/manifest.py`; master: `tools/render_film.sh` (resumable), `tools/encode_master.sh`, `tools/deliver.sh`.
- Private build: `make -j3 BD=build_X BIN=bin/X SCENES="src/scenes/film.cpp src/scenes/<your files>"` (passages are weak symbols, so any subset links).
- `bin/X list`; `bin/X bake w_trunk 'hb_*' --q 0.4 --threads 3`; `bin/X plate w_trunk out.png [x0 y0 x1] --w 1600` (flat view of sheets, comma separated names stack them)
- `SUMI_CAM="x,y,zoom" bin/X still 25s out.png --w 1280` (any camera at any time; omit SUMI_CAM for the film camera; a bare number is a frame). `bin/X strip 24s 26s 4 4 out.png --w 480` contact sheet every 4 frames. `SUMI_ONLY=world,air` isolates passages.
- LOOK at the PNGs with the Read tool, at full frame and at 1:1 crops. Compare with the boards. Study images go to `studies/<your prefix>_*.png`.

## Layer order bands
0-9 far mountains | 10-19 mid mountains | 20-29 cliffs, earth | 30-39 rear crown | 40-49 trunk, limbs | 50-59 front foliage | 60-79 Hollybank | 80-94 Underbell | 95-99 gate | 100-109 hero leaf | 110-119 winter, shrine | 120-129 heart chamber | 130-139 coin | 140+ air

## Look
Sumi ink and mineral pigment on kozo paper: confident asymmetry, varied line weight, broken dry strokes, pooled edges, generous untouched paper, lost edges into mist. One dominant accent per beat. Rich, authored, specific detail like the boards; never uniform vector shapes, equal spacing, cloned houses, circles-and-triangles people, or noise-textured blobs. Things must survive a 1:1 look at 1080p AND read at thumbnail. Everything alive: wind, water, mist, small human timing offsets. No pseudo-letters anywhere.

## Beats
(Camera times below are the first plan. `src/scenes/film.cpp` is authoritative: Underbell close 46-47.6 s, cross section 50.7-52 s, gate 53.5-59 s, Eve alone 72.3-74.7 s, Lilith alone 75.6-77.7 s, pair 79-84 s.)
| s | beat | centre x,y zoom |
|---|---|---|
| 0-6 | roll exposes ivory, ink drop at 2.5, dive to seed at origin, crack at 6 | 0,0 z21 |
| 8-18.5 | one stroke surges into the tree, forks, cliffs stain, water falls, full crown | 64,-335 z0.6 |
| 21.5-31 | Hollybank: bridge, lantern, adult on ladder and child, bird, breeze | 417..574,-521 z11-18 |
| 31-38 | leaf falls | 640,-452 z9 -> 819,166 z44 |
| 38-43 | leaf decays, red fibres, gold, green shoot | 821,172 z56 |
| 43-48 | light runs down a root to Underbell, lantern gesture repeated | 692,552 z15 |
| 49-52 | through an arch to the whole cross section | 440,60 z0.68 |
| 53-57 | the gate: steward diverts the gold, lamp above flares, lamp below is sheltered by two hands, fissure | 243,170 z13 |
| 57-60 | split climbs the grain, ash dots turn to snow | 128,-70 z3.7 |
| 61-67 | flake lands on the shrine, boughs form an oval, star, thread to the knot | 62,8 z9.4 |
| 67-71 | into the knot | 0,0 z14->98 |
| 71-86 | Eve's face, Lilith's face, the pair | (-1.7,-1.9) z205, (1.6,1.7) z200, 0,0 z98-101 |
| 86-96 | shutters fold, coin relief, lift, toss at 92, apex edge-on at frame 2303 | 0,0 z98 |
