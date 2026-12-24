#pragma once
inline Group cloudPuff(float s, uint32_t c, int seed) { Group g; Mat m = M(c, PLAIN, 1, SOFT | NOSHADOW | NOLINE); m.emit = .25f; for (int i = 0; i < 9; i++) g.add(sphere(s * (.42f + .4f * h1(seed, i)), 26, .8f), T((i - 4) * s * .42f, s * .28f * std::sin(i * 1.9f), h1(seed, i, 2) * s * .5f), m); return g; }
