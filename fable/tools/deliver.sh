#!/bin/bash
# tools/deliver.sh : review images decoded from the 4K master, coin handoff, clean plate, checksums
set -eu; cd "$(dirname "$0")/.."; M=out/heron_and_crow_4k60.mp4; B=${BIN:-bin/final}; mkdir -p out/review
Z="zscale=matrixin=709:rangein=limited:transferin=709:primariesin=709:matrix=gbr:range=full:primaries=709:transfer=709,format=gbrp,format=rgb24"
grab() { ffmpeg -v error -y -ss "$(python3 -c "print(max(0,$1/60-0.004))")" -i $M -vf "$Z" -frames:v 1 "$2"; }
i=0; for f in 240 384 570 810 1172 1452 1620 1788 2080 2316 2856 3180 3540 3860 4236 4680 4800 4980 5370 5490 5820 5980 6240 6594 6930 7104; do grab $f out/review/frame-$(printf %04d $f).png & i=$((i+1)); [ $((i%4)) = 0 ] && wait; done; wait
grab 7199 out/last.png
ffmpeg -v error -y -i out/heron_and_crow_1080p60.mp4 -vf "select='not(mod(n\,180))',scale=640:-1:flags=area,$Z,tile=5x8" -frames:v 1 out/contact.png
$B coin out/coin.json --fps 60; $B plate out/paper.png --w 3840
(cd out && sha256sum heron_and_crow_*.mp4 last.png paper.png coin.json contact.png > SHA256SUMS); (cat src/*.cpp src/*.h Makefile tools/* | sha256sum | cut -c1-16) > out/source-revision.txt; ls -la out
