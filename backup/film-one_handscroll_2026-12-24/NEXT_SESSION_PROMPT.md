The film in /home/dev/projects/Two_Miracles_Studio is finished: the 96-second silent handscroll opening of A Tale of Two Miracles, painted entirely by the C++ engine in src/. `out/miracles.mp4` is the verified master.

There is no open production work. If changes are requested, read CLAUDE.md, RUN.md (status, rebuild commands, last entries), QA.md (what was checked, honest limitations) and PRODUCTION.md (engine and commands) first.

To change one passage: edit src/scenes/, `make -j4`, re-bake only the sheets that file paints, delete the affected `out/parts/pAAAA-BBBB.mkv`, then run the render, encode, deliver and manifest commands from RUN.md. Before trusting the other sections, compare a few of their frames byte for byte with the new build (`bin/miracles render N N+1`). Never put a `//` comment inside a one-line block of code.

Still pending: a person watching the film at normal speed.
