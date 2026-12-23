#!/bin/bash
# build.sh <story> [...]   stories/<story>.cpp -> bin/<story>, optimised and using every core
set -e; cd "$(dirname "$0")"; mkdir -p bin; if [ "$(uname)" = Darwin ]; then O="$(brew --prefix libomp)"; CXX="clang++ -Xpreprocessor -fopenmp -I$O/include"; LD="-L$O/lib -lomp"; else CXX="g++ -fopenmp"; LD=""; fi
[ bin/fonts.o -nt engine/fonts.cpp ] || $CXX -std=c++20 -O2 -c engine/fonts.cpp -o bin/fonts.o; [ bin/audio -nt engine/audio.cpp ] || $CXX -std=c++20 -O3 -ffast-math engine/audio.cpp bin/fonts.o $LD -o bin/audio
P=(); for s in "$@"; do $CXX -std=c++20 -O3 -ffast-math -march=native "stories/$s.cpp" bin/fonts.o $LD -o "bin/$s" & P+=($!); done; for p in "${P[@]}"; do wait $p; done; echo built "$@"
