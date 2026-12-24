# A Tale of Two Miracles
## The opening handscroll • standalone studio brief

**This is a comparative model benchmark and a proposed public showcase of the very best Claude and AI can achieve through code.** Other models may be given this same assignment. A viewer will first see the silent film without your explanation. Earn their attention through art direction, movement and storytelling. No benchmark branding, model credits, claims of superiority or technical overlays in the picture.

You are directing, illustrating, animating, rendering and reviewing an original opening film for a fantasy action RPG. This folder contains the whole brief. No game project, character files, prior conversation, cloud GPU, external art or credentials are assumed. Do not ask for them. Deliver a finished film and reproducible source. The old game name is retired. Spell the title **A Tale of Two Miracles** in documentation and metadata. The opening itself has no text.

### Non-negotiable delivery

- **Picture only.** No music, narration, sound effects, generated audio, silence track, subtitles, dialogue, type, logos or watermarks. The optional narration in docs/02 is a timing guide for a different person working later. Never send it to TTS. Do not use audio tools.
- One continuous, visibly hand-painted journey across a physical scroll unrolling left to right, including vertical movement and shifts of scale. One connected geography. No montage, cuts, panel grid, slideshow, flat poster drift, static backgrounds with dust, or sequence of rectangular wipes. Emphasise what the brush does. The paper remains recognisable.
- **96 seconds exactly at 24 constant frames/s.** 2,304 frames numbered 0–2303. 1920 × 1080 landscape, square pixels. Silent H.264 MP4, yuv420p, BT.709, faststart. Render from code offline. Frame 2303 ends at the apex of the coin toss immediately before the player chooses. Do not land, choose, suggest a winner, fade, cut to a menu or play through either face.
- The film is made of original programmed drawings, hand-authored paths, procedural materials and original geometry. Use original procedural stylised figures, physical deformation, articulated action, atmospheric depth and a real camera model. No stock images, footage, character exports, image/video generation, AI plates, auto-tracing, cutouts of the provided images or reproductions of existing IP. Programmatically bake your own drawings and noise for efficiency. Include the generation source for every baked layer.
- Inspect the two PNGs in references/ visually. They are art direction only, never render inputs. Treat each sheet as four separate ideas. They show neither the final aspect ratio nor all story beats. The coin image is a mid-flight material study. End edge-on per docs/01. No art assets are missing.
- Work to completion without review stops. Up to **three simultaneous subagents** if permitted, fewer if memory is tight. The lead owns integration, narrative, timing and final render. Useful assignments are brush and world, figures and gold, independent visual QA. One heavy render at a time. If alone, do each pass sequentially. Keep a RUN.md checkpoint with latest revision, completed renders, shortcomings and exact resume command. Do not buy anything, publish, upload private assets or change machine-wide configuration. Use a local environment.
- Preserve and disclose the original benchmark parameters. Log hardware, dependency versions, renderer backend, seed, subagent count, elapsed time and known limitations. No invented scores or performance claims.

### Read and work in this order

1. Read docs/01_DIRECTOR.md, open both boards, read docs/02_TIMING.md, docs/03_STUDIO.md and docs/04_REVIEW.md. Read the three local skills under skills/ directly even if no skills are installed. See docs/05_GITHUB.md for the verified external reading list and the licensed subset provided. This file and the director's brief govern all choices.
2. Check Node, Python, FFmpeg, available disk, CPU, RAM and actual graphics backend. Smoke-test the export path. The bundled rendering harness is replaceable. It is not the artwork or a finished film. Do not submit its probe. Lock a seed and frame clock.
3. Draw a world map and camera spline. Make the most difficult frames first at delivery resolution: the tree, a living village, a leaf breaking down, the joined babies and a tossed coin. Review these yourself and correct generic imagery. Build a small complete animatic with the exact duration. No approval pause.
4. Render and inspect motion studies of the opening, disappearing leaf, sisters breathing and coin turn. Complete every passage. Do successive passes for layout, figure acting, brush quality, motion continuity and colour. Keep working through imperfect tests. Render the final in recoverable sections, verify continuity and inspect the encoded picture. If a backend fails, switch to a local alternative. Never silently shorten the film.
5. Provide deliverables in docs/04 including the coin handoff, final frame, source, manifest and rebuild commands. Report only what was rendered and tested. A test sheet, player, plan or preview is not the final delivery.


---

# The director's book
## The tale a grandmother would tell before a child makes a choice

One sacred tree, one fallen leaf, two children. If someone sees nothing but the pictures, they should be able to explain why the world needs both sisters.

### World and emotional truth

The First Miracle is an immense living tree grown from one seed. Its crown shelters Hollybank, home of the Children of the Leaf. Underbell, home of the Children of the Root, hangs among its roots. The surface tends growth. Below, decomposition releases nourishment so new life can grow. Both peoples raise children, tend gardens and celebrate winter with lights. The upper society increasingly keeps the tree's gifts for itself. The two communities forget their interdependence.

Eve and Lilith are divine twin daughters of the same heart. Eve is called the Miracle above. Lilith is called the Curse by those who fear decay. Below, her gift is cherished. In this prologue they appear **only as tiny sleeping infants**, equally loved. The game later explores the fallout and asks the player to experience one sister's point of view. Do not show adult warriors, weapons, fighting, raid, villain, loss of powers, ending or sacrifice. No plot explanation is allowed on screen.

Our Christmas motifs are the first snow, a shared lantern custom, a guiding star and the exchange of gifts between neighbours. Avoid holiday clip art. Red first appears as warmth, making it impossible to mistake the Root people for an evil faction.

### The two original boards

![Seed, tree, surface village and leaf](references/01-seed-to-leaf.png)

For both sheets use top left, top right, bottom left, bottom right. Here the seed is a miniature, the tree is cathedral-scale, the village is human-scale and the leaf is a new miniature. Keep the confident asymmetry of the trunk, negative space, atmospheric washes, hairline footbridges and small human gestures. In the village let a child hold a lantern up for someone on a ladder. Give the village a clear crown-level horizon. A small red binding on that lantern will recur underground.

![Underbell, winter shrine, sleeping sisters and gold coin](references/02-root-to-coin.png)

Underbell's largest lights are close enough to show ribs of folded paper. Space the distant ones irregularly, with people in front. Repeat the same lantern gesture in a different household. The winter panel's fine thread becomes gold. The bottom panels establish the sacred embrace and hand-hammered metal. The film's last shot is later than this coin study.

### Palette and mark making

| Pigment | Hex guide | Material and restraint |
|---|---|---|
| Rice paper | #F2E5CC | Warm luminous fibres, irregular felted inclusions and quiet empty space |
| Lampblack | #211E1C | Broken dry marks, violet-brown pooling at saturated edges |
| Mist | #838C92 | Diluted mountain distance and shaded snow, never a grey veil over everything |
| Jade | #487C61 | New leaves, a seam of swaddle, tiny returning shoot |
| Vermilion | #B4402E | Thread, lantern tassel, decomposition and Lilith's wrap |
| Old gold | #BE9044 | Inlaid veins, star, shared heart, engraved coin |
| Gold catchlight | #F8DB89 | Only on a small moving edge or speck |

Begin mostly monochrome. Avoid high saturation across the whole sheet. Keep generous paper reserves and one dominant accent per beat. The twins are the moment of equal green and red weight. Use a value study at thumbnail size. Their heads should read as two tiny rests in one rhythm even without colour.

### Choreography within one painting

Imagine a broad scroll on a dark wooden desk. Only the first seconds need to establish edge, roller and scale. The left end anchors while the right roll travels to screen right, unwinding with believable rotation and a moving contact shadow. The eye dives into the page until it fills the lens. Let motifs cross the moving edge only after paper exists. Move right overall, climb up the trunk, descend a long distance with one leaf, drift along a root and return to the knot. Follow an object before panning elsewhere. Occasionally hold the camera while the drawing does the work. No literal paintbrush is required.

Maintain persistent landmarks. The fork in the trunk seen above the village reappears overhead below. A red tie, three-stroke cloud and one chipped flake of gold act as visual anchors. When returning to a place, show its accumulated marks. Give foreground ink, middle buildings, and distant wash slightly different parallax as if the drawing rises a little from the page. Keep paper fibres locked to the paper itself.

**The leaf is the hinge.** Follow its petiole as it tumbles, cups and foreshortens. A single last vein clings to the skeleton. Touch the ground before pigment leaches down a capillary. Show separation into fragments and fine red fibres. At a root tip they pass gold back into the soil. A green shoot visibly draws from that same line. Let at least a second elapse with dead leaf, thread and new shoot visible together. A viewer should be able to trace the cause by eye.

**The division is a choice.** The same small ladle once filled two lamps. A canopy steward now redirects the little golden channel upward. One lamp burns brighter, the other dwindles. Show someone below sheltering the wick with two hands. Keep both gestures legible and brief. A dark split travels along existing grain. Do not reduce this to a green versus red diagram.

**The sisters are the emotional peak.** The camera enters an oval knot in the living heart. A thin gold membrane makes it a womb-like seed chamber, tender, abstract and fully enclosed. Two fully swaddled babies curl head-to-toe around a soft S-shaped division like two halves of a seed. No literal yin-yang graphic, anatomical detail, nudity, exposed bodies, medical imagery or horror. Show faces with careful expressive paths, closed crescent eyes, tiny cheek wash, hair curls, a folded ear and believable silhouette. Jade wrap with branching leaves around Eve, vermilion root embroidery around Lilith. Equal light, detail, size and dignity. Respect skull shape when turning the second head. Their faces angle gently inward, neither face should read as upside down. Design independently. One sighs, the other settles half a beat later. Draw a shared gold filament through the seam, then let it light both wraps at once. Hold long enough to feel stillness.

**Birth of the coin.** Preserve the circle's centre. The gold outline gains thickness, the S curve becomes a ridge, the wrap stitching separates into two engraved designs. The faces remain whole as the enclosing seed's painted shutters fold over them. Never stretch skin into metal. Lift a solid medallion from the paper with a shadow that stays behind. Give it a small nick, a raised lip, irregular grooves, a leaf on one face, spreading roots on the other. No denomination or lettering. Show both faces equally during one deliberate toss. Put a faint smooth light sweep on the rim.

### A precise handoff to a game we cannot access

Deliver a neutral coin in the air right before the chooser. In the last 3 seconds, centre the travel, tilt the coin around a near-horizontal screen axis and slow its linear rise naturally to zero. In the final frame target centre (960,486) at 1080p, diameter 475 px, rim nearly horizontal, edge on, neither face favoured. Keep warm paper behind it and a faint contact shadow well below. No blank outro, no selection text or cursor. The player chooses later in a separate game. This is a proposed matching pose, not a claim of engine compatibility. Export actual motion data and a clean paper plate so the game team can reproduce it. Keep any additional handle frames outside the master.


---

# Camera score and optional narration
These are eight movements in one continuous drawing. Frame ranges are inclusive. In-camera scale changes and brush events overlap the boundaries. No fades between movements. Narration is **written reference only**. Do not render words or audio. Let the images stand alone. Later recording direction is an older storyteller speaking privately to one child.

| Time | Frames | Visual beat and camera relay |
|---|---|---|
| 00–08 | 0–191 | From near darkness the roller exposes ivory. Ink drops at 2.5 s. Ease close to the fleck. At 6 s seed cracks. Root precedes shoot by a breath. |
| 08–21 | 192–503 | Surge up along one changing-width stroke. Forks catch up, cliffs stain outward, water falls. Withdraw to reveal the full crown, mountain scale and tiny rooftops. Rest on the impossible size. Follow light into one bough. |
| 21–33 | 504–791 | Slide along a canopy bridge, pass near lantern, reveal adult and child working together. One bird clears the roof. Breeze lifts a tassel, then releases the leaf at 31 s. |
| 33–48 | 792–1151 | Fall and drift with the leaf. Land near 38 s, bleed into roots, sprout at 42 s, follow light underneath to a warm city by 45 s. Repeat the family gesture below. |
| 48–60 | 1152–1439 | Draw back through an arch to read the two levels in one cross section. Show the divided supply, lamp sheltered with hands, fissure in the paper. Drifting ash-coloured dots become white snow on ink. |
| 60–71 | 1440–1703 | Follow one flake onto the shrine. Dark high boughs curve into an oval. A first star catches the gold. Its thread leads into the tree knot. Slow approach. |
| 71–86 | 1704–2063 | Move past stitched folds to a sleeping face, discover the answering face, then a balanced pair. Hold the full seed from about 79–84 s with offset breathing and one shared light pulse. |
| 86–96 | 2064–2303 | Membrane closes into relief. First glint of metal, shadow separates. Toss begins about 92 s. See leaf and root, each clearly, then end on the unbiased rim at the apex. |

### Voice guide for the later edit

**00–08**  
Before the mountains had names, there was a seed.

**08–21**  
Its branches held the heavens. Its roots embraced the earth. And from its heart came life. They called it the First Miracle.

**21–33**  
High among the branches, the Children of the Leaf tended every green and growing thing.

**33–48**  
And when a leaf fell, the Children of the Root took it gently apart. What the earth received, it gave back in spring.

**48–60**  
For a thousand winters, they shared one heart. Then, little by little, they forgot it belonged to them both.

**60–71**  
But an old promise spoke of a winter when that heart would beat twice.

**71–86**  
Two daughters. One to bring life into the world. One to return it to the earth. One they would call a miracle. The other… a curse.

**86–96**  
Tell me, little one. When two children are born of a miracle… who decides which one is cursed?

Leave the last breath for the coin. The words reflect what people call the sisters. The imagery should quietly disagree.


---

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


---

# Public showcase and comparative test

Review the silent film full screen at normal speed before reading the story guide again. Could someone identify a common origin, a gift travelling through a fallen leaf, a human decision that breaks the flow, two loved children and a choice still to come? The viewer should care about both sides before seeing the game.

### Suggested equal conditions for every model

Supply the same bundle, boards and narrative, permitted engine access, machine class, time and cost allowance, maximum three helpers, and zero external art. Log actual differences. Compare anonymously with filenames randomised. Keep budget differences visible. A self-review does not establish a winner. No incomplete runs labelled finished.

| Scoring area | Points | What earns them |
|---|---:|---|
| Silent narrative | 20 | The leaf visibly powers new life. A changed human action explains the division |
| Painting | 20 | Authored composition, varied believable pigment, convincing fine detail at full resolution |
| Camera and continuity | 15 | Eye carried by actions, convincing geography, breath and controlled acceleration |
| Character performance | 15 | Specific village acting, tender sleeping twins, both peoples given warmth |
| Motion craft | 10 | Weight, material response, occlusion, no fibre shimmer or repeated mechanical gestures |
| Coin transition | 10 | Clear metamorphosis, both engravings, correct rim at apex, neutral handoff |
| Engineering | 10 | Reproducible source, correct master, documented costs and honest QA |

Hard requirements are original visuals built through code, silent video only, correct frame specification, no on-screen writing and no selection. A submission missing any of these needs correction before scoring.

### Evidence and files

- out/miracles.mp4 plus the source, dependency lock, rebuild commands and machine notes.
- out/last.png from the actual decoded last frame, out/paper.png from the scene without the coin and shadow, and out/coin.json with centre, diameter, camera and coin transform, velocity, light, colour transfer, shadow and last 12 frames' poses. Use pixels from top left and specify units.
- out/review/ with at least one frame per movement, one contact sheet and small studies at entrances and handoffs. Render 12–24 neighbouring frames for difficult moments. Check all seams for jumps. Compare the last frame and clean plate. The PNGs are review files, never an intro slideshow.
- RUN.md and QA.md including defects fixed, reference comparisons, camera and asset decisions, honest limitations and separate human-review status. Include complete source and original procedural generators. Exclude credentials, node_modules and caches.

For an overview and handoff capture use:

    ffmpeg -v error -i out/miracles.mp4 -vf "select=not(mod(n\\,96)),scale=320:180,tile=4x6" -frames:v 1 out/contact.png
    ffmpeg -v error -i out/miracles.mp4 -vf "select=eq(n\\,2303)" -frames:v 1 out/last.png

Inspect for scratches swimming over the page, cloned houses, accidental extra faces, abrupt colour changes, jitter, flicker, banding, accidental pseudo-letters, missing coin thickness and an encoded final-frame flash. Ensure no PNG from references/ is loaded by production code. Rebuild a representative segment without the reference directory mounted.


---

# Production library • purposeful use

Read the three original skills packaged under skills/ as local guides. No installation is necessary. The outside materials are optional reference reading. This studio's original-film rules take priority over every example, especially any requests for generated raster artwork, footage, cloning, audio, user approval loops, external calls or persistent changes.

## Included GitHub material
[Pat Simmons, launch-video-clone](https://github.com/per-simmons/launch-video-clone). MIT notice alongside the local files. This is a **selected snapshot**, not a full install. Use the original-mode discipline, motion analysis, contact sheets and paper staging. Ignore product-launch pacing and cut-heavy examples. The reference skill assumes HyperFrames and companion files that need not be installed. Keep it out of automatically discovered skill folders. Read only what applies. For sheet.py the independent optional requirements are Python, Pillow, NumPy, FFmpeg and ffprobe.

    python3 external/launch-video-clone/scripts/sheet.py out/miracles.mp4 2268 2303 out/coin-review.png 1 288

Verified Git blob identifiers of the included files are in external/BLOBS.txt. For an optional full tree fetch in a separate tools directory, inspect the repository and record its revision before use. No third-party pipeline is mandatory.

## Other resources for a fresh cloud machine

- [HyperFrames](https://github.com/heygen-com/hyperframes) offers another HTML timeline route. If chosen, inspect the repository instructions and install only needed local skills using the project-scoped picker, e.g. npx skills add heygen-com/hyperframes. Use its seekable timeline for camera and frame evaluation.
- [Remotion official agent skills](https://github.com/remotion-dev/skills) are an alternative for frame-based React rendering. Optional npx skills add remotion-dev/skills in a separate working folder. Check framework terms for your use. No React requirement here.
- [Motion Canvas](https://github.com/motion-canvas/motion-canvas) is useful for timeline and shape studies. [Three.js](https://github.com/mrdoob/three.js) is appropriate for true projected scroll geometry, lighting and an engraved coin. Pick one coherent rendering pipeline. Never spend the session installing every option.

## Visual references • take principles only

- Japanese emakimono: continuous pictorial geography and changing scale. Our deliberate traversal is left to right. Sumi-e: economy, pressure, ink load and untouched space.
- Ōkami: the decisive gesture changing an environment. The Tale of the Princess Kaguya: the emotional force of sparse moving lines. GRIS: restrained colour arriving with a story beat. Ghost of Tsushima: a legible silhouette and wind directing the eye in a wide landscape.
- Use the two supplied original boards for actual composition studies. Do not copy a scene, character, proprietary asset or protected emblem. No franchise art is bundled.


---

---
name: handscroll-acting
description: Direct original miniature figures, atmospheric layers and breathing twins.
---
# Draw performances from parts

Use silhouette pose studies before detail. A bridge keeper leans into a suspended load. Plant the feet on the moving deck. Solve shoulder–elbow–wrist to the lantern handle and maintain hand contact until the transfer. One sleeve lags. A child stretches onto tiptoe and drops a heel when released. Repeat the gesture in the roots with a different posture. Vary timing and spacing across households.

Paint the village as architecture with structure. Set footings, posts, eaves, rail and tapered roof edges in perspective. Give the nearest house a recognisable domestic act. Mid-distance houses have two or three selective details. Distant houses are broken strokes in haze. Let a single length of string pass behind a post and reappear under tension. Wind propagates along it. Animate birds with jointed wing poses, plants with hinged petioles and mist with evolving low-frequency boundaries.

For each sister plot a forehead, temple, cheek, jaw and short chin contour before drawing the nose. Fit tiny curved lids over rounded cheeks. Keep fine hair in unequal strokes. Frame the cheek with folds from the wrap. Cover both bodies completely. Use separate face constructions and coordinated but different poses. Draw 3–5 interlocking folds per swaddle. Offset the outer folds only a few pixels during a breath at full HD, with smaller delayed shifts of the embroidered line. Keep eyes closed. No pulsing scale transform of the entire infant. Composite a shell in front to close the seed. Review face crops and full composition before committing to the motion.


---

---
name: handscroll-brush
description: Create art-directed dry ink, capillary wash and gold leaf in code.
---
# Paint with pressure

Begin with three studies on the actual paper shader: one thick turning trunk, one twig with five leaves, one soft mountain. Judge at a 1:1 crop and thumbnail. Stop using the library's default stroker for hero marks.

1. Author cubic spines by hand with pressure, tilt, load and speed keyframes. Resample by arc length. Store tangents and continuous normals. Advance reveal by distance, never control point index. For each sample, offset the two edges independently by a pressure envelope plus correlated seeded noise. Shorten and narrow at the lifted tip.
2. Lay down the belly of a dark stroke, with narrow parallel bristle ribbons. Dry gaps persist along the tangent. A sharp change of direction widens the footprint. Let ink collect where the brush hesitates. Vary starting and ending gestures. Do not cycle identical noise down a trunk.
3. For wash, generate a sparse irregular polygon, subdivide each edge several times with small normal offsets, then stamp related low-opacity variants. Edge darkening belongs only where water evaporates. Let damp borders spread over 8–18 frames using fixed arrival times. Reserve white paper for mist. Mountain washes should have lost edges.
4. Build fibres in sheet coordinates. Use a seeded density map to control absorption at the boundary. Grain must stay attached under zoom. Keep a few recognisable inclusions. Cache once and downsample large scales with proper filtering. Never reseed paper per frame.
5. Break narrow gold strokes into irregular islands with dark ochre gaps. Shift a narrow soft highlight as the angle changes. Preserve matte texture under the highlight. Gold travels through connections before adjoining areas wake.
6. Review 12 consecutive frames around every wet-to-dry event. Fix boiling noise, repeated leaves, uniform sawtooth edges, line popping and halos. Allow some marks to remain unfinished.


---

---
name: handscroll-camera
description: Build a continuous handscroll camera and physical coin transition with a deterministic frame clock.
---
# Camera and metal

Plan the geographical path once. Use a world-space spline for position and interpolate logarithmic magnification. Keep velocity continuous at boundaries. Easing every few seconds to a full stop makes the movie feel mechanical. Orbit only with a purpose. In a small drawing, keep two out of three depth planes quiet during a busy gesture.

Let the leaf depart before the camera catches it. A lightweight leaf folds about a midrib, twists, stalls, drops, presents its underside and catches air. Build two curved halves around a deforming vein, solve their projection, and draw fine side veins in the same coordinates. A tiny stem stays identifiable through the descent. Render a seed-sheet overview with the projected camera boxes to spot disconnected space.

Define arcs and timings in seconds evaluated at frame/24. A path-dependent simulation must be baked at a fixed step or recoverable from a known keyframe. Compare one frame rendered from cold against the same frame in a long run. Randomise by object ID, never traversal order.

Build the coin from a bevelled cylinder or an equivalent projected mesh with front, back and rim. Clip the engravings to the correct faces. Sample rotation at several subframes if motion judders. Use a real front/back visibility test. A pure cosine stretch of a flat disc disappears edge-on. Its rim must remain present. Shadow stays on the scroll plane, grows softer with height and does not orbit with the relief. Animate the centre vertically on a parabola approaching the apex at 2303/24 seconds. The spin may continue on the game side. Record its signed angular velocity, view scale and lens convention.


---

# A Tale of Two Miracles • cloud launch

Extract the whole folder. Open the directory containing CLAUDE.md in Claude Code. Paste the prompt below. The two artworks live in references/. No video, narration recording or character assets are needed as input.

> Read CLAUDE.md first, then every production document, both original reference boards and all three local skills. This is a cross-model benchmark and public showcase of Claude's best code-driven cinematic work. Create the complete 96-second silent opening for A Tale of Two Miracles from scratch. Use up to three concurrent subagents. Build and refine the original painted scroll, sleeping sisters and final coin toss entirely through code. The boards are visual guidance only. Finish at the apex before the player chooses. No sound, voice, text or selection. Work autonomously through production, rendering and visual QA. Deliver the verified full MP4, reproducible source, review evidence and coin handoff. Do not stop at a prototype.
