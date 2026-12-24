#pragma once
inline Group signPost(const Canvas* c, float wd, float ht, float up, uint32_t post = 0x7a5a3a) { Group g; g.add(box(wd + .06f, ht + .06f, .06f), T(0, up + ht / 2, 0), M(0xe8e4da)); board(g, c, wd, ht, T(0, up + ht / 2, .034f)); for (int s : {-1, 1}) g.add(box(.09f, up + ht * .9f, .08f), T(s * wd * .38f, (up + ht * .9f) / 2, -.07f), M(post, WOOD)); return g; }
