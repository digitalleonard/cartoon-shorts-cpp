# Cartoon Shorts in C++

A Claude Code skill that turns true stories into vertical cartoon Shorts. Flat cartoon people act in a 3D world, the camera never stops, and every caption lands on its word. A small C++ engine draws all of it on your own computer, so there is no video generator, no credits and no account.

![Frames from the three looks](docs/looks.jpg)

![A few seconds of each film](docs/preview.gif)

## Three looks

| | Good for | Example in the box |
|---|---|---|
| `painted-town` | races, jobs, small-town stories | the 61-year-old farmer who won a 544-mile race |
| `thick-ink` | inventions, engineering | the Chicago hotel lifted six feet with the guests inside |
| `dark-heist` | thefts, mysteries | the plumber who let the Mona Lisa thief out |

You can also hand Claude a sample video and ask for the same look, camera and pacing with your own story. It measures the sample first: cuts, movement, colours, speech speed. It copies the style, never the characters or the script.

## Install

In Claude Code:

```
/plugin marketplace add digitalleonard/cartoon-shorts-cpp
/plugin install cartoon-shorts-cpp@cartoon-shorts-cpp
```

In the Claude desktop app: download `cartoon-shorts-cpp.zip` from [Releases](https://github.com/digitalleonard/cartoon-shorts-cpp/releases/latest), open Settings, Plugins, Add, Upload plugin, and pick the zip. Don't unzip it.

Then start a new session and say:

> Use cartoon-shorts-cpp. Check my computer, then give me 3 true stories to choose from.

## What you need

- A Mac, or Linux, or Windows with WSL. Built and tested on an Apple Silicon Mac. GitHub builds it and renders a test shot on Linux after every change. Nobody has tried Windows yet.
- ffmpeg and a C++ compiler. On a Mac: `xcode-select --install` and `brew install ffmpeg libomp`.
- About 1 GB for the free voice and word timing, once. You can skip the voice and use your own recording.

Claude checks all this and asks before installing anything.

## How long it takes

On a 10-core Mac, a 70-second film takes about 15 seconds to render as a half-size draft and 7 to 8 minutes at 1080x1920. Shots are separate files, so fixing one shot doesn't mean rendering the film again.

## Inside

- 12 expressions with separate brows, eyes and mouths, blinking, eyes that move before the head
- a library with one file per character and object: streets, a farm, a hotel on screw jacks, a museum, vehicles, crowds
- tools that measure a sample's outline and light, chart how a script pulls you along, draw every expression as a sheet, and check the camera never stops
- 40 or so sound effects and three music styles, made by formula, so there is nothing to license
- `GUIDE.md`: the 12 steps, the movement rules, and what went wrong on the first films

## Limits

It suits cartoons, not realistic video. Captions cover English letters. Claude can't hear the result, so listen once before you post.

## Licence

MIT. The fonts (Inter, Anton, Playfair Display, Caveat) are under the SIL Open Font License, copies in `skills/cartoon-shorts-cpp/fonts`. The voice is Kokoro-82M (Apache 2.0), downloaded separately.

The step order and movement rules were learned from the free guide by [LABS](https://github.com/paullabs/historias-em-codigo). None of its code, art or stories are in here.

Made by [Creator Frame](https://www.youtube.com/@CreatorFrame01).
