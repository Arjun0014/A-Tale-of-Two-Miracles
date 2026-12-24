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
