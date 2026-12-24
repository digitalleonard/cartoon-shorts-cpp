#pragma once
inline vector<std::shared_ptr<Canvas>> KEEP; inline Canvas* pic(int w_, int h_) { KEEP.push_back(std::make_shared<Canvas>(w_, h_)); return KEEP.back().get(); }
inline Mat paint(uint32_t c, int t = PLAIN, float s = 1, int fl = 0) { return M(c, t, s, fl); }
inline Mat imgMat(const Canvas* c, uint32_t base = 0xffffff, int fl = 0) { Mat m = M(base, PLAIN, 1, fl); m.img = c; m.spec = 0; return m; }
inline void board(Group& g, const Canvas* c, float wd, float ht, const M34& x, int fl = 0) { g.add(quadM({-wd / 2, -ht / 2, 0}, {wd / 2, -ht / 2, 0}, {wd / 2, ht / 2, 0}, {-wd / 2, ht / 2, 0}), x, imgMat(c, 0xffffff, fl)); }
inline Canvas* sign(const vector<string>& L, int w_, int h_, uint32_t bg, uint32_t fg, int f = 0, float z = 0, uint32_t edge = 0x15110f) { Canvas* c = pic(w_, h_); c->fill(rect(0, 0, w_, h_), hex(bg)); c->stroke(rect(h_ * .04f, h_ * .04f, w_ - h_ * .08f, h_ * .92f), h_ * .02f, hex(edge), true); int n = L.size(); float lh = h_ * .82f / n; for (int i = 0; i < n; i++) text(*c, f, L[i], w_ / 2.f, h_ * .09f + lh * (i + .5f) + (z > 0 ? z : lh * .8f) * .36f, z > 0 ? z : lh * .8f, hex(fg), 1, 0, {}, 1, w_ * .88f); return c; }
