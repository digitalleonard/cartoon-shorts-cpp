# How to make a film

Flat cartoon people inside a real 3D world, drawn by our own C++ renderer. No GPU, browser, game engine or credits. On a 10-core Mac a 70-second Short takes about 15 seconds as a draft and 7-8 minutes at full quality.

| style | looks like | best for | caption |
|---|---|---|---|
| **painted-town** (0) | bright painted streets and roads, soft ink, purple shadows | races, jobs, small-town true stories | one word, Title Case |
| **thick-ink** (1) | heavy black outlines, hard shadows, comic bursts | inventions, engineering, "on purpose" stories | two words, lower case |
| **dark-heist** (2) | night museum, warm lamps, wet reflecting floor, a cut every 1.5 s | thefts, cons, mysteries | up to three words, key words yellow |

Working examples: `stories/a.cpp` (Cliff Young), `b.cpp` (Elisha Otis), `c.cpp` (the Mona Lisa theft), scripts in `examples/`.

## The steps, in order
Run them all without stopping when the user says so. Otherwise show the script and shot list once and wait for a yes.

1. **Set up.** `bash setup.sh` says what is missing. Ask before installing anything.
2. **Turn the samples into numbers.** For each sample: `./py tools/measure.py sample.mp4 out/ref1`. Look at `frames.jpg` and `closeup.jpg`, read `numbers.json`, transcribe with word times. Write down: words per minute, shot length, how the camera gets from place to place, line widths outside and inside, shadow colour, light side, eight main colours, caption style. "Slow camera" means nothing to a renderer; "2.1 m to 1.6 m in 1.8 s" does.
   Copy the style, pacing and camera. Never copy the characters, logos, script or story.
3. **One picture first.** Put one new character in one new set and compare it side by side with a sample frame. Check four things: outer line thicker than inner, a closed palette of about eight colours, light always from one side in two or three tones, a shadow on the ground.
4. **Characters.** Draw every mood in a sheet before animating. Brows, eyes and mouth are separate numbers in `Face`, so any brow goes with any mouth. Built in: a blink every 3-4 s, `lookAt` (eyes first, head 0.12 s later), and `faceAt` (moods change with a bounce).
5. **Story.** True and absurd. Shape: absurd fact in the first sentence, place and year, a problem that grows, "but", a surprise at the end. Read the sources before writing, list them in `script.json`. Every number or claim on screen needs a source too, not only the ones in the voice.
6. **Voice.** `./py tools/voice.py <project>` writes the narration and `words.tsv`, the second every word is spoken. Aim for 195-215 words a minute with almost no pauses. For the user's own recording add `--audio their.mp3`; it is never cut or changed.
7. **Shot list.** One picture per clause, 0.8-3 s each, every shot placed on a spoken word with `w("word", after)`. Write what we see, the mood and the camera move before any code.
8. **Animate.** `bash new_story.sh <name> <style>`, write `stories/<name>.cpp`, `./build.sh <name>`. Preview: `bin/<name> look out/x.jpg "s0@.5,s1@.5" --words words.tsv --w 270 --cols 12`. Draft: `./make.sh <name> <style number> words.tsv narration.wav draft`.
9. **Two review rounds, no more.** Look at a frame every 0.5 s. Then have a second agent criticise it as a fussy animation director (only if the user is fine with agents). Fix, redo, stop.
10. **Final.** The same `make.sh` command with `final`: 1080x1920, 30 fps, one file per shot. To redo only shot 4, add `4 4`.
11. **Measure yourself.** `./py tools/motion.py sample.mp4 yours.mp4`. Frozen frames should be under 1%.

## Writing a shot
```cpp
F.shot(w("chop", 43) - .3f, CUT, {{.2f,9.3f,7.4f},{.4f,9.3f,.5f},46}, {{.3f,9.3f,6.8f},{.4f,9.3f,.5f},46}, look, G{&HALL},
  [=](Stage& s, float t, float lt, float d) { s.dude(OTIS, idle(OTIS, t, SMUG), {0, 0, 0}); s.over.push_back([=](Canvas& c) { burst(c, "CHOP!", 300, 330, 125, lt); }); });
```
Camera from, camera to (position, target, angle), look number, sets, then what moves. `CUT`, `FLY` (0.46 s camera flight), `WHIP` (sideways smear), `DIS` (dissolve). The camera never stops between the two positions.
- Width of the picture = distance x 0.48 at angle 46. Two people side by side need about 4 m.
- Sets are `Group`s built once. Ready-made pieces are in `props.h`: tree, house, fence, vehicle, sheep, sign, arch, bunting, lampPost, hills, crowd people (`someone`), `runAct`, `cheer`.
- Overlays: `pop`, `tagBox`, `burst`, `bubble`, `arrow`, `cross`, `card`. Sounds: `cue("name", second, loudness)`, names in `audio.cpp`. `F.kick(second, strength)` shakes the camera on a hit.

## Lessons (from the first three films)
- A flight must start before the cut and end after it, with both casts blended at top speed. Otherwise people blink out in one frame.
- An effect lands on its own word. A "CLACK" on "drops" instead of "stops" tells the story backwards.
- Never hide the key action behind its own sound word. Show the swing, the contact, then a small burst in a corner.
- Stretch the important second. A fall that takes 1.3 s in slow motion reads; 0.2 s doesn't.
- Keep eyes and mouths out of the caption band (y 0.68 to 0.80), and signs, cheques and hats off faces.
- Both hands of every action need an owner. A pane, wrench or door moving by itself looks broken.
- Big ground shapes flicker unless flat layers have a small depth lift (`bias`) and the scan uses double precision.
- Cap lamp light on people, or white faces burn out.
- Check at full size at least once: small pictures inside pictures can look pixelated.
- Put a set's banner or arch in its own Group, so it can be switched off where it covers a sign.
- Give a repeated action a new job each time (new angle, sweat, lean, weather).
- Check the sound of the finished file second by second, not just its average loudness. One broken sample in a sound effect once muted the second half of two films. `make.sh` now runs `bin/audio --check` and stops if any spoken second is silent.
- Speed: draw the moment once and reuse it for every blur step, and let all shots share one queue of frames. That made the first three films about four times faster to render.
- Invented figures creep in as on-screen labels. Read every label against the sources.

## Limits
Tested on an Apple Silicon Mac. Linux is built and test-rendered automatically on GitHub. Windows should work through WSL but nobody has tried it yet. Letters: English plus é and °. Very realistic looks are a poor fit. Nobody can hear the mix here, so ask the user to listen once.
