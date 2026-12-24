#pragma once
inline Group arch(const Canvas* c, float wd, float ht, uint32_t col) { Group g; for (int s : {-1, 1}) g.add(box(.45f, ht, .45f), T(s * wd / 2, ht / 2, 0), M(col)); g.add(box(wd + .45f, 1.25f, .4f), T(0, ht + .1f, 0), M(col)); board(g, c, wd, 1.1f, T(0, ht + .1f, .21f)); return g; }
