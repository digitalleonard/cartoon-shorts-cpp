"""Turn a sample video into numbers.  py measure.py sample.mp4 out_folder
Writes frames.jpg (one a second), closeup.jpg (nine full frames), numbers.json (cuts, shot lengths, motion, colours)."""
import json, subprocess, sys, pathlib, numpy as np
src, out = sys.argv[1], pathlib.Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True); ff = ['ffmpeg', '-v', 'error', '-y', '-i', src]
F = np.frombuffer(subprocess.run(ff + ['-vf', 'fps=30,scale=90:160', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], capture_output=True).stdout, np.uint8).reshape(-1, 160, 90, 3).astype(float); dur = len(F) / 30
subprocess.run(ff + ['-vf', f'fps=1,scale=180:-1,tile=15x{int(dur // 15) + 1}:padding=3', '-frames:v', '1', '-update', '1', str(out / 'frames.jpg')]); subprocess.run(ff + ['-vf', f'fps={9 / dur:.4f},scale=480:-1,tile=5x2:padding=4', '-frames:v', '1', '-update', '1', str(out / 'closeup.jpg')])
d = np.abs(np.diff(F, axis=0)).mean((1, 2, 3)); c = [0] + [k + 1 for k in range(1, len(d) - 1) if d[k] > 18 and d[k] > 2.6 * np.median(d[max(0, k - 8):k + 9])]; c = [x for i, x in enumerate(c) if not i or x - c[i - 1] > 6]; L = np.diff(c + [len(F)]) / 30
mx, mn = F.max(3), F.min(3); q, n = np.unique((F[::15].reshape(-1, 3) // 24 * 24 + 12).astype(int), axis=0, return_counts=True)
r = dict(seconds=round(dur, 2), hard_cuts=len(c) - 1, median_shot=round(float(np.median(L)), 2), shortest=round(float(L.min()), 2), longest=round(float(L.max()), 2), still_frames_pct=round(float(np.mean(d < .35) * 100), 1), median_motion=round(float(np.median(d)), 2), brightness=round(float(F.mean())), saturation=round(float(((mx - mn) / np.maximum(mx, 1)).mean()), 2), palette=['#%02x%02x%02x' % tuple(x) for x in q[np.argsort(-n)[:10]]], cuts=[round(x / 30, 2) for x in c])
(out / 'numbers.json').write_text(json.dumps(r, indent=1)); print({k: v for k, v in r.items() if k != 'cuts'})
