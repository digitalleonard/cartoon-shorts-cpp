#!/bin/bash
# setup.sh          lists what is missing, installs nothing
# setup.sh --voice  makes a private Python folder and downloads the free voice (about 1 GB in all)
H="${CARTOON_HOME:-$HOME/.cartoon-shorts-cpp}"; ok=1; miss() { echo "MISSING  $1"; ok=0; }
command -v ffmpeg >/dev/null || miss "ffmpeg, joins pictures and sound   Mac: brew install ffmpeg   Ubuntu/WSL: sudo apt install ffmpeg"
if [ "$(uname)" = Darwin ]; then command -v clang++ >/dev/null || miss "C++ compiler   xcode-select --install"; [ -f "$(brew --prefix libomp 2>/dev/null)/include/omp.h" ] || miss "libomp, lets every core work   brew install libomp"
else command -v g++ >/dev/null || miss "C++ compiler   sudo apt install g++"; fi
if [ "$1" = --voice ]; then set -e; mkdir -p "$H/voice"
  if command -v uv >/dev/null; then [ -d "$H/venv" ] || uv venv -q --python 3.11 "$H/venv"; uv pip install -q --python "$H/venv/bin/python" numpy==2.4.6 kokoro-onnx==0.6.1 faster-whisper==1.2.1
  else P=""; for v in python3.12 python3.11 python3.13 python3.10 python3; do command -v $v >/dev/null && $v -c 'import sys;sys.exit(not (3,10)<=sys.version_info[:2]<=(3,13))' && { P=$v; break; }; done; [ -n "$P" ] || { echo "MISSING  Python 3.10 to 3.13"; exit 1; }; [ -d "$H/venv" ] || $P -m venv "$H/venv"; "$H/venv/bin/pip" install -q numpy kokoro-onnx==0.6.1 faster-whisper==1.2.1; fi
  B=https://github.com/thewh1teagle/kokoro-onnx/releases/download/model-files-v1.0
  for f in kokoro-v1.0.onnx voices-v1.0.bin; do [ -s "$H/voice/$f" ] || { echo "downloading $f"; curl -fL --progress-bar "$B/$f" -o "$H/voice/$f.part"; mv "$H/voice/$f.part" "$H/voice/$f"; }; done; fi
[ -x "$H/venv/bin/python" ] && [ -s "$H/voice/kokoro-v1.0.onnx" ] || echo "NOT YET  free voice   bash setup.sh --voice"
[ $ok = 1 ] && echo "ENGINE READY"
