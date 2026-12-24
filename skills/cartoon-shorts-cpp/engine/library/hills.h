#pragma once
inline Group hills(uint32_t c, float r = 170, int n = 16, float ht = 22, int seed = 1, int tex = GRASS) { Group g; for (int i = 0; i < n; i++) { float a = 2 * PI * i / n + h1(seed, i) * .2f; g.add(sphere(1, 20), T(std::cos(a) * r, -ht * .35f, std::sin(a) * r) * S(r * .33f, ht * (.6f + .8f * h1(seed, i, 2)), r * .2f), M(c, tex, 6, NOLINE | NOSHADOW)); } return g; }
