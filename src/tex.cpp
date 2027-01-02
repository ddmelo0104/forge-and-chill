#include "mapa.h"
#include "minas.h"
#include "tex.h"
#include "gfx.h"
#include "gen.h"
#include "pele.h"

namespace {
struct Tx {
    int w, h; vector<Col> p; Tx(int W, int H, Col c = Col(0, 0, 0, 0)) : w(W), h(H), p(W* H, c) {}
    Col& at(int x, int y) { return p[imod(y, h) * w + imod(x, w)]; }
    void set(int x, int y, Col c) { at(x, y) = c; }
    void mul(int x, int y, float k) { Col& c = at(x, y); int a = c.a; c = mulc(c, k); c.a = (u8)a; }
};
// ruido periodico
float pn(float x, float y, int px, int py, u32 s) {
    int xi = ifloor(x), yi = ifloor(y); float fx = x - xi, fy = y - yi; fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
    auto h = [&](int a, int b) { return hash01(imod(a, px), imod(b, py), s); };
    return lerpf(lerpf(h(xi, yi), h(xi + 1, yi), fx), lerpf(h(xi, yi + 1), h(xi + 1, yi + 1), fx), fy);
}
float pfb(int x, int y, int w, int h, float sc, u32 s) { // sc = celulas no lado maior
    int px = std::max(1, (int)sc), py = std::max(1, (int)(sc * h / w + .5f)); float u = x * px / (float)w, v = y * py / (float)h;
    return pn(u, v, px, py, s) * .55f + pn(u * 2, v * 2, px * 2, py * 2, s + 1) * .3f + pn(u * 4, v * 4, px * 4, py * 4, s + 2) * .15f;
}
// worley periodico: retorna d1, d2 e id
void pworley(float x, float y, int px, int py, u32 s, float& d1, float& d2, u32& id, float ay = 1) {
    int xi = ifloor(x), yi = ifloor(y); d1 = d2 = 9; id = 0;
    for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { u32 h = hash2(imod(xi + i, px), imod(yi + j, py), s); float a = xi + i + .12f + .76f * (h & 0xFFFF) / 65536.f - x, b = (yi + j + .12f + .76f * (h >> 16) / 65536.f - y) * ay, d = std::sqrt(a * a + b * b); if (d < d1) { d2 = d1; d1 = d; id = h; } else if (d < d2) d2 = d; }
}
typedef vector<Col> Ramp;
Ramp ramp(u32 base, float spread = 1, int n = 5) { Ramp r; Col b = hex(base); for (int i = 0; i < n; i++) { float t = (i - (n - 1) / 2.f) / ((n - 1) / 2.f); r.push_back(shade(b, t * .42f * spread)); } return r; }
Col pickR(const Ramp& r, float v, int x, int y, float dith = .5f) { static const int B[16] = { 0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5 }; float d = (B[(y & 3) * 4 + (x & 3)] + .5f) / 16 - .5f; int n = (int)r.size(); int i = clampT((int)std::floor(v * n + d * dith), 0, n - 1); return r[i]; }

void gGrass(Tx& t, u32 c, u32 s, float spread = .55f, int marks = 90) {
    Ramp r = ramp(c, spread); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { float v = pfb(x, y, t.w, t.h, 6, s) * .8f + pfb(x, y, t.w, t.h, 16, s + 9) * .3f; t.set(x, y, pickR(r, clampf((v - .3f) * 1.35f), x, y, .7f)); }
    Rng g(s); for (int i = 0; i < marks; i++) { int x = g.i(0, t.w - 1), y = g.i(0, t.h - 1); bool li = g.chance(.55f); Col k = li ? r[4] : r[0]; t.set(x, y, mix(t.at(x, y), k, .7f)); t.set(x, y + 1, mix(t.at(x, y + 1), k, .5f)); if (g.chance(.4f)) t.set(x + (g.chance(.5f) ? 1 : -1), y, mix(t.at(x, y), k, .5f)); }
}
void gDirt(Tx& t, u32 c, u32 s, float spread = .6f, int peb = 26, u32 pc = 0x9a8f80) {
    Ramp r = ramp(c, spread); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { float v = pfb(x, y, t.w, t.h, 8, s) * .7f + hash01(x, y, s) * .16f + .1f; t.set(x, y, pickR(r, clampf((v - .25f) * 1.5f), x, y, .5f)); }
    Rng g(s + 5); for (int i = 0; i < peb; i++) { int x = g.i(0, t.w - 1), y = g.i(0, t.h - 1), w = g.i(1, 3); Col k = shade(hex(pc), g.f(-.35f, .15f)); for (int j = 0; j < w; j++) { t.set(x + j, y, shade(k, .25f)); if (w > 1) t.set(x + j, y + 1, k); t.mul(x + j, y + (w > 1 ? 2 : 1), .72f); } }
}
void gCobble(Tx& t, u32 c, u32 s, int nx, int ny, float gap = .10f, u32 mortar = 0, float spread = .7f) {
    Ramp r = ramp(c, spread); Col m = mortar ? hex(mortar) : shade(hex(c), -.62f);
    for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { float d1, d2, e1, e2; u32 id, i2; pworley(x * nx / (float)t.w, y * ny / (float)t.h, nx, ny, s, d1, d2, id); pworley((x - 1) * nx / (float)t.w, (y - 1) * ny / (float)t.h, nx, ny, s, e1, e2, i2); float g = d2 - d1; float v = .35f + .35f * ((id >> 8 & 255) / 255.f) + (hash01(x, y, s) - .5f) * .12f; if (i2 != id || e2 - e1 < gap) v += .28f; else if (g < gap * 2.4f) v -= .16f; t.set(x, y, g < gap ? m : pickR(r, clampf(v), x, y, .4f)); }
}
void gCave(Tx& t, u32 c, u32 s, float spread = .55f, u32 fleck = 0, int nf = 0, float crack = .05f) {
    Ramp r = ramp(c, spread); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { float d1, d2; u32 id; pworley(x * 6 / (float)t.w, y * 5 / (float)t.h, 6, 5, s, d1, d2, id); float v = pfb(x, y, t.w, t.h, 9, s) * .55f + ((id >> 5) & 255) / 255.f * .28f + hash01(x, y, s) * .1f; Col k = pickR(r, clampf((v - .18f) * 1.4f), x, y, .5f); if (d2 - d1 < crack) k = shade(k, -.3f); t.set(x, y, k); }
    Rng g(s); for (int i = 0; i < nf; i++) { int x = g.i(0, t.w - 1), y = g.i(0, t.h - 1); t.set(x, y, hex(fleck)); if (g.chance(.4f)) t.set(x + 1, y, shade(hex(fleck), -.25f)); }
}
void gPlanks(Tx& t, u32 c, u32 s, int ph = 8) {
    Ramp r = ramp(c, .6f); for (int y = 0; y < t.h; y++) { int row = y / ph; int off = (int)(hash01(row, 1, s) * t.w); for (int x = 0; x < t.w; x++) { int xx = imod(x + off, t.w); int pl = xx / 32; float base = .35f + .35f * hash01(row, pl, s + 3); float gr = pn(xx * 3 / 32.f + row * 3.7f, (y % ph) * .9f + row * 11, 999, 999, s) * .3f; float v = base + gr - .1f; Col k = pickR(r, clampf(v), x, y, .3f); if (y % ph == ph - 1) k = shade(k, -.5f); else if (y % ph == 0) k = shade(k, .16f); if (xx % 32 == 0) k = shade(k, -.45f); if ((xx % 32 == 2 || xx % 32 == 30) && y % ph == ph / 2) k = shade(k, -.35f); t.set(x, y, k); } }
}
void gTiles(Tx& t, u32 c, u32 s, int tw, int th, float var = .3f, bool crackd = false, u32 grout = 0) {
    Ramp r = ramp(c, .6f); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { int a = x / tw, b = y / th, fx = x % tw, fy = y % th; float v = .5f + (hash01(a, b, s) - .5f) * var * 2 + (pfb(x, y, t.w, t.h, 12, s) - .5f) * .4f; Col k = pickR(r, clampf(v), x, y, .4f); if (fx == 0 || fy == 0) k = grout ? hex(grout) : shade(k, -.5f); else if (fx == 1 || fy == 1) k = shade(k, .18f); else if (fx == tw - 1 || fy == th - 1) k = shade(k, -.15f); if (crackd) { float d1, d2; u32 id; pworley(x * 5 / (float)t.w, y * 5 / (float)t.h, 5, 5, s + 7, d1, d2, id); if (d2 - d1 < .04f && (id & 3) == 0) k = shade(k, -.45f); } t.set(x, y, k); }
}
void gCarpet(Tx& t, u32 c, u32 trim, u32 s) { gTiles(t, c, s, 64, 48, .02f); Ramp r = ramp(c, .35f), q = ramp(trim, .4f); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { int fx = x % 16, fy = y % 12; Col k = r[((x + y) & 1) ? 2 : 1]; int dx = std::abs(fx - 8), dy = std::abs(fy - 6); if (dx + dy == 5) k = q[2]; if (dx + dy <= 1) k = q[3]; if ((fx == 0 && fy == 0)) k = q[1]; t.set(x, y, k); } }
// paredes
void wRock(Tx& t, u32 c, u32 s, int nx = 7, int ny = 6, float spread = .85f, u32 fleck = 0, int nf = 0, float moss = 0, u32 mossC = 0x5d7a3a) {
    Ramp r = ramp(c, spread, 6); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { float wx = x + (pfb(x, y, t.w, t.h, 8, s + 4) - .5f) * 7, wy = y + (pfb(x, y, t.w, t.h, 8, s + 6) - .5f) * 5; float d1, d2, e1, e2; u32 id, i2; pworley(wx * nx / (float)t.w, wy * ny / (float)t.h, nx, ny, s, d1, d2, id, 1.3f); pworley((wx - .6f) * nx / (float)t.w, (wy - 1.4f) * ny / (float)t.h, nx, ny, s, e1, e2, i2, 1.3f); float g = d2 - d1; float v = .30f + .30f * ((id >> 8 & 255) / 255.f) + (pfb(x, y, t.w, t.h, 18, s) - .5f) * .3f; if (i2 != id) v += .30f; else if (g < .16f) v -= .15f; if (g < .055f) v = .02f; Col k = pickR(r, clampf(v), x, y, .5f); if (moss > 0) { float m = pfb(x, y, t.w, t.h, 7, s + 31); if (m > 1 - moss && i2 == id) k = pickR(ramp(mossC, .7f), clampf((m - 1 + moss) * 4 + .2f), x, y, .7f); } t.set(x, y, k); }
    Rng g(s); for (int i = 0; i < nf; i++) { int x = g.i(0, t.w - 1), y = g.i(0, t.h - 1); t.set(x, y, hex(fleck)); if (g.chance(.5f)) t.set(x, y + 1, shade(hex(fleck), -.3f)); }
}
void wTop(Tx& t, u32 c, u32 s) { gCave(t, c, s, .6f, 0, 0, .06f); for (auto& k : t.p) k = shade(k, -.22f); }
void wBrick(Tx& t, u32 c, u32 s, int bw, int bh, u32 mortar, float spread = .75f, float var = .5f) {
    Ramp r = ramp(c, spread); for (int y = 0; y < t.h; y++) { int row = y / bh; int off = (row & 1) ? bw / 2 : 0; for (int x = 0; x < t.w; x++) { int xx = x + off, a = imod(xx / bw, t.w / bw), fx = xx % bw, fy = y % bh; float v = .5f + (hash01(a, row, s) - .5f) * var + (hash01(x, y, s) - .5f) * .18f; Col k; if (fx == 0 || fy == bh - 1) k = hex(mortar); else { if (fy == 0) v += .22f; if (fx == bw - 1 || fy == bh - 2) v -= .15f; k = pickR(r, clampf(v), x, y, .4f); } t.set(x, y, k); } }
}
void wPlanksV(Tx& t, u32 c, u32 s, int pw = 8) { Ramp r = ramp(c, .65f); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { int a = x / pw, fx = x % pw; float v = .35f + .3f * hash01(a, 0, s) + pn(fx * .9f + a * 9, y * .13f + a * 5, 999, 999, s) * .35f - .1f; Col k = pickR(r, clampf(v), x, y, .3f); if (fx == 0) k = shade(k, -.5f); else if (fx == 1) k = shade(k, .14f); int yy = imod(y - 24, 48); if (yy == 3 || yy == 4 || yy == 19 || yy == 20) { k = shade(hex(c), yy == 3 || yy == 19 ? -.1f : -.42f); if (fx == pw / 2) k = shade(k, -.4f); } t.set(x, y, k); } }
void wPlaster(Tx& t, u32 c, u32 beam, u32 s) { Ramp r = ramp(c, .3f), b = ramp(beam, .5f); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { int fx = x % 16, yy = imod(y, 24); Col k = pickR(r, clampf(pfb(x, y, t.w, t.h, 9, s) * 1.2f - .1f), x, y, .5f); if (fx < 3 || yy < 3 || yy > 20) k = b[fx == 0 || yy == 0 || yy == 21 ? 3 : (fx == 2 || yy == 2 || yy == 23 ? 0 : 2)]; else { int d = (x / 16) & 1 ? fx - 3 : 15 - fx; if (std::abs(d * 18 / 13 - (yy - 3)) <= 1) k = b[2 - (d * 18 / 13 - (yy - 3) > 0)]; } t.set(x, y, k); } }
void glowPix(Tx& t, u32 c, u32 s, int n, int e) { Rng g(s); for (int i = 0; i < n; i++) { int x = g.i(0, t.w - 1), y = g.i(0, t.h - 1); Col k = hex(c, 255 - e); t.set(x, y, k); if (g.chance(.6f)) t.set(x + 1, y, withA(shade(k, -.2f), 255 - e * 2 / 3)); if (g.chance(.3f)) t.set(x, y + 1, withA(shade(k, -.3f), 255 - e / 2)); } }
void veins(Tx& t, u32 c, u32 s, float th, int e) { for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { float d1, d2; u32 id; float wx = x + (pfb(x, y, t.w, t.h, 8, s) - .5f) * 10, wy = y + (pfb(x, y, t.w, t.h, 8, s + 2) - .5f) * 8; pworley(wx * 4 / t.w, wy * 3 / t.h, 4, 3, s, d1, d2, id); if (d2 - d1 < th) { float k = 1 - (d2 - d1) / th; t.set(x, y, withA(shade(hex(c), k * .5f - .3f), 255 - (int)(e * (0.4f + .6f * k)))); } } }

vector<Col> gAvg(64), bAvg(32);
Col avg(const Tx& t) { long r = 0, g = 0, b = 0; for (auto& c : t.p) { r += c.r; g += c.g; b += c.b; } int n = (int)t.p.size(); return Col((int)(r / n), (int)(g / n), (int)(b / n)); }

void ground(int id, Tx& t) {
    u32 s = 100 + id * 17;
    switch (id) {
    case G_VOID: for (auto& c : t.p) c = Col(8, 7, 12); break;
    case G_BED: gDirt(t, 0x8a8268, s, .5f, 40, 0xb0a890); break;
    case G_DEEPBED: gDirt(t, 0x3e4a4a, s, .5f, 20, 0x5a6a68); break;
    case G_SWAMPBED: gDirt(t, 0x4a4628, s, .5f, 14, 0x6a6238); break;
    case G_LAVABED: gCave(t, 0x4a2018, s, .8f, 0xff7a20, 10); break;
    case GC_STONE: gCave(t, 0x6b6058, s, .55f, 0x8a8078, 24); break;
    case GC_MOSS: gCave(t, 0x545a40, s, .6f, 0x7c8c48, 60); break;
    case GC_MUD: gDirt(t, 0x4a4432, s, .6f, 14, 0x6e6a48); break;
    case GC_SAND: gDirt(t, 0x9c7f58, s, .5f, 30, 0xd8c8a0); break;
    case GC_ICE: gCave(t, 0x7394ac, s, .55f, 0xd8f0ff, 40, .07f); break;
    case GC_ASH: gCave(t, 0x3e3638, s, .6f, 0x5a4c4c, 30, .06f); glowPix(t, 0xff6a1c, s, 7, 190); break;
    case GC_CRYSTAL: gCave(t, 0x4c4268, s, .6f, 0x9a80d8, 30); glowPix(t, 0xb890ff, s, 8, 150); break;
    case GC_CRYPT: gTiles(t, 0x504a54, s, 16, 12, .35f, true); break;
    case GC_TIDE: gCave(t, 0x44595e, s, .55f, 0x86a8a4, 30); break;
    case GC_DEEP: gCave(t, 0x2c2834, s, .7f, 0x4c4460, 26, .06f); break;
    case G_DIRT: gDirt(t, 0x7a5a3e, s, .55f, 26); break;
    case G_PATH: gDirt(t, 0x9a7a54, s, .42f, 44, 0xb8a488); break;
    case G_COBBLE: gCobble(t, 0x8a8078, s, 9, 8, .10f, 0x4c4238); break;
    case G_FARM: case G_WETFARM: { gDirt(t, id == G_FARM ? 0x6e4c32 : 0x4e3424, s, .5f, 6); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { int f = y % 6; t.mul(x, y, f == 0 ? 1.18f : f >= 4 ? .72f : 1.f); } break; }
    case G_SAND: { gDirt(t, 0xcdb082, s, .35f, 16, 0xe8d8b0); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { float v = std::sin((y + std::sin(x * TAU / 64) * 3 + std::sin(x * TAU / 32 + 1) * 1.5f) * TAU / 12); if (v > .82f) t.mul(x, y, 1.07f); else if (v < -.88f) t.mul(x, y, .92f); } break; }
    case G_MUD: gDirt(t, 0x5a4a34, s, .55f, 10, 0x7a6a48); break;
    case G_ASH: gDirt(t, 0x5a5254, s, .5f, 26, 0x7c7272); glowPix(t, 0xff6a1c, s, 5, 170); break;
    case G_GRAVEL: gDirt(t, 0x7c766e, s, .6f, 90, 0xa8a298); break;
    case G_BONE: gDirt(t, 0xbfae90, s, .4f, 34, 0xf0e6cc); break;
    case G_GRASS: gGrass(t, 0x8a9440, s, .5f); break;
    case G_GRASS_DARK: gGrass(t, 0x4c6a3a, s, .6f); break;
    case G_GRASS_SWAMP: gGrass(t, 0x5e6632, s, .6f); break;
    case G_GRASS_DRY: gGrass(t, 0x9c9254, s, .5f); break;
    case G_GRASS_DEAD: gGrass(t, 0x5c5a4c, s, .6f); break;
    case G_GRASS_ASTRAL: gGrass(t, 0x5a4c8c, s, .6f); glowPix(t, 0x9ad0ff, s, 6, 110); break;
    case G_GRASS_CEU: { gGrass(t, 0x587c70, s, .58f); Rng g(s + 2); for (int i = 0; i < 26; i++) { int x = g.i(0, 63), y = g.i(0, 47); t.set(x, y, mix(t.at(x, y), hex(0xd0b868), .55f)); } break; }
    case G_GRASS_RUBRO: gGrass(t, 0x463647, s, .66f); { Rng g(s + 2); for (int i = 0; i < 20; i++) { int x = g.i(0, 63), y = g.i(0, 47); t.set(x, y, mix(t.at(x, y), hex(0xa8283e), .62f)); } } glowPix(t, 0xd03048, s, 3, 70); break;
    case G_PETALA: { gGrass(t, 0x3a2c38, s, .55f, 40); Rng g(s); u32 L[] = { 0xa01e36, 0xc42c48, 0x74142a, 0xd24a64, 0x52101e }; for (int i = 0; i < 120; i++) { int x = g.i(0, 63), y = g.i(0, 47); Col k = hex(L[g.i(0, 4)]); t.set(x, y, k); if (g.chance(.6f)) t.set(x + 1, y, shade(k, -.18f)); if (g.chance(.35f)) t.set(x, y + 1, shade(k, -.35f)); } break; }
    case GC_CEU: gCave(t, 0x6a7482, s, .55f, 0x9ad0cc, 26, .08f); glowPix(t, 0x7ae0d8, s, 4, 90); break;
    case GC_RUBRO: gCave(t, 0x3a2026, s, .65f, 0x66303a, 34, .06f); glowPix(t, 0xff3048, s, 4, 120); break;
    case G_SNOW: { Ramp r = ramp(0xbdc7dc, .28f); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) t.set(x, y, pickR(r, clampf((pfb(x, y, t.w, t.h, 5, s) - .25f) * 1.8f), x, y, .8f)); Rng g(s); for (int i = 0; i < 20; i++) t.set(g.i(0, 63), g.i(0, 47), Col(250, 252, 255)); break; }
    case G_LEAVES: { gGrass(t, 0x7c6a34, s, .5f, 30); Rng g(s); u32 L[] = { 0xc8602a, 0xd88a34, 0xa8442a, 0xe0a848, 0x8a4a2a }; for (int i = 0; i < 130; i++) { int x = g.i(0, 63), y = g.i(0, 47); Col k = hex(L[g.i(0, 4)]); t.set(x, y, k); if (g.chance(.6f)) t.set(x + 1, y, shade(k, -.2f)); if (g.chance(.3f)) t.set(x, y + 1, shade(k, -.35f)); } break; }
    case G_MYCEL: gGrass(t, 0x5c5478, s, .6f, 50); glowPix(t, 0x7ae0d0, s, 8, 120); break;
    case G_ICE: { Ramp r = ramp(0x9cc4dc, .3f); for (int y = 0; y < t.h; y++) for (int x = 0; x < t.w; x++) { float d1, d2; u32 id; pworley(x * 3 / 64.f, y * 3 / 48.f, 3, 3, s, d1, d2, id); Col k = pickR(r, clampf(pfb(x, y, 64, 48, 4, s) * 1.4f - .2f), x, y, .8f); if (d2 - d1 < .035f) k = Col(226, 242, 250); t.set(x, y, k); } break; }
    case G_WOOD: gPlanks(t, 0x94683e, s); break; case G_DARKWOOD: gPlanks(t, 0x5a3e2c, s); break; case G_PLANKBRIDGE: gPlanks(t, 0x86643e, s, 6); break;
    case G_STONEF: gTiles(t, 0x807a74, s, 16, 12, .3f); break; case G_BRICKF: wBrick(t, 0x9a5a44, s, 8, 6, 0x5a4238, .6f); break;
    case G_CARPET_R: gCarpet(t, 0x8a2a2a, 0xd8a848, s); break; case G_CARPET_B: gCarpet(t, 0x2e4478, 0xc8c8d8, s); break; case G_CARPET_G: gCarpet(t, 0x2e5a3a, 0xd8c070, s); break;
    case G_MARBLE: gTiles(t, 0xc8c2bc, s, 16, 12, .12f); break; case G_CRYPTF: gTiles(t, 0x5c5866, s, 32, 24, .3f, true); break; case G_OBSIDF: gTiles(t, 0x2c2636, s, 16, 12, .3f); glowPix(t, 0x9050d0, s, 5, 110); break;
    case G_RUNEF: { gTiles(t, 0x54506a, s, 32, 24, .2f); Rng g(s); for (int j = 0; j < 2; j++) for (int i = 0; i < 2; i++) for (int k = 0; k < 9; k++) { int x = i * 32 + 12 + g.i(0, 8), y = j * 24 + 8 + g.i(0, 8); t.set(x, y, hex(0x70e0ff, 90)); t.set(x, y + 1, hex(0x50b0e0, 130)); } break; }
    case G_STRAWF: { gDirt(t, 0xb8944a, s, .6f, 0); Rng g(s); for (int i = 0; i < 160; i++) { int x = g.i(0, 63), y = g.i(0, 47), l = g.i(2, 5); Col k = shade(hex(0xd0ac5c), g.f(-.4f, .3f)); for (int j = 0; j < l; j++) t.set(x + j, y + (j * g.i(0, 1)) / 2, k); } break; }
    case G_ICEF: wBrick(t, 0x9cc8dc, s, 16, 12, 0xd8f0fa, .4f); break;
    default: gDirt(t, 0x7a5a3e, s); }
}
void block(int b, Tx& sd, Tx& tp) {
    u32 s = 900 + b * 31; switch (b) {
    case B_ROCK: wRock(sd, 0x746860, s); wTop(tp, 0x6e625a, s); break;
    case B_MOSS: wRock(sd, 0x5c5a4c, s, 7, 6, .85f, 0, 0, .55f); wTop(tp, 0x505a3c, s); break;
    case B_MUD: wRock(sd, 0x4e4836, s, 5, 5, .8f, 0x7c8848, 20, .35f, 0x5a6a30); wTop(tp, 0x46422e, s); break;
    case B_SAND: { wRock(sd, 0xa88458, s, 5, 8, .7f, 0xe8d8b0, 16); for (int y = 0; y < 48; y++) for (int x = 0; x < 64; x++) if ((y + (int)(pfb(x, y, 64, 48, 6, s) * 6)) % 8 == 0) sd.mul(x, y, .84f); wTop(tp, 0x9c7c54, s); break; }
    case B_ICE: wRock(sd, 0x7ca4c0, s, 6, 5, .9f, 0xf0fbff, 26); wTop(tp, 0x86a8c0, s); break;
    case B_BASALT: wRock(sd, 0x403a3e, s, 9, 4, .9f); veins(sd, 0xff6418, s + 3, .035f, 200); wTop(tp, 0x3a3438, s); break;
    case B_CRYSTAL: wRock(sd, 0x54467a, s, 7, 6, .95f, 0xc8a8ff, 22); glowPix(sd, 0xb08cff, s, 10, 150); wTop(tp, 0x4c4070, s); break;
    case B_CRYPT: wRock(sd, 0x4e4850, s, 6, 6, .85f); wTop(tp, 0x46404a, s); break;
    case B_TIDE: wRock(sd, 0x486066, s, 7, 7, .85f, 0x9cc8c0, 14, .3f, 0x3a7a6a); wTop(tp, 0x40565a, s); break;
    case B_SLATE: wRock(sd, 0x332e3e, s, 5, 9, .95f); wTop(tp, 0x2a2634, s); break;
    case B_DIRT: { gDirt(sd, 0x6e4e36, s, .75f, 40, 0x94887c); wTop(tp, 0x64482f, s); break; }
    case B_DWARF: wBrick(sd, 0x6a6470, s, 16, 12, 0x2c2832, .8f); veins(sd, 0xe8a040, s, .012f, 120); wTop(tp, 0x5c5862, s); break;
    case B_BEDROCK: wRock(sd, 0x221e2a, s, 4, 4, 1.1f); wTop(tp, 0x1c1824, s); break;
    case B_BONEROCK: wRock(sd, 0xb8a688, s, 6, 6, .8f, 0xf0e8d0, 30); wTop(tp, 0xa89878, s); break;
    case B_CEU: wRock(sd, 0x727e8c, s, 6, 7, .92f, 0xc0e0e0, 18, .28f, 0x4a746a); veins(sd, 0x66d8cc, s + 3, .018f, 130); wTop(tp, 0x66727e, s); break;
    case B_RUBRO: wRock(sd, 0x46262c, s, 6, 6, .95f, 0x98384a, 16); veins(sd, 0xc81c34, s + 3, .02f, 110); wTop(tp, 0x3c2228, s); break;
    case B_SEBE: { gGrass(sd, 0x4a1a26, s, 1.1f, 240); gGrass(tp, 0x5c2230, s, .95f, 190); Rng g(s); for (Tx* q : { &sd, &tp }) for (int i = 0; i < 15; i++) { int x = g.i(0, 63), y = g.i(1, 46); Col k = hex(g.chance(.6f) ? 0xd83450 : 0xf0728a); q->set(x, y, k); q->set(x + 1, y, shade(k, -.2f)); q->set(x, y + 1, shade(k, -.35f)); q->set(x + 1, y + 1, shade(k, -.5f)); } break; }
    case B_WOODW: wPlanksV(sd, 0x8a6040, s); gPlanks(tp, 0x74503a, s, 4); break; case B_STONEW: wBrick(sd, 0x857d78, s, 16, 8, 0x4a4442); gTiles(tp, 0x78706c, s, 16, 12); break;
    case B_BRICKW: wBrick(sd, 0x9c5a42, s, 8, 4, 0x5a443a); gTiles(tp, 0x8a5240, s, 8, 6); break; case B_PLASTERW: wPlaster(sd, 0xd4c4a0, 0x5a3e2a, s); gPlanks(tp, 0x5a3e2a, s, 6); break;
    case B_DARKBRICK: wBrick(sd, 0x4c4652, s, 16, 8, 0x24202a); gTiles(tp, 0x423e48, s, 16, 12); break; case B_ICEBRICK: wBrick(sd, 0x94c4dc, s, 16, 8, 0xe0f4fc, .5f); gTiles(tp, 0xa4d0e4, s, 16, 12, .15f, false, 0xe0f4fc); break;
    case B_OBSBRICK: wBrick(sd, 0x342c40, s, 16, 8, 0x14101a); glowPix(sd, 0xa060e0, s, 6, 120); gTiles(tp, 0x2c2636, s, 16, 12); break; case B_CRYBRICK: wBrick(sd, 0x7a62b8, s, 16, 8, 0xd0b8ff, .6f); glowPix(sd, 0xd0b0ff, s, 14, 140); gTiles(tp, 0x8068c0, s, 16, 12, .2f, false, 0xd0b8ff); break;
    case B_BONEW: wBrick(sd, 0xcabb98, s, 8, 12, 0x6a5e48, .7f); gTiles(tp, 0xb8a888, s, 8, 12); break;
    case B_LOGW: { Ramp r = ramp(0x7a5636, .8f); for (int y = 0; y < 48; y++) for (int x = 0; x < 64; x++) { int f = y % 6; float v = f == 0 ? .8f : f == 1 ? .95f : f == 5 ? .02f : f == 4 ? .25f : .55f; v += (pn(x * .3f, y / 6 * 7.f + f * .4f, 64, 999, s) - .5f) * .3f; sd.set(x, y, pickR(r, clampf(v), x, y, .3f)); } gPlanks(tp, 0x74503a, s, 6); break; }
    case B_HEDGE: { gGrass(sd, 0x47602e, s, 1.1f, 260); gGrass(tp, 0x5a7838, s, .9f, 200); break; }
    case B_CASTLE: wBrick(sd, 0x5e5a68, s, 16, 12, 0x2e2a36, .8f, .35f); gTiles(tp, 0x54505e, s, 16, 12); break; case B_GOLDW: wBrick(sd, 0xd0a040, s, 16, 8, 0x7a5418, .8f); gTiles(tp, 0xd8a848, s, 16, 12); break;
    case B_WHITEW: wBrick(sd, 0xb4ac9e, s, 16, 12, 0x6c645a, .7f, .3f); gTiles(tp, 0xa8a092, s, 16, 12, .25f); break;
    default: wRock(sd, 0x746860, s); wTop(tp, 0x6e625a, s); }
}
Tx detail(int m) {
    Tx t(64, 64, Col(128, 128, 128)); u32 s = 5000 + m * 13; auto G = [&](int x, int y, float v) { int k = clampT((int)(v * 255), 0, 255); t.set(x, y, Col(k, k, k)); };
    for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) { float n = pfb(x, y, 64, 64, 12, s), v = .5f; switch (m) {
        case MT_PLANK: { int a = x / 5, f = x % 5; v = .44f + .14f * hash01(a, y / 32, s) + (pn(f + a * 9, y * .16f + a * 3, 999, 999, s) - .5f) * .16f; if (f == 0) v = .28f; break; }
        case MT_BARK: { float w = x + std::sin(y * TAU / 32) * 1.5f; int f = imod((int)std::floor(w), 5); v = .40f + .22f * pn(w * .8f, y * .12f, 51, 8, s); if (f == 0) v = .26f; break; }
        case MT_BRICK: { int r = y / 5, xx = x + (r & 1) * 5, f = xx % 10, g = y % 5; v = .42f + .18f * hash01((xx / 10) % 7, r, s) + (hash01(x, y, s) - .5f) * .06f; if (f == 0 || g == 4) v = .28f; else if (g == 0) v += .09f; break; }
        case MT_COBBLE: { float d1, d2; u32 id; pworley(x / 8.f, y / 8.f, 8, 8, s, d1, d2, id); v = .36f + .26f * ((id >> 9 & 255) / 255.f); if (d2 - d1 < .13f) v = .24f; break; }
        case MT_SHINGLE: { int r = y / 5, xx = x + (r % 3) * 2, f = xx % 6, g = y % 5; v = .40f + .2f * hash01((xx / 6) % 11, r, s); if (g == 4) v = .22f; else if (f == 0) v = .28f; else if (g == 0) v += .08f; break; }
        case MT_THATCH: v = .42f + .24f * pn(x * .9f, y * .16f, 58, 10, s); if (y % 16 > 13) v -= .16f; break;
        case MT_PLASTER: v = .46f + n * .09f; break; case MT_CLOTH: v = .47f + ((x + y) & 1) * .03f + (n - .5f) * .08f; break; case MT_METAL: v = .47f + (pn(x * .1f, y * .9f, 6, 58, s) - .5f) * .14f; break;
        case MT_LOG: { int f = y % 6; v = f == 0 ? .58f : f == 5 ? .24f : f == 4 ? .38f : .5f; v += (pn(x * .25f, y / 6 * 3.f, 16, 99, s) - .5f) * .12f; break; }
        case MT_FUR: v = .42f + .20f * pn(x * .9f + y * .2f, y * .28f, 58, 18, s); break; case MT_SCALE: { int r = y / 4, xx = x + (r & 1) * 3, f = xx % 6, g = y % 4; float d = std::fabs(f - 2.5f) + g * .9f; v = d > 3.4f ? .3f : .56f - g * .04f; break; }
        case MT_BONE: v = .46f + n * .12f - (hash01(x, y, s) > .95f ? .14f : 0); break; case MT_ROCK: { float d1, d2; u32 id; pworley(x / 10.7f, y / 10.7f, 6, 6, s, d1, d2, id); v = .38f + .16f * ((id >> 7 & 255) / 255.f) + n * .14f; if (d2 - d1 < .05f) v -= .12f; break; }
        case MT_MOSS: v = .36f + n * .30f; break; case MT_ROOFTILE: { int r = y / 6, f = x % 6, g = y % 6; v = .40f + .16f * hash01(x / 6, r, s); if (f == 0) v -= .13f; else if (f == 2) v += .10f; if (g == 5) v = .24f; break; }
        case MT_HAY: v = .38f + .28f * pn(x * .5f + y * .3f, y * .9f, 99, 58, s); break; case MT_WICKER: v = ((x / 3 + y / 3) & 1) ? .54f : .38f; if (x % 3 == 0 || y % 3 == 0) v -= .1f; break; case MT_LEAF: v = .38f + n * .28f; break;
        case MT_RUNE: v = .44f + n * .1f; break; case MT_SOFT: v = .47f + n * .06f; break; } G(x, y, v); }
    return t;
}
struct Cards {
    Tx t{ 256, 256 }; int ox = 0, oy = 0; void at(int i) { ox = (i % 16) * 16; oy = (i / 16) * 16; }
    void px(int x, int y, float v, bool acc = false) { if (x < 0 || y < 0 || x > 15 || y > 15) return; int k = clampT((int)(v * 255), 0, 255); t.p[(oy + y) * 256 + ox + x] = Col(k, acc ? 255 : 0, 0, 255); }
    void line(float x0, float y0, float x1, float y1, float v0, float v1, bool acc = false) { int n = (int)std::ceil(std::max(std::fabs(x1 - x0), std::fabs(y1 - y0))) + 1; for (int i = 0; i <= n; i++) { float k = i / (float)n; px((int)std::lround(lerpf(x0, x1, k)), (int)std::lround(lerpf(y0, y1, k)), lerpf(v0, v1, k), acc); } }
};
void cards(Cards& c) {
    Rng g(77);
    for (int i = 0; i < 6; i++) { c.at(CD_GRASS0 + i); int n = 4 + i % 3 * 2; for (int k = 0; k < n; k++) { float bx = 3 + (k + .5f) * 10 / n + g.f(-.6f, .6f), h = g.f(4, 9), le = (bx - 8) * .35f + g.f(-1.4f, 1.4f); float v = g.f(.36f, .52f); c.line(bx, 15, bx + le * .4f, 15 - h * .6f, v * .72f, v * .95f); c.line(bx + le * .4f, 15 - h * .6f, bx + le, 15 - h, v * .95f, v * 1.22f); } }
    for (int i = 0; i < 4; i++) { c.at(CD_TALL0 + i); int n = 6; for (int k = 0; k < n; k++) { float bx = 3 + (k + .5f) * 10 / n + g.f(-.6f, .6f), h = g.f(9, 15), le = (bx - 8) * .5f + g.f(-2, 2); float v = g.f(.36f, .5f); c.line(bx, 15, bx + le * .3f, 15 - h * .6f, v * .65f, v * .9f); c.line(bx + le * .3f, 15 - h * .6f, bx + le, 15 - h, v * .9f, v * 1.25f); } }
    for (int i = 0; i < 2; i++) { c.at(CD_WHEAT0 + i); for (int k = 0; k < 5; k++) { float bx = 2.5f + k * 2.7f, h = g.f(10, 14), le = g.f(-1.2f, 1.2f); c.line(bx, 15, bx + le, 15 - h, .34f, .46f); int hx = (int)std::lround(bx + le), hy = (int)(15 - h); for (int q = 0; q < 4; q++) { c.px(hx, hy + q, .62f - q * .04f); if (q % 2 == 0) { c.px(hx - 1, hy + q, .52f); c.px(hx + 1, hy + q + 1, .48f); } } } }
    for (int i = 0; i < 2; i++) { c.at(CD_TWIG0 + i); for (int k = 0; k < 3; k++) { float bx = 6 + k * 2.f, h = g.f(6, 11), le = g.f(-4, 4); c.line(bx, 15, bx + le * .5f, 15 - h * .6f, .3f, .42f); c.line(bx + le * .5f, 15 - h * .6f, bx + le, 15 - h, .42f, .5f); c.line(bx + le * .5f, 15 - h * .6f, bx + le * .5f + g.f(-3, 3), 15 - h * .8f, .4f, .45f); } }
    for (int i = 0; i < 2; i++) { c.at(CD_FERN0 + i); for (int k = -2; k <= 2; k++) { float ex = 8 + k * 3.2f, ey = 5 + std::abs(k) * 2.4f; for (int q = 0; q <= 10; q++) { float u = q / 10.f, x = lerpf(8, ex, u), y = lerpf(15, ey, std::sqrt(u)); c.px((int)std::lround(x), (int)std::lround(y), .36f + u * .18f); if (q > 2 && q % 2) { c.px((int)std::lround(x) - 1, (int)std::lround(y) + 1, .34f + u * .1f); c.px((int)std::lround(x) + 1, (int)std::lround(y) + 1, .42f + u * .12f); } } } }
    auto stem = [&](float x, float h, float le) { c.line(x, 15, x + le, 15 - h, .32f, .46f); return V2(x + le, 15 - h); };
    c.at(16); for (int k = 0; k < 3; k++) { V2 p = stem(3.5f + k * 4, g.f(5, 9), g.f(-1, 1)); int X = (int)std::lround(p.x), Y = (int)std::lround(p.y); c.px(X - 1, Y, .52f, true); c.px(X + 1, Y, .5f, true); c.px(X, Y - 1, .56f, true); c.px(X, Y + 1, .46f, true); c.px(X, Y, .72f, true); }
    c.at(17); for (int k = 0; k < 2; k++) { V2 p = stem(5.f + k * 5, g.f(6, 10), g.f(-1, 1)); int X = (int)std::lround(p.x), Y = (int)std::lround(p.y); for (int y = -2; y <= 0; y++) for (int x = -1; x <= 1; x++) c.px(X + x, Y + y, .42f + (y == -2) * .16f - (x == 1) * .06f, true); }
    c.at(18); { V2 p = stem(8, 11, 1.5f); for (int k = 0; k < 4; k++) { int X = (int)std::lround(p.x) + ((k & 1) ? 1 : -1), Y = (int)p.y + k * 2; c.px(X, Y, .55f, true); c.px(X, Y + 1, .46f, true); c.px(X + ((k & 1) ? 1 : -1), Y + 1, .42f, true); } }
    c.at(19); for (int k = 0; k < 2; k++) { V2 p = stem(5.f + k * 6, g.f(7, 10), 0); int X = (int)p.x, Y = (int)p.y; c.px(X, Y, .5f, true); c.px(X - 1, Y - 1, .5f, true); c.px(X + 1, Y - 1, .44f, true); c.px(X, Y - 1, .54f, true); c.px(X - 1, Y - 2, .6f, true); c.px(X + 1, Y - 2, .52f, true); }
    c.at(20); for (int k = 0; k < 4; k++) { V2 p = stem(2.5f + k * 3.6f, g.f(7, 12), g.f(-1, 1)); for (int q = 0; q < 5; q++) { c.px((int)std::lround(p.x), (int)p.y + q, .58f - q * .05f, true); if (q % 2) c.px((int)std::lround(p.x) + ((k & 1) ? 1 : -1), (int)p.y + q, .48f, true); } }
    c.at(21); for (int k = 0; k < 9; k++) { int X = g.i(2, 13), Y = g.i(8, 13); c.line(X, 15, X, Y, .32f, .42f); c.px(X, Y, .62f, true); }
    c.at(CD_REED); for (int k = 0; k < 4; k++) { V2 p = stem(3.f + k * 3.2f, g.f(9, 14), g.f(-1.5f, 1.5f)); if (k % 2 == 0) for (int q = 0; q < 4; q++) c.px((int)std::lround(p.x), (int)p.y + q, .46f, true); }
    c.at(CD_CLOVER); for (int k = 0; k < 8; k++) { int X = g.i(1, 14), Y = g.i(12, 15); c.px(X, Y, .5f); c.px(X + 1, Y, .42f); c.px(X, Y - 1, .56f); }
    c.at(CD_SHROOM); for (int k = 0; k < 3; k++) { int X = 3 + k * 5, h = g.i(2, 4), Y = 15 - h; for (int q = Y; q <= 15; q++) c.px(X, q, .85f); for (int x = -2; x <= 2; x++) { c.px(X + x, Y, .44f, true); if (std::abs(x) < 2) c.px(X + x, Y - 1, .56f, true); } c.px(X, Y - 1, .85f); }
    c.at(CD_GLOWSHROOM); for (int k = 0; k < 4; k++) { int X = 2 + k * 4, h = g.i(3, 8), Y = 15 - h; for (int q = Y; q <= 15; q++) c.px(X, q, .35f, true); for (int x = -1; x <= 1; x++) c.px(X + x, Y, .62f, true); c.px(X, Y - 1, .8f, true); }
    c.at(CD_BONES); { c.line(3, 13, 9, 14, .6f, .5f); c.px(2, 12, .62f); c.px(10, 13, .56f); for (int y = 10; y <= 13; y++) for (int x = 10; x <= 13; x++) if (!((y == 10 || y == 13) && (x == 10 || x == 13))) c.px(x, y, .62f - (y - 10) * .05f); c.px(11, 12, .15f); c.px(13, 12, .15f); }
    c.at(CD_PEBBLE); for (int k = 0; k < 4; k++) { int X = g.i(2, 12), Y = g.i(12, 15); c.px(X, Y, .4f); c.px(X + 1, Y, .34f); c.px(X, Y - 1, .56f); c.px(X + 1, Y - 1, .5f); }
    c.at(CD_THISTLE); for (int k = 0; k < 3; k++) { V2 p = stem(4.f + k * 4, g.f(6, 11), g.f(-1, 1)); int X = (int)std::lround(p.x), Y = (int)p.y; for (int x = -1; x <= 1; x++) { c.px(X + x, Y - 1, .56f, true); c.px(X + x, Y, .44f, true); } c.px(X - 1, Y - 2, .6f, true); c.px(X + 1, Y - 2, .6f, true); }
    c.at(CD_SPROUT); { c.line(8, 15, 8, 10, .36f, .48f); c.px(7, 10, .52f); c.px(6, 9, .56f); c.px(9, 9, .56f); c.px(10, 8, .6f); c.px(7, 9, .5f); c.px(9, 10, .46f); }
    c.at(CD_CRYSTALS); for (int k = 0; k < 4; k++) { float bx = 3.5f + k * 3, h = g.f(5, 12), le = (bx - 8) * .4f; c.line(bx, 15, bx + le, 15 - h, .4f, .75f, true); c.line(bx + 1, 15, bx + le + .4f, 16 - h, .3f, .55f, true); c.line(bx - 1, 15, bx + le - .4f, 17 - h, .5f, .85f, true); }
    c.at(CD_EMBERWEED); for (int k = 0; k < 4; k++) { V2 p = stem(3.f + k * 3.4f, g.f(5, 11), g.f(-2, 2)); c.px((int)std::lround(p.x), (int)p.y, .8f, true); c.px((int)std::lround(p.x), (int)p.y + 1, .6f, true); }
    auto clump = [&](int n, float r, int lw, int lh, float lo, float hi) { for (int i = 0; i < n; i++) { V2 p = g.inCircle() * r; int X = (int)std::lround(8 + p.x), Y = (int)std::lround(8 + p.y); float v = lerpf(hi, lo, clampf((p.y + p.x * .35f) / r * .5f + .5f)) + g.f(-.05f, .05f); for (int y = 0; y < lh; y++) for (int x = 0; x < lw; x++) { if ((x == 0 || x == lw - 1) && (y == 0 || y == lh - 1) && lw > 2) continue; c.px(X + x - lw / 2, Y + y - lh / 2, v - y * .05f); } } };
    for (int i = 0; i < 4; i++) { c.at(CD_LEAF0 + i); clump(34, 6.4f, 3, 2, .34f, .60f); }
    for (int i = 0; i < 4; i++) { c.at(CD_PINE0 + i); for (int k = 0; k < 13; k++) { float a = lerpf(-1.25f, 1.25f, k / 12.f) + g.f(-.06f, .06f), L = g.f(8, 13); float x1 = 8 + std::sin(a) * L * .72f, y1 = 2 + std::cos(a) * L; c.line(8 + std::sin(a) * 1.5f, 2.5f, x1, y1, .52f + g.f(-.06f, .06f), .34f + g.f(-.05f, .08f)); } for (int k = 0; k < 6; k++) c.px(g.i(5, 11), g.i(2, 6), .62f); }
    for (int i = 0; i < 2; i++) { c.at(CD_MAPLE0 + i); clump(26, 6.2f, 3, 3, .36f, .62f); for (int k = 0; k < 10; k++) { V2 p = g.inCircle() * 7; c.px((int)(8 + p.x), (int)(8 + p.y), .66f); } }
    for (int i = 0; i < 2; i++) { c.at(CD_WILLOW0 + i); for (int k = 0; k < 7; k++) { float x = 1.5f + k * 2.1f, L = g.f(9, 16); for (int y = 0; y < L; y++) { float v = .54f - y * .012f + g.f(-.05f, .05f); int X = (int)std::lround(x + std::sin(y * .5f + k) * .7f); c.px(X, y, v); if (y % 2 == 0) c.px(X + ((y / 2 + k) % 2 ? 1 : -1), y, v - .06f); } } }
    for (int i = 0; i < 2; i++) { c.at(CD_PALM0 + i); for (int q = 0; q < 16; q++) { int w = q < 12 ? 3 - q / 5 : 1; c.px(q, 7, .52f); for (int k = 1; k <= w + 1; k++) { if ((q + k) % 2 == 0) { c.px(q, 7 - k, .58f); c.px(q, 7 + k, .42f); } } } }
    for (int i = 0; i < 2; i++) { c.at(CD_BIGLEAF0 + i); clump(14, 5.6f, 5, 4, .34f, .58f); }
    c.at(CD_WEB); for (int k = 0; k < 7; k++) { float a = k * PIF / 12; c.line(0, 0, std::cos(a) * 15, std::sin(a) * 15, .6f, .5f); } for (int r = 4; r < 15; r += 4) for (int k = 0; k < 6; k++) { float a = k * PIF / 12, b = (k + 1) * PIF / 12; c.line(std::cos(a) * r, std::sin(a) * r, std::cos(b) * r, std::sin(b) * r, .5f, .5f); }
    c.at(CD_VINE); for (int k = 0; k < 4; k++) { float x = 2.f + k * 4; int L = g.i(8, 15); for (int y = 0; y < L; y++) { int X = (int)std::lround(x + std::sin(y * .6f + k)); c.px(X, y, .4f); if (y % 3 == 1) { c.px(X + 1, y, .54f); c.px(X + 1, y + 1, .46f); } if (y % 3 == 2) c.px(X - 1, y, .5f); } }
    c.at(CD_MOSS); for (int k = 0; k < 14; k++) { int L = g.i(3, 13); for (int y = 0; y < L; y++) c.px(k + 1, y, .5f - y * .016f + g.f(-.05f, .05f)); }
    for (int i = 0; i < 4; i++) { c.at(CD_FLAME0 + i); for (int y = 0; y < 16; y++) { float u = 1 - y / 15.f; float w = std::sin(std::pow(1 - u, .7f) * PIF * .62f) * 5.2f * (1 - u * .55f); float cx = 7.5f + std::sin(u * 5 + i * 1.6f) * 1.8f * u; for (int x = 0; x < 16; x++) { float d = std::fabs(x - cx); if (d < w) c.px(x, y, clampf(.98f - d / std::max(w, .5f) * .42f - u * .32f, .2f, 1.f)); } } }
    c.at(CD_WISP); for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { float d = std::hypot(x - 7.5f, y - 7.5f); if (d < 5.5f) c.px(x, y, 1 - d / 9); }
}
#include "tex_mapa.inl"
#include "tex_minas.inl"
#include "tex_masm.inl"
} // anon

Col minas::corBio(int b) { return mAvg[b & 31]; } Col groundColor(int g) { return gAvg[g & 63]; } Col blockColor(int b) { return bAvg[b & 31]; }
bool grassy(int g) { return (g >= G_GRASS && g <= G_GRASS_ASTRAL) || g == G_GRASS_CEU || g == G_GRASS_RUBRO; }
void buildTextures() {
    static_assert(minas::LAD_PAREDE + minas::BI_TOTAL * 2 <= masm2::PELE_CHAO, "ladrilhos"); int n = masm2::PELE_FIM; vector<u8> d((size_t)64 * 48 * 4 * n, 255); auto put = [&](int l, const Tx& t) { memcpy(&d[(size_t)l * 64 * 48 * 4], t.p.data(), 64 * 48 * 4); };
    vector<float> rk(64); for (int i = 0; i < G_COUNT; i++) { Tx t(64, 48, Col(0, 0, 0)); ground(i, t); put(i, t); gAvg[i] = avg(t); rk[i] = (float)i; } for (int i = V_TRIGO; i < 64; i++) { Tx t(64, 48, Col(0, 0, 0)); chaoMapa(i, t); put(i, t); gAvg[i] = avg(t); rk[i] = rankMapa(i); } rk[G_WETFARM] = (float)G_FARM; rk[G_ICE] = 12.5f; rk[G_ASH] = 21; rk[G_GRAVEL] = 14.5f; rk[G_BONE] = 18.5f; ladrilhosBio(rk, put); ladrilhosMasm(put); gfx::setRanks(rk);
    for (int b = 1; b < B_COUNT; b++) { Tx s(64, 48, Col(0, 0, 0)), t(64, 48, Col(0, 0, 0)); block(b, s, t); put(64 + b * 2, s); put(65 + b * 2, t); bAvg[b] = avg(s); }
    gfx::setTileTex(64, 48, n, d);
    vector<u8> m((size_t)64 * 64 * 4 * MT_COUNT); for (int i = 0; i < MT_COUNT; i++) { Tx t = detail(i); memcpy(&m[(size_t)i * 64 * 64 * 4], t.p.data(), 64 * 64 * 4); } gfx::setMaterialTex(64, MT_COUNT, m);
    Cards c; cards(c); cardsMapa(c); vector<u8> k(256 * 256 * 4); memcpy(k.data(), c.t.p.data(), k.size()); gfx::setCardTex(256, k);
}
