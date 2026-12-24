"""hear.py film.mp4 script.json   Listens to the finished film and says how much of the script is really audible, and where the last word is."""
import sys, json, re, difflib
from faster_whisper import WhisperModel
b = lambda w: re.sub(r"[^a-z0-9']", "", w.lower()); f, x = sys.argv[1:3]
W = [b(w) for l in json.load(open(x, encoding="utf8"))["lines"] for w in (l["text"] if isinstance(l, dict) else l).split() if b(w)]
H = [(b(w.word), w.start) for s in WhisperModel("small.en", device="cpu", compute_type="int8").transcribe(f, word_timestamps=True)[0] for w in s.words if b(w.word)]
n = sum(k.size for k in difflib.SequenceMatcher(None, W, [h[0] for h in H], autojunk=False).get_matching_blocks())
print(f"{n} of {len(W)} script words heard, the last at {H[-1][1]:.1f} s: ...{' '.join(h[0] for h in H[-8:])}"); sys.exit(n < .85 * len(W))
