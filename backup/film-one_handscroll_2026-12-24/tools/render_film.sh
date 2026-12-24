#!/usr/bin/env bash
# Resumable master render. Usage: tools/render_film.sh [start end]   (frames, end exclusive; default 0 2304)
# Each 96-frame section is stored losslessly in out/parts/. Finished sections are skipped, so rerun to resume.
# JOBS parallel sections, THREADS per section.
set -euo pipefail; cd "$(dirname "$0")/.."
S=${1:-0}; E=${2:-2304}; STEP=96; JOBS=${JOBS:-2}; THREADS=${THREADS:-3}; BIN=${BIN:-bin/miracles}; mkdir -p out/parts
one() { a=$1; b=$2; f=$(printf 'out/parts/p%04d-%04d.mkv' "$a" "$b"); [ -f "$f" ] && { echo "keep $f"; return; }
  "$BIN" render "$a" "$b" --threads "$THREADS" 2>"out/parts/log-$a.txt" | ffmpeg -hide_banner -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1920x1080 -framerate 24 -i - -an -c:v libx264rgb -preset ultrafast -crf 0 -f matroska "$f.partial"
  n=$(ffprobe -v error -count_packets -select_streams v -show_entries stream=nb_read_packets -of csv=p=0 "$f.partial"); [ "$n" = "$((b-a))" ] || { echo "section $a-$b has $n frames"; exit 1; }; mv "$f.partial" "$f"; echo "done $f"; }
export -f one; export BIN THREADS
for ((a=S; a<E; a+=STEP)); do b=$((a+STEP)); ((b>E)) && b=$E; echo "$a $b"; done | xargs -P "$JOBS" -L 1 bash -c 'one $0 $1'
