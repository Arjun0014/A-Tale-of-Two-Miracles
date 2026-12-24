#!/usr/bin/env bash
# fast half-rate-quality preview of a range: animatic.sh start end out.mp4 [width]
set -euo pipefail; cd "$(dirname "$0")/.."; W=${4:-640}; H=$((W*9/16)); BIN=${BIN:-bin/miracles}
"$BIN" render "$1" "$2" --w "$W" --sub 2 --threads "${THREADS:-2}" 2>/dev/null | ffmpeg -hide_banner -loglevel error -y -f rawvideo -pix_fmt rgb24 -s ${W}x${H} -framerate 24 -i - -an -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p "$3"
