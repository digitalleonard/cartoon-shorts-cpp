#pragma once
inline Group fence(float L, uint32_t c = 0x9c8468) { Group g; int n = L / 3; for (int i = 0; i <= n; i++) g.add(box(.13f, 1.15f, .13f), T(-L / 2 + i * 3, .57f, 0), M(c, WOOD)); for (float y : {.45f, .8f, 1.05f}) g.add(box(L, .035f, .035f), T(0, y, 0), M(0x8b8177)); return g; }
