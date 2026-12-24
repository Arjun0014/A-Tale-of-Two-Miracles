#!/usr/bin/env bash
# Encoded master against the lossless sections: frame count, lowest and mean PSNR (RGB) per section. Proves frame alignment and shows the cost of the encode.
# usage: tools/psnr_parts.sh [section starts...]   default: every section, 4 at once
set -euo pipefail; cd "$(dirname "$0")/.."; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; export T
one() { a=$1; f=$(printf 'out/parts/p%04d-%04d.mkv' "$a" $((a+96))); s=$(python3 -c "print(max(0,$a/24-.001))")
  ffmpeg -v error -threads 2 -ss "$s" -i out/miracles.mp4 -i "$f" -filter_complex "[0]trim=end_frame=96,setpts=N/24/TB,scale=in_color_matrix=bt709:flags=accurate_rnd+full_chroma_int,format=gbrp[x];[1]setpts=N/24/TB,format=gbrp[y];[x][y]psnr=stats_file=$T/$a.txt" -f null -
  awk -v a="$a" '{for(i=1;i<=NF;i++) if($i~/^psnr_avg:/){v=substr($i,10); if(v=="inf")v=99; s+=v; if(n==0||v<m)m=v; n++}} END {if(!n){print a, "no frames"; exit 1} printf "%4d  frames %d  min %.1f dB  mean %.1f dB\n",a,n,m,s/n}' "$T/$a.txt"; }
export -f one; if [ $# -gt 0 ]; then printf '%s\n' "$@"; else seq 0 96 2208; fi | xargs -P 4 -I{} bash -c 'one {}' | sort -n
