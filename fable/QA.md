# QA - The Heron and the Crow

## Checked on the finished files
| check | result |
|---|---|
| `tools/check.py` on all three files | PASSED: one video stream, no audio, H.264 High, yuv420p, BT.709, constant frame rate, exact frame count (7,200 / 7,200 / 2,880), 120.000 s, fast start, decodes without errors |
| `tools/audit.py` on the 4K master | no single-frame jumps, no sudden starts or stops; the only still passage is the deliberate blank sheet (about 72.2-74.1 s) |
| last decoded frame | coin edge-on; box 722-1199 x 456-516 in 1920x1080 px, centre (960.5, 486), 477 px wide including the ink contour (geometry 475) |
| reproducibility | frames 1200, 3480, 5060, 5820 are byte-identical with 1, 3 and 8 threads; a clean rebuild gives an identical binary |
| no image inputs | the only file the program reads is the paper texture it generated itself |
| film one backup | all SHA-256 sums match |

## Looked at
By the lead: contact sheets of the whole film, a few dozen stills at 1920 px, over a dozen 1:1 crops from 4K frames, motion strips of the main transitions, and the contact sheet and last frame decoded from the final files. Each painter also reviewed their own passage in stills, 4K crops, strips and 60 fps drafts.

## Critique round
A fourth agent, shown only the draft and not told the story, retold it correctly except for one beat and listed 21 flaws. Main changes that followed: the banishment was restaged (brooms, clappers, the crow flinching; it had read as a second celebration); the crow now visibly loosens the petal; the marbling was rebuilt with a third of the lines (it shimmered); the moon is born from the innermost ring; the twins meet bill to bill instead of flapping on blank paper; the ridges, the sun and the heron's crest were redrawn; the catch is seen in profile; the coin's birth no longer pops; the drop shadow became brushed ink; the petal's fall was slowed.

## Honest limits
- The 1080p 24 fps version was checked technically (`check.py`) but not looked at or audited frame by frame.
- Nobody has watched the film at normal speed. Motion was judged from strips, drafts' frame differences and speed curves.
- The critic's list was answered, but no second outside critique was made of the final version.
- The critic had seen a mention of the coin toss in the project notes, so their reading of the ending was not fully naive.
- Fastest moments: about 35 s (bamboo) and 50.8 s (the petal leaves the bough). They are smooth at 60 fps; the 24 fps version shows them with visible steps, because no motion blur was used.
- Small weaknesses left in: the villagers' front hats overlap at some beats; the child's hair is a little lumpy in pure back view; dry hairs at the moon's edge look dotted on very small screens; growing bamboo looks blunt for a few frames.
- `coin.json` was not tested in a game engine.
