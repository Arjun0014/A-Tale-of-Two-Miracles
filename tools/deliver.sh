#!/usr/bin/env bash
# Review evidence and handoff extracts, all taken from the encoded master or rendered from source.
set -euo pipefail; cd "$(dirname "$0")/.."; F=out/miracles.mp4; R=out/review; mkdir -p $R; BIN=${BIN:-bin/miracles}
# exact YUV to RGB: ffmpeg's default conversion darkens by 1 to 1.5 levels with a pink cast, which would make last.png disagree with paper.png
Z="zscale=matrixin=709:rangein=limited:matrix=gbr:range=full:dither=none,format=gbrp"
ffmpeg -v error -y -i $F -vf "select=not(mod(n\,96)),scale=320:180,tile=4x6,$Z" -frames:v 1 out/contact.png &
ffmpeg -v error -y -i $F -vf "select=eq(n\,2303),$Z" -frames:v 1 out/last.png &
wait
i=1; for f in 182 434 632 994 1346 1580 1930 2264; do ffmpeg -v error -threads 2 -y -ss "$(python3 -c "print($f/24)")" -i $F -vf "$Z" -frames:v 1 "$R/movement-$i-f$f.png" & i=$((i+1)); [ $((i%4)) = 1 ] && wait; done; wait
sheet() { ffmpeg -v error -nostdin -threads 2 -y -ss "$(python3 -c "print($2/24)")" -i $F -vf "select=not(mod(n\,$4)),scale=384:216,tile=6x$5,$Z" -frames:v 1 "$R/$1-f$2-step$4.png"; }
n=0; while read -r a; do sheet $a & n=$((n+1)); [ $((n%4)) = 0 ] && wait; done <<LIST
ink-drop 56 0 2 4
seed-crack 140 0 2 4
leaf-release 738 0 2 4
leaf-breakdown 930 0 5 4
lantern-above 600 0 4 4
lantern-below 1100 0 3 4
gate 1284 0 5 4
ash-to-snow 1392 0 4 4
breathing 1896 0 5 4
coin-birth 2076 0 6 4
coin-toss 2208 0 4 4
coin-last24 2280 0 1 4
scroll-unrolls 340 0 5 4
bud-opens 1664 0 4 4
knot-wakes 1600 0 4 4
cross-section 1168 0 4 6
LIST
wait
SUMI_ONLY=air,world,scroll "$BIN" still 2303 out/paper.png --w 1920
"$BIN" coinjson out/coin.json
ls -l out/*.png out/coin.json $R | awk '{print $5,$9}'
