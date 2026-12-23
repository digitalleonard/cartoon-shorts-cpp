#!/bin/bash
# new_story.sh <name> [painted-town|thick-ink|dark-heist]   -> ~/cartoon-shorts-cpp/<name>/, engine included
set -e; S="$(cd "$(dirname "$0")" && pwd)"; [ -n "$1" ] || { echo "give the film a name"; exit 1; }
case "${2:-painted-town}" in painted-town) e=a;; thick-ink) e=b;; dark-heist) e=c;; *) echo "look: painted-town, thick-ink or dark-heist"; exit 1;; esac
D="${CARTOON_FILMS:-$HOME/cartoon-shorts-cpp}/$1"; [ -e "$D" ] && { echo "$D already exists"; exit 1; }; mkdir -p "$D/stories"
cp -R "$S/engine" "$S/tools" "$S/build.sh" "$S/make.sh" "$S/py" "$D/"; cp "$S/stories/$e.cpp" "$D/stories/example.cpp"; cp "$S/examples/$e/script.json" "$D/example_script.json"; cp "$S/examples/$e/words.tsv" "$D/example_words.tsv"; echo "$D"
