# QA record

Status words: PASS = checked on rendered or decoded frames; PENDING = not done yet.

## Hard requirements
| Requirement | How it was checked | Status |
|---|---|---|
| 1920x1080, 24 fps constant, 2304 frames, 96.000 s, yuv420p, BT.709, square pixels, one video stream, no audio, faststart | `tools/check.py out/miracles.mp4` (decodes every frame), ffprobe | PASS |
| No text, logos, numerals, pseudo-letters | by eye: 27 frames at full 1920x1080, 57 more at half size, half-second contact sheets of the whole film (animatic), 16 strips from the encoded film. Two letter-like marks were found and repainted | PASS |
| No external art; references never loaded | the source opens only its own baked `cache/*.sheet` files; all 80 sheets were baked and frames rendered in a separate folder without `references/` | PASS |
| One continuous move, no cuts or fades | camera is one spline (`film.cpp`); `tools/motion_audit.py` on the master: 0 spikes, 0 frozen frames, 73 entries that are smooth brightness ramps (ink dive, entering the soil, leaving the gate, entering the bud) | PASS |
| Frame 2303 coin: centre (960,486), 475 px, edge-on | decoded `out/last.png`: centre 960.0 x 485.0, silhouette 482 px. The geometry is 475 px at (960,486); perspective and the drawn ink contour add about 3 px a side. Edge-on, neither face visible, rim tilted 1.6 degrees, vertical speed 0 | PASS, with that note |
| Clean plate matches the last frame | background of `last.png` against `paper.png`: within 0.04 of one 8-bit level | PASS |
| Deterministic random access, reproducible | frames 30, 1000, 1670 and 2250 rendered cold in the clean folder are byte-identical to the film's lossless frames; same binary hash; baking does not depend on the thread count | PASS |
| Encode faithful to the render | 10 of 24 sections compared: 38.9 dB lowest frame, section means 39.9-47.6 dB; frames aligned | PASS |
| Human review at normal speed | nobody has watched the film play in real time yet; all looking was done on stills and strips by the model | PENDING |

## Defects found and fixed during production
- Ink bloom read as an eye with a black pupil: rebuilt as wet-in-wet lobes with an irregular resist around the seed.
- Round caps on dry strokes: engine now ends them with a ragged brush footprint.
- Paper fibres scratched through opaque mist: tooth now affects stains only.
- Ground under the leaf was a cartoon cutaway slab: repainted as a rising mound of broken dry brush.
- Leaf floated in front of a house before falling: added a sprung foreground twig with sister leaves.
- Four motion-blur samples combed in fast moves: sample count now follows camera speed (4 to 14).
- Coarse sheets showed texels behind the leaf close-up: automatic fade when magnified past their resolution.
- Gate: hollow was a dark bubble, glow clipped, dusk tint survived the scene as a rectangle: restaged, reframed with living roots, tint tied to the dusk.
- Star was lost on dark bark: moved over the peak in an evening sky.
- Growth: hard circle around the seed, white cracks where gold arrived late, fragments ahead of the stroke, a cross-shaped fork silhouette at 12.9 s: all repainted.
- Knot read as an eyeball: repainted as a gnarled burl with an upright hollow.
- Twins were visible inside the knot from outside (yin-yang iris): now hidden behind a closed golden bud until the camera enters (70.4 s).
- Heartbeat of light stepped 4 luma levels in one frame (1987): eased to a 14-frame rise, 36-frame fall.
- Two zooms at 48-53 s were too violent: retimed.
- Ink lines doubled in slow pans: shorter shutter and more samples.
- Coin motion blur inferred its subframe from the jitter table: replaced by an explicit index.

## Self-reported weaknesses (painters)
- Faces are softer and more modelled than the drier brushwork elsewhere.
- The bird is a compact dark shape on some downstrokes.
- Golden petals can read slightly woody in the wide shot.
- Motion was reviewed through strips, locked-camera measurements and a pop/freeze audit, not by a human watching playback. Human review: pending.

## Independent critique (separate agent, saw the film cold, build of 23:40)
Its cold reading named the common origin, the leaf feeding new life, the lever that breaks the flow, two loved children and an undecided toss. Provisional score 68/100 with 12 must-fix defects. This is one model reviewing another's work inside the same session, not a comparison with other entries.

| # | Defect | Action |
|---|---|---|
| 1 | Soil sheet edge and standing "log", 43.3-43.7 s | fixed: strata fill the frame, soil sheet edge torn; frame 1040 checked |
| 2 | Meadow ended in a ruled line, 53-54 s | sheet extended, meadow now ends on the root crest |
| 3 | Vertical slices in the landscape reveal, 15.3-17 s | fixed: torn wet front, whole objects; 15.8 s checked |
| 16, 17, 19 | Knots like eyes, floating debris, flat gold ends | repainted; 63.5 s checked, 69.5-71 s checked at full size in session 2 |
| 4 | Fast moves strobed into rungs | up to 30 samples, 0.42 shutter, speed also measured on raised planes (49.0, 49.3, 52.5-53.2 and 59 s checked) |
| 5 | Rootlets and wall grain read as brush characters | redrawn as single tapering rootlets and long soft grain |
| 6 | Flame-sheltering unreadable | lamp lowered, figure on one knee, a palm each side of the flame, face visible, about 1 s hold |
| 7 | Golden trough had no source | notch in the living root where the tree's gold wells up |
| 8 | Sisters unequal in time and closing shutters | fixed: mirrored close-ups of equal length; one warm shadow falls on both faces together before any gold touches either child |
| 9 | Coin favoured the leaf before the toss | fixed: paired emblem until edge-on, single faces only through rotation, 24 readable frames each |
| 10 | Hexagonal grey blobs in the ash | size cap, smoothed irregular flakes |
| 11 | Petals weak | repainted as thin veined membrane, exposure step removed; 70, 71 and 72 s checked at full size in the combined film |
| 12 | Porter's arms | fixed: two separate palms on the bale, face clear, weight in the lean (22-29.5 s) |
| 14, 15, 23 | See-through house, unsupported village structures, repeated windows and huts | fixed by the village artist; 22, 25, 27, 28.9, 31.8 and 47 s checked in the combined build |
| 13 | Thesis frame too short and tight | camera arrives earlier, wider (zoom .745) and rests longer; Hollybank's roofs restored there |
| 18 | Followed flake looked like an asterisk | repainted as seven unequal brush touches; enlarged; landing at 63.5 s checked |
| 20 | Leaf stood rigid; red without gold | leaf settles and sags; grains of gold travel down the threads |
| 21 | Slow patch 9.5-12.5 s | large brush clouds pass at three depths |
| 24 | First splat looked like a cat's head; woven flowers looked like numerals | repainted |

## Second review (session 2, lead, on a fresh full-length animatic of the combined film)
Method: pop and freeze audit of all 2,304 frames, contact sheets at half-second steps, 18 stills viewed at 1920x1080 and 24 at half size, strips across suspect transitions.

| Time | Defect | Fix |
|---|---|---|
| 47.0 s | Audit flagged a luma jump at frame 1128: coarse world sheets, faded out for close work, returned at full strength and drew a jagged root across Underbell | fade rule now lasts until 53 s |
| 52.4 s | The glowing root city vanished to bare paper while still in frame | layers stay until 53.2 s, when it has left the picture |
| 42.5-43.6 s | Deep soil turned pale and a grey dome ghosted above the crest | strata darken earlier and are held under the miniature ground |
| 61-68 s | Amber disc under a snow brow read as an eye | hollow stays dark; the bud wakes when the thread of the star touches it |
| 61-67 s | Overlapping bark plates on the trunk's edge looked like letters | plates thinned, outlines opened, never two together |
| 68-69 s | Zigzag scribble in the shadow of the knot | grain strokes stop where their flow would turn back |
| 84.6-88 s | Shadow over the sleeping faces was too dark | shallower and warmer, the same function over both faces |

## Flaws found in the first full encode and fixed
| Time | Defect | Fix |
|---|---|---|
| 69-70 s | near folds of the bud stuck out past its shaded rim as an orange crescent | every fold clipped to the bud's one outline; section 1632-1728 rendered again |
| bare paper, clearest at 88-96 s | 8-bit chroma rounded to whole levels: a faint pink and green contour | dithered colour conversion and finer chroma; mean chroma error on the last frame 0.223 -> 0.015 levels |
| `last.png` and review images | ffmpeg's default RGB conversion darkened them by 1 to 1.5 levels with a pink cast (the film was not affected) | exact conversion in `tools/deliver.sh` |

## Honest limitations
- Reviewed by the model that made it, plus one separate critic agent on an earlier build. That critic's 68/100 belongs to the 23:40 build; the finished film was not scored again.
- The camera moves fast at 48.5-50 s, 52.5-53.5 s and 59-60 s; pacing there was judged from strips and speed curves, not from playback.
- Single leaf veins and petal edges show slight stepping if a fast frame is frozen and magnified.
- Faces are softer and more modelled than the drier brushwork around them.
- The game handoff is a proposed matching pose with exported motion data; it was not tested in an engine.
