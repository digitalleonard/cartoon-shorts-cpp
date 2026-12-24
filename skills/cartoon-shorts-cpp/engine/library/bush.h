#pragma once
inline Group bush(int seed, float r, uint32_t c = 0x3f8f2c) { Group g; for (int i = 0; i < 3; i++) g.add(blob(r * (.7f + .3f * h1(seed, i)), seed * 5 + i, .35f, 12), T((i - 1) * r * .8f, r * .45f, h1(seed, i, 3) * r * .4f), M(c, LEAF, 1, SOFT)); return g; }
