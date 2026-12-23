"""Narration and word times.
  ./py tools/voice.py <film folder>                    script.json -> narration.wav + words.tsv, spoken by the free Kokoro voice
  ./py tools/voice.py <film folder> --audio mine.mp3   your own recording instead; it is never cut or changed
script.json: {"voice": "am_michael", "speed": 1.15, "gap": 0.12, "lines": [{"text": "One sentence per line."}]}
Good voices: am_michael, am_puck, am_fenrir, af_heart, af_bella, bm_george, bf_emma. Write numbers the way they are said.
"""
import argparse, difflib, json, os, re, subprocess, sys, wave
from pathlib import Path
import numpy as np
SR = 24000; HOME = Path(os.environ.get('CARTOON_HOME', Path.home() / '.cartoon-shorts-cpp'))

def speak(s):
    from kokoro_onnx import Kokoro
    k = Kokoro(str(HOME / 'voice/kokoro-v1.0.onnx'), str(HOME / 'voice/voices-v1.0.bin')); v = s.get('voice', 'am_michael'); lang = 'en-gb' if v[0] == 'b' else 'en-us'
    out = [np.zeros(int(.05 * SR), np.float32)]
    for l in s['lines']:
        x, sr = k.create(l['text'], voice=v, speed=l.get('speed', s.get('speed', 1.15)), lang=lang); assert sr == SR
        loud = np.flatnonzero(np.abs(x) > .01 * np.abs(x).max()); x = x[max(0, loud[0] - 240):loud[-1] + 720] # no dead air around a sentence
        out += [x.astype(np.float32), np.zeros(int(l.get('gap', s.get('gap', .12)) * SR), np.float32)]
    return np.concatenate(out + [np.zeros(int(s.get('outro', .8) * SR), np.float32)])

def bare(w): return re.sub(r"[^a-z0-9']", '', w.lower())

def times(wav, words):
    from faster_whisper import WhisperModel
    seg, _ = WhisperModel('small.en', device='cpu', compute_type='int8').transcribe(str(wav), word_timestamps=True, initial_prompt=' '.join(w for w, _ in words)[:600])
    heard = [(bare(w.word), w.start, w.end) for q in seg for w in q.words if bare(w.word)]; end = heard[-1][2] if heard else 1
    t = [None] * len(words); m = difflib.SequenceMatcher(None, [bare(w) for w, _ in words], [h[0] for h in heard], autojunk=False)
    for a, b, n in m.get_matching_blocks():
        for i in range(n): t[a + i] = heard[b + i][1:]
    i = 0
    while i < len(t): # words it heard differently share the gap between their neighbours, by length
        if t[i]: i += 1; continue
        j = i
        while j < len(t) and not t[j]: j += 1
        lo = t[i - 1][1] if i else 0; hi = t[j][0] if j < len(t) else end; hi = max(hi, lo + .06 * (j - i)); size = [len(words[k][0]) + 1 for k in range(i, j)]; p = lo
        for k in range(i, j): q = p + (hi - lo) * size[k - i] / sum(size); t[k] = (p, q); p = q
        i = j
    return t, sum(n for _, _, n in m.get_matching_blocks())

if __name__ == '__main__':
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); a.add_argument('film'); a.add_argument('--audio'); a = a.parse_args(); P = Path(a.film); s = json.loads((P / 'script.json').read_text(encoding='utf-8')); wav = P / 'narration.wav'
    if a.audio: # made next to the target first, so a recording already called narration.wav is safe
        tmp = P / 'narration.new.wav'; subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', a.audio, '-ac', '1', '-ar', str(SR), str(tmp)], check=True)
        if wav.exists() and wav.samefile(a.audio): wav.rename(P / 'narration.original.wav')
        tmp.replace(wav)
    else:
        x = speak(s)
        with wave.open(str(wav), 'wb') as f: f.setnchannels(1); f.setsampwidth(2); f.setframerate(SR); f.writeframes((np.clip(x, -1, 1) * 32767).astype('<i2').tobytes())
    words = [(w, n) for n, l in enumerate(s['lines']) for w in l['text'].split()]; t, ok = times(wav, words)
    (P / 'words.tsv').write_text(''.join(f'{w}\t{n}\t{b:.2f}\t{e:.2f}\n' for (w, n), (b, e) in zip(words, t)), encoding='utf-8')
    with wave.open(str(wav)) as f: d = f.getnframes() / f.getframerate()
    print(f'narration.wav {d:.1f} s, {len(words)} words ({len(words) / d * 60:.0f} a minute), {ok} matched by ear. Film length to use: {d:.2f}')
