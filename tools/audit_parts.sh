#!/usr/bin/env bash
# Motion audit of the finished lossless sections, up to 3 at once. Each section is read together with the last frame of the one before, so seams are tested too.
set -euo pipefail; cd "$(dirname "$0")/.."; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; export T
one() { a=$((10#$1)); f=$(printf 'out/parts/p%04d-%04d.mkv' "$a" $((a+96))); p=$(printf 'out/parts/p%04d-%04d.mkv' $((a-96)) "$a"); [ -f "$f" ] || exit 0
  if [ "$a" -gt 0 ] && [ -f "$p" ]; then ffmpeg -v error -i "$p" -i "$f" -filter_complex "[0]trim=start_frame=88,setpts=PTS-STARTPTS,scale=160:90:flags=area[x];[1]scale=160:90:flags=area[y];[x][y]concat=n=2" -c:v ffv1 "$T/$a.mkv"; b=$((a-8)); else ffmpeg -v error -i "$f" -vf scale=160:90:flags=area -c:v ffv1 "$T/$a.mkv"; b=$a; fi
  python3 tools/motion_audit.py "$T/$a.mkv" "$b" | grep -v 'mean diff' | sed "s/^/[$a] /"; }
export -f one; seq "${1:-0}" 96 "${2:-2303}" | xargs -P 3 -I{} bash -c 'one {}'
