#!/bin/bash
# tools/render.sh [width 3840] [fps 60] [jobs 4]   every frame of the film into visually lossless (RGB, crf 4) 2 s sections, resumable.
# Frame n is drawn at n / fps seconds. Sections already finished are kept: delete out/parts_* to start again.
set -u; cd "$(dirname "$0")/.."; W=${1:-3840}; FPS=${2:-60}; J=${3:-4}; H=$((W*9/16)); N=$((120*FPS)); SEC=$((2*FPS)); D=out/parts_${W}_${FPS}; mkdir -p "$D"; BIN=${BIN:-bin/final}
export W FPS H D BIN; export OMP_NUM_THREADS=2
one() { a=$1; b=$2; f=$(printf "%s/p%05d.mkv" "$D" "$a"); [ -s "$f" ] && exit 0; $BIN raw "$a" "$b" --w "$W" --fps "$FPS" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s "${W}x${H}" -r "$FPS" -i - -an -c:v libx264rgb -crf 4 -preset veryfast -threads 2 "$f.partial.mkv" && [ "${PIPESTATUS[0]}" = 0 ] && mv "$f.partial.mkv" "$f" && echo "$(date +%T) $f"; }
export -f one; for a in $(seq 0 $SEC $((N-1))); do echo "$a $((a+SEC))"; done | xargs -P "$J" -L 1 bash -c 'one $0 $1'
n=$(ls "$D"/p?????.mkv | wc -l); echo "sections: $n of $((N/SEC))"; [ "$n" = $((N/SEC)) ]
