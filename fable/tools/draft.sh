#!/bin/bash
# tools/draft.sh <bin> <f0> <f1> out.mp4 [width] [jobs]   quick silent draft of a frame range
set -e; B=$1; A=$2; Z=$3; O=$4; W=${5:-960}; J=${6:-4}; H=$((W*9/16)); T=$(mktemp -d -p "${FUDE_TMP:-/tmp}"); N=$(( (Z-A+J-1)/J )); L=""
for i in $(seq 0 $((J-1))); do a=$((A+i*N)); b=$((a+N)); [ $b -gt $Z ] && b=$Z; [ $a -ge $b ] && continue; ( OMP_NUM_THREADS=2 $B raw $a $b --w $W --fps ${FPS:-24} | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s ${W}x${H} -r ${FPS:-24} -i - -an -c:v libx264 -crf 16 -preset veryfast -pix_fmt yuv420p "$T/p$i.mp4" ) & done; wait
for i in $(seq 0 $((J-1))); do [ -f "$T/p$i.mp4" ] && echo "file '$T/p$i.mp4'" >> "$T/l.txt"; done
ffmpeg -v error -y -f concat -safe 0 -i "$T/l.txt" -c copy -an -movflags +faststart "$O"; rm -r "${T:?}"
