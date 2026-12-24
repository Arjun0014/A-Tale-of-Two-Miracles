#!/bin/bash
# tools/encode.sh <in width> <fps> <out width> <crf> <out.mp4>   RGB sections -> silent H.264, yuv420p, BT.709, faststart
set -eu; cd "$(dirname "$0")/.."; W=$1; FPS=$2; OW=$3; CRF=$4; O=$5; D=out/parts_${W}_${FPS}; ls "$D"/p?????.mkv | sort | sed "s#^out/#file '#; s#\$#'#" > out/list_${W}_${FPS}.txt
SC="zscale=w=${OW}:h=$((OW*9/16)):filter=spline36:matrixin=gbr:rangein=full:primariesin=709:transferin=709:matrix=709:range=limited:primaries=709:transfer=709:dither=ordered,format=yuv420p"
ffmpeg -v error -y -f concat -safe 0 -i out/list_${W}_${FPS}.txt -an -vf "$SC" -c:v libx264 -preset "${PRESET:-slow}" -crf "$CRF" -profile:v high -g $((FPS*2)) -x264-params "chroma-qp-offset=-3:deadzone-inter=10:deadzone-intra=6:aq-mode=3" -color_primaries bt709 -color_trc bt709 -colorspace bt709 -color_range tv -fps_mode cfr -r "$FPS" -movflags +faststart -metadata title="A Tale of Two Miracles - The Heron and the Crow" "$O.partial.mp4" && mv "$O.partial.mp4" "$O"
