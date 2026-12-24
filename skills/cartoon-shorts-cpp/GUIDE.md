# How to make a film

Flat cartoon people inside a real 3D world, drawn by a small C++ renderer. No graphics card, browser, game engine or credits.

| look | what it is | best for | caption |
|---|---|---|---|
| **painted-town** (0) | bright painted streets and roads, soft ink, purple shadows | races, jobs, small-town true stories | one word, Title Case |
| **thick-ink** (1) | heavy black outlines, hard shadows | inventions, engineering, "on purpose" stories | two words, lower case |
| **dark-heist** (2) | night museum, warm lamps, wet reflecting floor, a cut every 1.4 s | thefts, cons, mysteries | up to three words, key words yellow |

Working films: `stories/a.cpp` (the farmer Cliff Young), `b.cpp` (the Chicago hotel lifted with its guests inside), `c.cpp` (the Mona Lisa theft). Their scripts, word times and scene lists are in `examples/`.

## The steps, in order
Each step has something to show at the end. Don't start the next one without it: skipping ahead is what made our first versions weaker, and a wrong line width costs one minute in step 4 and a full render in step 11. Run them without stopping when the user says so; otherwise show the script and scene list once and wait for a yes.

**1. Set up.** `bash setup.sh` lists what is missing. Ask before installing.

**2. Turn the samples into numbers.** `./py tools/measure.py sample.mp4 out/ref1`, look at `frames.jpg` and `closeup.jpg`, transcribe with word times. Write down: words per minute, shot length, how the camera gets from place to place, the eight main colours, caption style. "Slow camera" means nothing to a renderer; "2.1 m to 1.6 m in 1.8 s" does. Then measure the lines: `echo "frame.jpg .5 .6 .14 hero" | ./py tools/lines.py` gives outline thickness as a share of head width, and the side the light comes from. The defaults are 3.3 % (0), 5.2 % (1), 2.8 % (2).
Copy style, pacing and camera. Never copy characters, logos, scripts or stories.

**3. Study the stories.** Break each sample script into beats, and give each a tension from 0 to 10 and a job (absurd, problem, BUT, payoff). `./py tools/study.py beats.tsv curves.tsv && ./build.sh graph && bin/graph curves.tsv graph.ppm`. Do the same for your own script before recording it. Aim for: opens at 8 or 9, never more than two calm beats in a row, a "but" before the half-way mark or a second turn after it, the peak late, and an ending that still scores 6 or more.

**4. One picture first.** One character in one set, next to a sample frame. Check four things: outer line thicker than inner, a closed palette of about eight colours, light always from one side, a shadow on the ground. Fix it here, not in the film.

**5. Library and character sheet.** Every character and object gets its own file in `engine/library/`, so a fix reaches every shot. Then draw every mood from the front and at three-quarter: edit the lists in `stories/sheet.cpp`, `./build.sh sheet && bin/sheet sheet.ppm`. Turned heads break first, so look there. Brows, eyes and mouth are separate numbers in `Face`; any brow goes with any mouth.

**6. Script.** True and absurd. Offer ten story ideas with sources and let the user pick, or pick yourself if they said so. Shape: the absurd fact in the first sentence, place and year, a problem that grows, "but", a surprise at the end. Read the sources before writing. Numbers and labels on screen need a source too.

**7. Voice.** `./py tools/voice.py <project>` writes the narration and `words.tsv`, the second every word is spoken. Aim for 195-215 words a minute with almost no pauses. The user's own recording: add `--audio their.mp3`; it is never cut or changed.

**8. Scene list, in writing.** One row per picture: seconds, the words spoken, what we see and the expression, the camera. One picture per clause, 0.8-3 s each, and **the first five shots about a second each**. See `examples/*/scene_list.md`. Add the note to each shot in code with `.say("...")` and `bin/<name> scenes --words words.tsv` prints the table back, so list and film can't drift apart.

**9. Animate, draft at half size.** `bash new_story.sh <name> <look>`, write `stories/<name>.cpp`, `./build.sh <name>`. Stills: `bin/<name> look out/x.jpg "s0@.5,12.4" --words words.tsv --w 270 --cols 12`. Movement test: `bin/<name> motion --words words.tsv` must say the camera is still 0 % of the time. Draft: `./make.sh <name> <look number> words.tsv narration.wav draft`.

**10. Two critic rounds, no more.** Look at a frame every 0.5 s yourself first. Then a second agent plays a fussy animation director (ask the user first if they haven't agreed to agents). Give it the draft, the sample, the scene list and `words.tsv`; ask for time, fault and concrete fix, worst first. Fix, draft again, second round asks "fixed or not?" for each old point plus anything new. Fix and stop. Without agents, do both rounds yourself: once for story, once for broken pictures.

**11. Final.** The same `make.sh` line with `final`: 1080x1920, 24 pictures a second, one file per shot. To redo only shot 4 add `4 4`.

**12. Check the finished file.** `./py tools/motion.py sample.mp4 yours.mp4` (frozen frames under 1 %), `./py tools/hear.py yours.mp4 script.json` (the script must be audible to the last word), and look at the whole film once more.

## How movement works
The rules come from the free guide by LABS (credit below); the code here is ours.
- A value is its start, plus a slow drift, plus overlapping moves. The next move starts 0.3-1.3 s **before** the last one ends. Two moves that each stop look like a slideshow.
- A move **arrives** on the important word, it doesn't start there.
- Between two fast moves the camera should keep 10-85 % of its speed. `bin/<name> motion` measures it.
- Zoom is multiplied, not added, or it feels faster at the end.
- Curves in `core.h`: `peak` (fast in the middle), `softPeak`, `longBrake` (arrives early, settles long). Things that pop overshoot: faces and icons 8-14 %, text 4-6 %, the camera 3 % at most (`settle`).

## Writing a shot
```cpp
F.shot(w("chop", 43) - .3f, CUT, {{.2f,9.3f,7.4f},{.4f,9.3f,.5f},46}, {{.3f,9.3f,6.8f},{.4f,9.3f,.5f},46}, look, G{&HALL},
  [=](Stage& s, float t, float lt, float d) { s.dude(BOSS, idle(BOSS, t, SMUG), {0, 0, 0}); s.over.push_back([=](Canvas& c) { pop(c, "6 FEET", 540, 300, 190, lt); }); }).say("The boss, arms folded (smug)");
```
Camera from, camera to (position, target, angle), look number, sets, then what moves. `CUT`; `FLY` (one continuous camera path through both shots); `WHIP` (sideways smear); `DIS` (dissolve). A `FLY` that would spin right round becomes a `WHIP` by itself.
- Width of the picture = distance x 0.48 at angle 46. Two people side by side need about 4 m.
- `s.at(point)` says where a 3D point lands on the picture; use it to pin labels to things.
- Captions pick a height that is clear of faces and shirt numbers. `F.shots.back().capY = 1600;` sets it by hand.
- `a.legs`: 0 stand, 1 run, 2 sit, 4 no legs (behind a counter, in bed), 5 shuffle seen from the front.
- Overlays: `pop`, `tagBox`, `burst`, `bubble`, `arrow`, `cross`, `card`. Sounds: `cue("name", second, loudness)`, names in `audio.cpp`. Keep the music well under the voice.

## Lessons
**Story**
- The first five shots decide it. Ours went from 2.4 s to about 1 s each.
- An effect lands on its own word. A clank on "drops" instead of "stops" tells the story backwards.
- Stretch the important second. A fall of 1.3 s reads; 0.2 s doesn't.
- If the voice says something went up, the ground line and the gap must be in the picture.
- Invented figures creep in as on-screen labels. Read every label against the sources.

- If the opening line changes after the shots are written, set `WFROM` and `WSHIFT` at the top of the story instead of retiming every word by hand.
- Render one film per folder. Two renders writing to the same `out/` mix their shots.

**Staging**
- Hands need an owner and a grip. A man waving next to a lever isn't turning it: draw the bar from hand to hand.
- Objects follow the story. A stolen painting has to be somewhere in every shot after the theft.
- "Walks in" means towards the door, seen from behind.
- Frame groups for the last second of the camera move, not the first: that is where faces get cut.
- Turn the reflection down on mud, or it reads as water.
- A sign is fully in the picture or fully out. Titles go on sky or plain wall.
- Close-ups of feet need legs side by side (`legs = 5`), or they tangle.

**Engine**
- A flight starts before the cut and ends after it, with both casts blended at top speed, or people blink out in one frame.
- Big ground shapes flicker unless flat layers have a small depth lift (`bias`).
- Cap lamp light on people and pictures, or pale faces burn out. Draw camera flashes in the crowd, not as light on the subject.
- Check the sound of the finished file second by second. One broken sample in a sound effect once muted half of two films; `make.sh` now stops if any spoken second is silent.
- Measure movement at the film's own frame rate. Converting 24 to 30 first makes every fifth frame look frozen.

## Limits
Tested on an Apple Silicon Mac; Linux is built and test-rendered on GitHub. Windows should work through WSL but nobody has tried it. Letters: English plus é and °. Very realistic looks are a poor fit. Nobody can hear the mix here, so ask the user to listen once.

## Credit
The order of the steps, the movement rules and the curve values were learned from LABS' free guide "Histórias em Código", https://github.com/paullabs/historias-em-codigo. No code, art or stories from it are included. Its own licence covers the guide itself.
