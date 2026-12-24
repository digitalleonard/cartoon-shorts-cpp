"""Story study. study.py beats.tsv curves.tsv   Input: story, beat, tension 0-10, job of the beat (tabs, see examples/study.tsv). Then: bin/graph curves.tsv graph.ppm"""
import sys
D = {}
for l in open(sys.argv[1], encoding="utf8"):
    if l.strip() and l[0] != "#": n, x, t, k = l.rstrip("\n").split("\t"); D.setdefault(n, []).append((x, float(t), k))
open(sys.argv[2], "w", encoding="utf8").write("".join(f"{n}\t{i / max(1, len(b) - 1):.4f}\t{t}\t{k}\t{x}\n" for n, b in D.items() for i, (x, t, k) in enumerate(b)))
for n, b in D.items():
    v = [x[1] for x in b]; e = max(1, len(v) - 1); calm = max(len(r) for r in "".join("x" if q < 6 else " " for q in v).split(" ")); but = next((i / e for i, x in enumerate(b) if x[2] == "BUT"), None)
    print(f"{n:18s} opens at {v[0]:.0f}, average {sum(v) / len(v):.1f}, longest calm run {calm} beats, BUT at {'none!' if but is None else format(but, '.0%')}, peak at {v.index(max(v)) / e:.0%}, ends {v[-1]:.0f}")
