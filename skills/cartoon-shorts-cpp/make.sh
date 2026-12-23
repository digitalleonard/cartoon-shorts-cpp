#!/bin/bash
# make.sh <story> <style 0|1|2> <words.tsv> <narration.wav> draft|final [first shot] [last shot]
# Each shot is its own file, so fixing shot 4 means: make.sh ... final 4 4
set -e; cd "$(dirname "$0")"; s=$1; st=$2; W=$3; V=$4; m=${5:-draft}; o=out/$s/$m; mkdir -p "$o"; if [ $m = draft ]; then Q="--w 540 --ss 1 --crf 23 --preset veryfast"; else Q="--w 1080 --ss 2 --crf 16 --preset medium"; fi
bin/$s render "$o" ${6:-0} ${7:-999} --words "$W" $Q > "$o/log.txt" 2>&1; N=$(bin/$s list --words "$W" | wc -l); : > "$o/list.txt"; for ((i=0;i<N;i++)); do printf "file 's%02d.mp4'\n" $i >> "$o/list.txt"; done
for ((i=0;i<N;i++)); do [ -f "$(printf "$o/s%02d.mp4" $i)" ] || { echo "Shots rendered. Run the whole film once ($0 $s $st $W $V $m) before joining."; exit 0; }; done
bin/$s cues "$o/cues.tsv" --words "$W"; bin/audio "$V" "$o/cues.tsv" $st "$o/mix.wav"; ffmpeg -v error -y -f concat -safe 0 -i "$o/list.txt" -i "$o/mix.wav" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 224k -movflags +faststart -shortest "out/${s}_$m.mp4"; bin/audio --check "out/${s}_$m.mp4" "$V"; grep -h "word\|late" "$o/log.txt" | sort -u || true; echo "out/${s}_$m.mp4"
