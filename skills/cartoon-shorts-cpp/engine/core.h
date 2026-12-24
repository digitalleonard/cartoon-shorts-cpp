// toonfilm core: maths, noise, colour, easing, and a small 2D painter with text. No libraries needed.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>
using std::string; using std::vector; using std::min; using std::max;
constexpr float PI = 3.14159265f;
struct V2 { float x = 0, y = 0; };
inline V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.y + b.y}; } inline V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.y - b.y}; } inline V2 operator*(V2 a, float s) { return {a.x * s, a.y * s}; }
inline float len(V2 a) { return std::sqrt(a.x * a.x + a.y * a.y); }
struct V3 { float x = 0, y = 0, z = 0; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; } inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; } inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline V3& operator+=(V3& a, V3 b) { a = a + b; return a; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; } inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); } inline V3 norm(V3 a) { float l = len(a); return l > 1e-9f ? a * (1 / l) : V3{0, 1, 0}; }
inline float clamp(float x, float a = 0, float b = 1) { return x < a ? a : x > b ? b : x; }
inline float mix(float a, float b, float k) { return a + (b - a) * k; } inline V3 mix(V3 a, V3 b, float k) { return a + (b - a) * k; } inline V2 mix(V2 a, V2 b, float k) { return a + (b - a) * k; }
inline float smooth(float a, float b, float x) { x = clamp((x - a) / (b - a)); return x * x * (3 - 2 * x); }
// movement curves: nothing in a film moves at one speed
inline float eio(float k) { k = clamp(k); return k < .5f ? 4 * k * k * k : 1 - std::pow(-2 * k + 2, 3.f) / 2; }
inline float eo(float k) { k = 1 - clamp(k); return 1 - k * k * k; } inline float ei(float k) { k = clamp(k); return k * k * k; }
inline float bounce(float k, float s = 1.7f) { k = clamp(k); float q = k - 1; return 1 + (s + 1) * q * q * q + s * q * q; }
inline float spring(float t, float f = 3.2f, float d = 6.f) { return t <= 0 ? 0 : 1 - std::exp(-d * t) * std::cos(2 * PI * f * t); }
// time curves by control points, like a design tool. Movement rules follow the continuous-camera guide by LABS (github.com/paullabs)
inline float bezT(float x, float x1, float y1, float x2, float y2) { if (x <= 0) return 0; if (x >= 1) return 1; float u = x; for (int i = 0; i < 8; i++) { float q = 1 - u, f = 3 * x1 * u * q * q + 3 * x2 * u * u * q + u * u * u - x, d = 3 * x1 * q * q + 6 * (x2 - x1) * u * q + 3 * (1 - x2) * u * u; if (std::fabs(d) < 1e-4f) break; u = clamp(u - f / d); } float lo = 0, hi = 1; { float q = 1 - u, f = 3 * x1 * u * q * q + 3 * x2 * u * u * q + u * u * u; if (std::fabs(f - x) > 1e-3f) for (int i = 0; i < 22; i++) { u = (lo + hi) / 2; q = 1 - u; (3 * x1 * u * q * q + 3 * x2 * u * u * q + u * u * u < x ? lo : hi) = u; } } float q = 1 - u; return 3 * y1 * u * q * q + 3 * y2 * u * u * q + u * u * u; }
inline float peak(float k) { return bezT(k, .825f, 0, .15f, 1); } // change of framing: slow, fast, long brake
inline float softPeak(float k) { return bezT(k, .695f, 0, .29f, 1); } // pushes, joined moves
inline float longBrake(float k) { return bezT(k, .35f, 0, 0, 1); } // things arriving
inline float settle(float k, float over = .12f, float swings = 2) { if (k <= 0) return 0; if (k >= 1) return 1; const float c = .42f; if (k < c) { float u = k / c; return (1 + over) * u * u * (3 - 2 * u); } float u = (k - c) / (1 - c); return 1 + over * std::cos(PI * (swings * u)) * (1 - u) * (1 - u); } // faces 8-14 %, words 4-6 %
inline float bump(float t, float w) { return t < 0 || t > w ? 0 : std::sin(PI * t / w); }
// affine transform, 3 rows of 4
struct M34 { float m[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}}; };
inline V3 mulP(const M34& a, V3 p) { return {a.m[0][0] * p.x + a.m[0][1] * p.y + a.m[0][2] * p.z + a.m[0][3], a.m[1][0] * p.x + a.m[1][1] * p.y + a.m[1][2] * p.z + a.m[1][3], a.m[2][0] * p.x + a.m[2][1] * p.y + a.m[2][2] * p.z + a.m[2][3]}; }
inline V3 mulN(const M34& a, V3 n) { V3 c[3]; for (int i = 0; i < 3; i++) c[i] = {a.m[0][i], a.m[1][i], a.m[2][i]}; V3 r = cross(c[1], c[2]) * n.x + cross(c[2], c[0]) * n.y + cross(c[0], c[1]) * n.z; return norm(dot(cross(c[0], c[1]), c[2]) < 0 ? r * -1 : r); }
inline M34 operator*(const M34& a, const M34& b) { M34 r; for (int i = 0; i < 3; i++) for (int j = 0; j < 4; j++) { r.m[i][j] = j == 3 ? a.m[i][3] : 0; for (int k = 0; k < 3; k++) r.m[i][j] += a.m[i][k] * b.m[k][j]; } return r; }
inline M34 T(float x, float y, float z) { M34 r; r.m[0][3] = x; r.m[1][3] = y; r.m[2][3] = z; return r; } inline M34 T(V3 p) { return T(p.x, p.y, p.z); }
inline M34 S(float x, float y, float z) { M34 r; r.m[0][0] = x; r.m[1][1] = y; r.m[2][2] = z; return r; } inline M34 S(float s) { return S(s, s, s); }
inline M34 RX(float a) { M34 r; float c = std::cos(a), s = std::sin(a); r.m[1][1] = c; r.m[1][2] = -s; r.m[2][1] = s; r.m[2][2] = c; return r; }
inline M34 RY(float a) { M34 r; float c = std::cos(a), s = std::sin(a); r.m[0][0] = c; r.m[0][2] = s; r.m[2][0] = -s; r.m[2][2] = c; return r; }
inline M34 RZ(float a) { M34 r; float c = std::cos(a), s = std::sin(a); r.m[0][0] = c; r.m[0][1] = -s; r.m[1][0] = s; r.m[1][1] = c; return r; }
// noise
inline float h1(int x, int y = 0, int z = 0) { uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)z * 2147483647u; h = (h ^ (h >> 13)) * 1274126177u; h ^= h >> 16; return (h & 0xffffff) / 16777216.f; }
inline float noise(V3 p) { int x = (int)std::floor(p.x), y = (int)std::floor(p.y), z = (int)std::floor(p.z); float fx = p.x - x, fy = p.y - y, fz = p.z - z; fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy); fz = fz * fz * (3 - 2 * fz);
  auto L = [&](int k) { return mix(mix(h1(x, y, z + k), h1(x + 1, y, z + k), fx), mix(h1(x, y + 1, z + k), h1(x + 1, y + 1, z + k), fx), fy); }; return mix(L(0), L(1), fz); }
inline float fbm(V3 p, int o = 3) { float s = 0, a = .5f, n = 0; for (int i = 0; i < o; i++) { s += a * noise(p); n += a; p = p * 2.03f + V3{17.1f, 9.2f, 5.7f}; a *= .5f; } return s / n; }
// colour: inputs are sRGB hex, maths is linear
inline float toLin(float c) { return std::pow(c, 2.2f); } inline float toS(float c) { return std::pow(max(0.f, c), 1 / 2.2f); }
inline V3 hex(uint32_t h) { return {toLin((h >> 16 & 255) / 255.f), toLin((h >> 8 & 255) / 255.f), toLin((h & 255) / 255.f)}; }

struct Px { float r = 0, g = 0, b = 0, a = 0; }; // premultiplied, linear
struct Canvas {
  int w, h; vector<Px> d; float sx = 1, sy = 1, ox = 0, oy = 0; // simple scale + offset transform
  Canvas(int W = 1, int H = 1) : w(W), h(H), d((size_t)W * H) {}
  using Paint = std::function<V3(float, float)>;
  void put(int x, int y, V3 c, float a) { Px& p = d[(size_t)y * w + x]; float k = 1 - a; p = {c.x * a + p.r * k, c.y * a + p.g * k, c.z * a + p.b * k, a + p.a * k}; }
  V2 tr(V2 p) const { return {p.x * sx + ox, p.y * sy + oy}; }
  // filled shape: any number of outlines, holes run the other way
  void fill(const vector<vector<V2>>& cs, V3 c, float al = 1, const Paint* pt = nullptr) {
    float x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9; vector<vector<V2>> q = cs; for (auto& o : q) for (auto& p : o) { p = tr(p); x0 = min(x0, p.x); x1 = max(x1, p.x); y0 = min(y0, p.y); y1 = max(y1, p.y); }
    int X0 = max(0, (int)std::floor(x0) - 1), X1 = min(w - 1, (int)std::ceil(x1) + 1), Y0 = max(0, (int)std::floor(y0)), Y1 = min(h - 1, (int)std::ceil(y1)); if (X0 > X1 || Y0 > Y1) return;
    int bw = X1 - X0 + 3, bh = Y1 - Y0 + 1; vector<float> A((size_t)bw * bh, 0.f);
    for (auto& o : q) for (size_t i = 0; i < o.size(); i++) { V2 a = o[i], b = o[(i + 1) % o.size()]; if (a.y == b.y) continue; float dir = 1; if (a.y > b.y) { std::swap(a, b); dir = -1; } float dx = (b.x - a.x) / (b.y - a.y); float x = a.x; if (a.y < Y0) x += (Y0 - a.y) * dx;
      for (int y = max(Y0, (int)std::floor(a.y)); y <= min(Y1, (int)std::ceil(b.y) - 1); y++) { float ya = max((float)y, a.y), yb = min((float)y + 1, b.y), dy = yb - ya; if (dy <= 0) continue; float xn = x + dx * dy; float d_ = dy * dir, l = min(x, xn), r = max(x, xn); x = xn;
        l = clamp(l - X0, 0, (float)bw - 2); r = clamp(r - X0, 0, (float)bw - 2); float* row = &A[(size_t)(y - Y0) * bw]; int li = (int)l, ri = (int)std::ceil(r); if (ri <= li + 1) { float m = (l + r) / 2 - li; row[li] += d_ * (1 - m); row[li + 1] += d_ * m; }
        else { float s = 1 / (r - l), f = l - li, a0 = .5f * s * (1 - f) * (1 - f), e = r - ri + 1, am = .5f * s * e * e; row[li] += d_ * a0; if (ri == li + 2) row[li + 1] += d_ * (1 - a0 - am); else { float a1 = s * (1.5f - f); row[li + 1] += d_ * (a1 - a0); for (int k = li + 2; k < ri - 1; k++) row[k] += d_ * s; float a2 = a1 + (ri - li - 3) * s; row[ri - 1] += d_ * (1 - a2 - am); } row[ri] += d_ * am; } } }
    for (int y = 0; y < bh; y++) { float s = 0; for (int x = 0; x <= X1 - X0; x++) { s += A[(size_t)y * bw + x]; float cv = min(1.f, std::fabs(s)) * al; if (cv > .003f) put(X0 + x, Y0 + y, pt ? (*pt)((X0 + x + .5f - ox) / sx, (Y0 + y + .5f - oy) / sy) : c, cv); } }
  }
  void fill(const vector<V2>& o, V3 c, float al = 1, const Paint* pt = nullptr) { fill(vector<vector<V2>>{o}, c, al, pt); }
  // a picture inside a box given in drawing units (works when y points up), smoothly resampled
  void image(const Canvas& s, float x, float y, float bw, float bh) { V2 a = tr({x, y}), b = tr({x + bw, y + bh}); float x0 = min(a.x, b.x), x1 = max(a.x, b.x), y0 = min(a.y, b.y), y1 = max(a.y, b.y); float kx = s.w / (x1 - x0), ky = s.h / (y1 - y0); int n = clamp(std::ceil(max(kx, ky)), 1, 8); for (int j = max(0, (int)y0); j < min((float)h, y1); j++) for (int i = max(0, (int)x0); i < min((float)w, x1); i++) { Px q{}; float cv = 0; for (int v = 0; v < n; v++) for (int u = 0; u < n; u++) { float X = (i + (u + .5f) / n - x0) * kx, Y = (j + (v + .5f) / n - y0) * ky; if (X < 0 || Y < 0 || X >= s.w || Y >= s.h) continue; const Px& p = s.d[(size_t)Y * s.w + (int)X]; q.r += p.r; q.g += p.g; q.b += p.b; q.a += p.a; cv++; } if (cv < 1) continue; float m = 1.f / (n * n); Px& d_ = d[(size_t)j * w + i]; float k = 1 - q.a * m; d_ = {q.r * m + d_.r * k, q.g * m + d_.g * k, q.b * m + d_.b * k, q.a * m + d_.a * k}; } }
  // stroked line with round ends
  void stroke(const vector<V2>& pp, float wd, V3 c, bool closed = false, float al = 1) { if (pp.empty()) return; vector<V2> p = pp; for (auto& q : p) q = tr(q); if (closed) p.push_back(p[0]); if (p.size() == 1) p.push_back(p[0]); float r = max(.35f, wd * std::fabs(sx) / 2); float x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9; for (auto& q : p) { x0 = min(x0, q.x); x1 = max(x1, q.x); y0 = min(y0, q.y); y1 = max(y1, q.y); }
    int X0 = max(0, (int)(x0 - r - 1)), X1 = min(w - 1, (int)(x1 + r + 2)), Y0 = max(0, (int)(y0 - r - 1)), Y1 = min(h - 1, (int)(y1 + r + 2)); if (X0 > X1 || Y0 > Y1) return; int bw = X1 - X0 + 1; vector<float> A((size_t)bw * (Y1 - Y0 + 1), 0.f);
    for (size_t i = 0; i + 1 < p.size(); i++) { V2 a = p[i], b = p[i + 1], e = b - a; float L = e.x * e.x + e.y * e.y; int bx0 = max(X0, (int)(min(a.x, b.x) - r - 1)), bx1 = min(X1, (int)(max(a.x, b.x) + r + 2)), by0 = max(Y0, (int)(min(a.y, b.y) - r - 1)), by1 = min(Y1, (int)(max(a.y, b.y) + r + 2));
      for (int y = by0; y <= by1; y++) for (int x = bx0; x <= bx1; x++) { V2 q{x + .5f - a.x, y + .5f - a.y}; float k = L > 0 ? clamp((q.x * e.x + q.y * e.y) / L) : 0; float dd = std::hypot(q.x - e.x * k, q.y - e.y * k); float cv = clamp(r - dd + .5f); float& t = A[(size_t)(y - Y0) * bw + x - X0]; if (cv > t) t = cv; } }
    for (int y = Y0; y <= Y1; y++) for (int x = X0; x <= X1; x++) { float cv = A[(size_t)(y - Y0) * bw + x - X0] * al; if (cv > .003f) put(x, y, c, cv); } }
};
// shape helpers
inline vector<V2> ell(float cx, float cy, float rx, float ry, float a0 = 0, float a1 = 2 * PI, int n = 48) { vector<V2> o; bool full = std::fabs(a1 - a0) > 6.28f; for (int i = 0; i < n + (full ? 0 : 1); i++) { float a = a0 + (a1 - a0) * i / n; o.push_back({cx + std::cos(a) * rx, cy + std::sin(a) * ry}); } return o; }
inline vector<V2> rrect(float x, float y, float w, float h, float r) { r = min(r, min(w, h) / 2); vector<V2> o; V2 c[4] = {{x + w - r, y + h - r}, {x + r, y + h - r}, {x + r, y + r}, {x + w - r, y + r}}; for (int k = 0; k < 4; k++) for (int i = 0; i <= 8; i++) { float a = (k + i / 8.f) * PI / 2; o.push_back({c[k].x + std::cos(a) * r, c[k].y + std::sin(a) * r}); } return o; }
inline vector<V2> rect(float x, float y, float w, float h) { return {{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}}; }
inline vector<V2> bez(V2 a, V2 b, V2 c, int n = 18) { vector<V2> o; for (int i = 0; i <= n; i++) { float t = i / (float)n; o.push_back(a * ((1 - t) * (1 - t)) + b * (2 * t * (1 - t)) + c * (t * t)); } return o; }
inline vector<V2> spline(const vector<V2>& p, bool closed = true, int n = 8) { vector<V2> o; int N = p.size(); for (int i = 0; i < (closed ? N : N - 1); i++) { auto P = [&](int k) { return closed ? p[(k + N) % N] : p[max(0, min(N - 1, k))]; }; V2 a = P(i - 1), b = P(i), c = P(i + 1), d = P(i + 2); for (int j = 0; j < n; j++) { float t = j / (float)n, t2 = t * t, t3 = t2 * t; o.push_back((b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * t2 + (b * 3 - a - c * 3 + d) * t3) * .5f); } } if (!closed) o.push_back(p.back()); return o; }
// text from baked glyph outlines (fonts.h)
struct Glyph { float adv; vector<vector<V2>> c; }; struct Font { std::map<int, Glyph> g; float cap = .7f; };
extern Font FONTS[4]; // 0 heavy sans, 1 condensed, 2 serif, 3 handwriting
inline float textW(int f, const string& s, float z, float track = 0) { float x = 0; for (unsigned char ch : s) { auto it = FONTS[f].g.find(ch); x += (it == FONTS[f].g.end() ? .3f : it->second.adv) * z + track; } return x - track; }
inline vector<vector<V2>> textPath(int f, const string& s, float x, float y, float z, float track = 0) { vector<vector<V2>> o; for (unsigned char ch : s) { auto it = FONTS[f].g.find(ch); if (it == FONTS[f].g.end()) { x += .3f * z; continue; } for (auto& c : it->second.c) { vector<V2> q; q.reserve(c.size()); for (auto& p : c) q.push_back({x + p.x * z, y - p.y * z}); o.push_back(q); } x += it->second.adv * z + track; } return o; }
inline void text(Canvas& c, int f, const string& s, float x, float y, float z, V3 col, int al = 0, float edge = 0, V3 ec = {0, 0, 0}, float op = 1, float maxW = 0) { if (maxW > 0) { float w = textW(f, s, z); if (w > maxW) z *= maxW / w; } if (al) x -= textW(f, s, z) * (al == 1 ? .5f : 1); auto p = textPath(f, s, x, y, z); if (edge > 0) for (auto& o : p) c.stroke(o, edge * 2, ec, true, op); c.fill(p, col, op); }
