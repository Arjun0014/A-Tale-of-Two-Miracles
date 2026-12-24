#!/usr/bin/env bash
# One continuous H.264 encode from the lossless sections, then the technical check. The colour conversion is dithered and chroma is kept fine, so bare paper does not step between whole 8-bit chroma levels.
set -euo pipefail; cd "$(dirname "$0")/.."; CRF=${CRF:-15}
: > out/list.txt; for ((a=0; a<2304; a+=96)); do printf "file 'parts/p%04d-%04d.mkv'\n" "$a" "$((a+96))" >> out/list.txt; done
ffmpeg -hide_banner -loglevel error -y -f concat -safe 0 -i out/list.txt -map 0:v:0 -an -sn -dn -fps_mode cfr \
  -vf "setpts=N/24/TB,format=gbrp,zscale=matrixin=gbr:rangein=full:matrix=709:range=limited:primariesin=709:primaries=709:transferin=709:transfer=709:dither=ordered,format=yuv420p,setsar=1" -r 24 \
  -c:v libx264 -preset slow -crf "$CRF" -x264-params chroma-qp-offset=-4:no-dct-decimate=1:deadzone-inter=8:deadzone-intra=5 -profile:v high -level 5.1 -maxrate 90M -bufsize 120M -g 48 -bf 3 -color_range tv -color_primaries bt709 -color_trc bt709 -colorspace bt709 \
  -map_metadata -1 -metadata title="A Tale of Two Miracles" -movflags +faststart out/miracles.partial.mp4
mv out/miracles.partial.mp4 out/miracles.mp4; python3 tools/check.py out/miracles.mp4; ls -l out/miracles.mp4
