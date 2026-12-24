#!/bin/bash
# studies: night_zoom.sh in.png out.png x y w h scale
ffmpeg -v error -y -threads 1 -i "$1" -vf "crop=$5:$6:$3:$4,scale=iw*$7:ih*$7:flags=bicubic" -frames:v 1 "$2"
