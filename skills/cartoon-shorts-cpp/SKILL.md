---
name: cartoon-shorts-cpp
description: Makes vertical cartoon Shorts (YouTube Shorts, TikTok, Reels) from true, surprising stories, with flat cartoon people in a 3D world, a camera that never stops, written scene lists, two review rounds, word-by-word captions, a free local voice, music and sound effects, all drawn by a small C++ engine on the user's computer. Also matches the look, camera moves and pacing of sample videos the user hands over, with new stories. Use when someone asks for a cartoon short, an animated true story, "make a video like this one", or to copy an animation style from a sample video.
---

# Cartoon Shorts in C++

`SKILL` = the folder holding this file. Films live in `~/cartoon-shorts-cpp/<name>/`. Nothing here uses credits, a video generator or an account.

| look | number | good for |
|---|---|---|
| `painted-town` | 0 | bright streets and roads: races, jobs, small-town true stories |
| `thick-ink` | 1 | heavy outlines and comic bursts: inventions, engineering, big builds |
| `dark-heist` | 2 | night museums, warm lamps, wet floors, fast cuts: thefts and mysteries |

## First time
Run `bash SKILL/setup.sh`. It installs nothing, it only lists what is missing. Show the list, say what each item is for and how big it is, and ask before installing. `bash SKILL/setup.sh --voice` then downloads the free voice (about 1 GB with the word-timing model, once).

## Every film
1. Ask one message at most: the story (or "you pick 3 true ones"), the look or a sample video, length, AI voice or their own recording. "Just do it" means pick good defaults.
2. Read `SKILL/GUIDE.md` in full and follow its 12 steps in order. Each step leaves something you can show, and people notice when one is skipped. If you do skip one, say so in the delivery. Without sample videos, take a built-in look and go from step 1 to step 5.
3. Show the script and the scene list once and wait for a yes, unless they told you not to stop.
4. Draft at half size, review it frame by frame, run the two critic rounds, fix, then render the final.
5. Send the video first, then a title, description, sources and hashtags. Say that you can't hear the sound, and ask them to listen once.

## Rules
- True stories only, checked against real sources before writing. Labels and numbers on screen need a source too. Say in the description that speech bubbles and props are made up.
- Copy a style, never someone else's characters, logo, script or footage.
- No cruel jokes about real people, and nothing that could pass as real footage.
- Never upload or post anything without being asked.
- Never show a frame you haven't looked at.
