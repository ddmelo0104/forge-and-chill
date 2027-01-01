#include "mapa.h"
#include "world.h"

Layer* L0 = nullptr;
bool objSmall(int o); // definido em objs.cpp: objeto rasteiro (nao impede grama)
float blockH(int b, int data) { if (!b) return 0; if (naturalBlock(b)) return 2.f + data * .5f; if (b == B_HEDGE || b == B_SEBE) return 1.1f; return data >= 0xA0 && data < 0xC0 ? 1.75f + (data - 0xA0) * .25f : 1.75f; } // muralhas das cidades guardam a altura extra na celula
float groundY(const Layer& l, int x, int z) { if (!l.in(x, z)) return 0; u32 i = l.idx(x, z); int g = l.gnd[i]; float y = l.lvl[i]; if (g == G_DEEPBED) return y - 1.15f; if (g >= G_BED && g <= G_LAVABED) return y - .5f; return y; }
float columnY(const Layer& l, int x, int z) { if (!l.in(x, z)) return 0; u32 i = l.idx(x, z); return l.blk[i] ? l.lvl[i] + blockH(l.blk[i], l.data[i]) : groundY(l, x, z); }
float waterY(const Layer& l, int x, int z) { return l.L(x, z) - .2f; }
void Layer::touch(int x, int z, int r) { cellsDirty = true; mark(x, z); mark(x - r, z - r); mark(x + r, z + r); mark(x - r, z + r); mark(x + r, z - r); for (int cz = std::max(0, (z - r) / CH); cz <= std::min(chh - 1, (z + r) / CH); cz++) for (int cx = std::max(0, (x - r) / CH); cx <= std::min(cw - 1, (x + r) / CH); cx++) dirty[cz * cw + cx] = 1; }
void Layer::freeMeshes() { for (auto& m : mesh) gfx::freeChunk(m); std::fill(dirty.begin(), dirty.end(), 1); }
const char* regionName(int r) { static const char* n[] = { "Vale das Brasas", "Bosque Murmurante", "Brejo dos Enforcados", "Costa Cinzenta", "Ermos de Osso", "Serra Gélida", "Terras de Cinza", "Véu de Cristal", "Reino Oco", "Mar sem Nome", "O Breu", "O Abismo", "Karak Fundo", "Mata dos Gigantes", "Ilhas Partidas", "Jardim Carmesim" }; return r >= 0 && r < R_COUNT ? n[r] : "???"; }

static const int DX[4] = { 0, 1, 0, -1 }, DZ[4] = { -1, 0, 1, 0 };
static V2 jit(const Layer& l, int cx, int cz) {
    for (int j = -1; j <= 0; j++) for (int i = -1; i <= 0; i++) { if (!l.in(cx + i, cz + j)) return { 0, 0 }; u32 k = l.idx(cx + i, cz + j); if (l.blk[k] >= B_NATURAL_END || l.gnd[k] >= G_WOOD) return { 0, 0 }; }
    u32 h = hash2(cx, cz, 71); return { ((h & 255) / 255.f - .5f) * .30f, ((h >> 8 & 255) / 255.f - .5f) * .30f };
}
static int regionRock(int r) { static const int k[] = { B_ROCK, B_MOSS, B_MUD, B_TIDE, B_SAND, B_ICE, B_BASALT, B_CRYSTAL, B_CRYPT, B_TIDE, B_SLATE, B_SLATE, B_DWARF, B_MOSS, B_CEU, B_RUBRO }; return k[clampT(r, 0, (int)R_COUNT - 1)]; }
namespace {
struct Pt { float x, z; int side; };
struct Builder {
    Layer& l; vector<TVtx> t; vector<GrassInst> gi; vector<WVtx> w; explicit Builder(Layer& a) : l(a) {}
    void V(V3 p, V3 n, int kind, int mat, int mat2, float dark, int hc, float u, float v, int cx, int cz) { TVtx q; q.x = p.x; q.y = p.y; q.z = p.z; q.nx = (i8)(n.x * 127); q.ny = (i8)(n.y * 127); q.nz = (i8)(n.z * 127); q.kind = (u8)kind; q.mat = (u8)mat; q.mat2 = (u8)mat2; q.dark = (u8)(clampf(dark) * 255); q.var = (u8)hc; q.u = u; q.v = v; q.cx = (i16)cx; q.cz = (i16)cz; t.push_back(q); }
    void outline(vector<Pt>& o, int x, int z, int open, float r, bool mid) {
        o.clear(); V2 c[4]; int qx[4] = { x, x + 1, x + 1, x }, qz[4] = { z, z, z + 1, z + 1 }; for (int i = 0; i < 4; i++) { V2 j = jit(l, qx[i], qz[i]); c[i] = V2(qx[i] + j.x, qz[i] + j.y); }
        for (int i = 0; i < 4; i++) { int prev = (i + 3) % 4; bool a = open >> prev & 1, b = open >> i & 1; V2 P = c[i], A = c[prev], B = c[(i + 1) % 4];
            if (a && b && r > 0) { V2 da = norm(A - P), db = norm(B - P); V2 p0 = P + da * r, p1 = P + (da + db) * (r * .30f), p2 = P + db * r; o.push_back({ p0.x, p0.y, prev }); o.push_back({ p1.x, p1.y, i }); o.push_back({ p2.x, p2.y, i }); }
            else o.push_back({ P.x, P.y, i });
            if (b && mid) { V2 m = (P + B) * .5f; int ex = std::min(qx[i], qx[(i + 1) % 4]), ez = std::min(qz[i], qz[(i + 1) % 4]); float k = (hash01(ex * 2 + (i & 1), ez, 9) - .5f) * .20f; if (len(jit(l, qx[i], qz[i])) > 0) m = (i & 1) ? m + V2(k, 0) : m + V2(0, k); o.push_back({ m.x, m.y, i }); } }
    }
    vector<Pt> o;
    void open(int x, int z) {
        u32 i = l.idx(x, z); int g = l.gnd[i]; if (g == G_VOID) return; float y = groundY(l, x, z); bool liq = isLiquid(g), hard = g >= G_WOOD, ponte = suspensa(l, x, z); int op = 0; float ny[4]; int ng[4]; int rock = regionRock(l.reg(x, z));
        for (int d = 0; d < 4; d++) { int X = x + DX[d], Z = z + DZ[d]; ny[d] = y; ng[d] = g; if (!l.in(X, Z)) continue; if (l.b(X, Z)) continue; ny[d] = groundY(l, X, Z); ng[d] = l.g(X, Z); if (ng[d] == G_VOID) ny[d] = l.kind == LK_INTERIOR ? y : ponte ? y - .34f : l.kind == LK_SURFACE ? NUVEM - 1.4f : y - 3; else if (!ponte && suspensa(l, X, Z)) ny[d] = NUVEM - 1.4f; if (ny[d] < y - .05f) op |= 1 << d; }
        outline(o, x, z, op, liq || hard ? 0.f : .34f, !hard && op); V2 c(0, 0); for (auto& p : o) c = c + V2(p.x, p.z); c = c * (1.f / o.size()); V3 up(0, 1, 0); int n = (int)o.size(); const int gv = mapa::chaoVisto(l, x, z, g), tr = mapa::tintaReg(l, x, z); auto T3 = [&](V3 p) { int ix = 0; const float f = mapa::tinta(l, x, z, p.x, p.z, ix); V(p, up, TK_TOP, gv, ix, f, tr, 0, 0, x, z); };
        for (int k = 0; k < n; k++) { Pt a = o[k], b = o[(k + 1) % n]; T3({ c.x, y, c.y }); T3({ a.x, y, a.z }); T3({ b.x, y, b.z }); }
        if (!op) return;
        int cl = 64 + (ponte ? (int)B_WOODW : hard ? (int)B_STONEW : (g == G_SAND || g == G_BONE ? (int)B_SAND : g == G_SNOW || g == G_ICE ? (int)B_ICE : (int)B_DIRT)) * 2; if (!ponte && !hard) if (const int pa = mapa::parede(l, x, z)) cl = 64 + pa * 2;
        for (int k = 0; k < n; k++) { Pt a = o[k], b = o[(k + 1) % n]; int s = a.side; if (!(op >> s & 1)) continue; float yl = ny[s]; if (y - yl > 1.6f && !hard) cl = 64 + rock * 2; V3 d(b.x - a.x, 0, b.z - a.z); float L = len(d); if (L < 1e-4f) continue; V3 nn(d.z / L, 0, -d.x / L); float u0 = (a.x + a.z) * 16, u1 = (b.x + b.z) * 16, hv = (y - yl) * 12;
            auto Q = [&](Pt p, float yy, float u, float v) { V({ p.x, yy, p.z }, nn, TK_SIDE, g, cl, 0, 0, u, v, x, z); }; Q(a, yl, u0, hv); Q(b, yl, u1, hv); Q(b, y, u1, 0); Q(a, yl, u0, hv); Q(b, y, u1, 0); Q(a, y, u0, 0); }
        if (!liq && !hard) for (int k = 0; k < 4; k++) { int p = (k + 3) % 4; if ((op >> k & 1) && (op >> p & 1)) { float yl = std::max(ny[k], ny[p]); int gg = ny[k] > ny[p] ? ng[k] : ng[p]; if (l.kind == LK_SURFACE && yl < NUVEM - 1) continue; float x0 = (k == 1 || k == 2) ? x + .5f : (float)x, z0 = (k >= 2) ? z + .5f : (float)z; V3 q[4] = { { x0,yl,z0 },{ x0 + .5f,yl,z0 },{ x0 + .5f,yl,z0 + .5f },{ x0,yl,z0 + .5f } }; for (int m : { 0,1,2,0,2,3 }) V(q[m], up, TK_TOP, gg, 0, 0, 0, 0, 0, x, z); } }
    }
    float cornerDark(int cx, int cz) { if (l.kind == LK_SURFACE) return 0; for (int j = -1; j <= 0; j++) for (int i = -1; i <= 0; i++) if (!l.b(cx + i, cz + j)) return .18f; for (int j = -2; j <= 1; j++) for (int i = -2; i <= 1; i++) if (!l.b(cx + i, cz + j)) return .78f; return 1; }
    void solid(int x, int z) {
        u32 i = l.idx(x, z); int b = l.blk[i]; float H = blockH(b, l.data[i]), y0 = l.lvl[i], y1 = y0 + H; bool nat = naturalBlock(b); int op = 0; bool nearO = false; float nb[4]; bool draw[4];
        for (int d = 0; d < 4; d++) { int X = x + DX[d], Z = z + DZ[d]; bool in = l.in(X, Z); int k = in ? l.blk[l.idx(X, Z)] : B_BEDROCK; nb[d] = !in ? y0 : (k ? (float)l.L(X, Z) : groundY(l, X, Z)); draw[d] = false; if (!k) { op |= 1 << d; draw[d] = true; } else if (columnY(l, X, Z) < y1 - .03f || naturalBlock(k) != nat) { draw[d] = true; nb[d] = std::min(nb[d], (float)y0); } }
        { for (int j = -4; j <= 4 && !nearO; j++) for (int k = -4; k <= 4; k++) if (l.in(x + k, z + j) && !l.blk[l.idx(x + k, z + j)] && (nat || l.gnd[l.idx(x + k, z + j)] >= G_WOOD)) { nearO = true; break; } if (nearO) for (int d = 0; d < 4; d++) draw[d] = true; }
        int hc = nearO ? clampT((int)std::lround(H * 24), 1, 255) : 0, side = 64 + b * 2, top = 65 + b * 2; if (l.kind == LK_SURFACE && nat) { int gr = l.gnd[i]; (void)gr; }
        outline(o, x, z, op, nat ? .36f : 0.f, nat && op); int n = (int)o.size(); float bev = nat ? .20f : 0.f, rb = 1 - bev / H; V3 up(0, 1, 0); static vector<V2> in; in.resize(n); V2 c(0, 0); float dk[4] = { cornerDark(x, z), cornerDark(x + 1, z), cornerDark(x + 1, z + 1), cornerDark(x, z + 1) };
        auto dark = [&](float px, float pz) { float u = clampf(px - x), v = clampf(pz - z); return lerpf(lerpf(dk[0], dk[1], u), lerpf(dk[3], dk[2], u), v); };
        for (int k = 0; k < n; k++) { V2 q(o[k].x, o[k].z); if (nat) { float u = q.x - x, v = q.y - z; if ((op & 1) && v < .36f) q.y += .15f; if ((op & 4) && v > .64f) q.y -= .15f; if ((op & 8) && u < .36f) q.x += .15f; if ((op & 2) && u > .64f) q.x -= .15f; } in[k] = q; c = c + q; } c = c * (1.f / n);
        for (int k = 0; k < n; k++) { V2 a = in[k], d = in[(k + 1) % n]; V({ c.x, y1, c.y }, up, TK_WTOP, top, 0, dark(c.x, c.y), hc, 0, 1, x, z); V({ a.x, y1, a.y }, up, TK_WTOP, top, 0, dark(a.x, a.y), hc, 0, 1, x, z); V({ d.x, y1, d.y }, up, TK_WTOP, top, 0, dark(d.x, d.y), hc, 0, 1, x, z); }
        for (int k = 0; k < n; k++) { Pt a = o[k], e = o[(k + 1) % n]; int s = a.side; if (!draw[s]) continue; V3 d(e.x - a.x, 0, e.z - a.z); float L = len(d); if (L < 1e-4f) continue; V3 nn(d.z / L, 0, -d.x / L); bool isO = op >> s & 1; float yb = nb[s], ym = y0 + H * rb, u0 = (a.x + a.z) * 16, u1 = (e.x + e.z) * 16; float dd = isO ? 0.f : (l.kind == LK_SURFACE ? .0f : .8f);
            auto Q = [&](Pt p, float yy, float u, float rel) { V({ p.x, yy, p.z }, nn, TK_WSIDE, top, side, dd, hc, u, rel, x, z); }; Q(a, yb, u0, 0); Q(e, yb, u1, 0); Q(e, ym, u1, rb); Q(a, yb, u0, 0); Q(e, ym, u1, rb); Q(a, ym, u0, rb);
            if (nat) { V2 ia = in[k], ie = in[(k + 1) % n]; V3 bn = isO ? norm(nn + V3(0, .9f, 0)) : up; auto P = [&](float px, float pz, float yy, float rel, int kd) { V({ px, yy, pz }, bn, kd, top, side, isO ? .05f : dark(px, pz), hc, px * 16, rel, x, z); }; P(a.x, a.z, ym, rb, TK_WTOP); P(e.x, e.z, ym, rb, TK_WTOP); P(ie.x, ie.y, y1, 1, TK_WTOP); P(a.x, a.z, ym, rb, TK_WTOP); P(ie.x, ie.y, y1, 1, TK_WTOP); P(ia.x, ia.y, y1, 1, TK_WTOP); } }
        if (op) for (int k = 0; k < 4; k++) { int p = (k + 3) % 4; if ((op >> k & 1) && (op >> p & 1)) { int gg = l.g(x + DX[k], z + DZ[k]); float yl = std::max(nb[k], nb[p]); float x0 = (k == 1 || k == 2) ? x + .5f : (float)x, z0 = (k >= 2) ? z + .5f : (float)z; V3 q[4] = { { x0,yl,z0 },{ x0 + .5f,yl,z0 },{ x0 + .5f,yl,z0 + .5f },{ x0,yl,z0 + .5f } }; for (int m : { 0,1,2,0,2,3 }) V(q[m], up, TK_TOP, gg, 0, 0, 0, 0, 0, x, z); } }
    }
    int shoreAt(int cx, int cz) { for (int j = -1; j <= 0; j++) for (int i = -1; i <= 0; i++) if (!isLiquid(l.g(cx + i, cz + j)) || l.b(cx + i, cz + j)) return 255; for (int j = -2; j <= 1; j++) for (int i = -2; i <= 1; i++) if (!isLiquid(l.g(cx + i, cz + j)) || l.b(cx + i, cz + j)) return 110; return 0; }
    int margem(int cx, int cz) { for (int j = -1; j <= 0; j++) for (int i = -1; i <= 0; i++) if (!nuvem(l, cx + i, cz + j)) return 255; for (int j = -2; j <= 1; j++) for (int i = -2; i <= 1; i++) if (!nuvem(l, cx + i, cz + j)) return 120; return 0; }
    bool nuvens(int x, int z) { // mar de nuvens das Ilhas Partidas: passa tambem por baixo da beirada das ilhas e das pontes
        bool nv = false; for (int j = -1; j <= 1 && !nv; j++) for (int i = -1; i <= 1; i++) if (nuvem(l, x + i, z + j) || suspensa(l, x + i, z + j)) { nv = true; break; } if (!nv) return false; const float y = NUVEM - .3f; const int s[4] = { margem(x, z), margem(x + 1, z), margem(x + 1, z + 1), margem(x, z + 1) }; const V3 p[4] = { { (float)x,y,(float)z },{ x + 1.f,y,(float)z },{ x + 1.f,y,z + 1.f },{ (float)x,y,z + 1.f } }; const bool alt = (s[0] + s[2]) < (s[1] + s[3]); static const int A[6] = { 0,1,3,1,2,3 }, B[6] = { 0,1,2,0,2,3 };
        for (int k = 0; k < 6; k++) { const int m = alt ? A[k] : B[k]; WVtx v; v.x = p[m].x; v.y = p[m].y; v.z = p[m].z; v.fx = v.fz = 0; v.kind = 5; v.side = 0; v.shore = (u8)s[m]; v.pad = 0; w.push_back(v); } return nuvem(l, x, z) || suspensa(l, x, z); }
    void water(int x, int z) {
        if (l.kind == LK_SURFACE && nuvens(x, z)) return;
        int g = l.g(x, z); bool me = isLiquid(g) && !l.b(x, z); int wl = l.L(x, z), src = g, fx = x, fz = z;
        if (!me) { bool f = false; for (int j = -1; j <= 1 && !f; j++) for (int i = -1; i <= 1; i++) { int X = x + i, Z = z + j; if (l.in(X, Z) && isLiquid(l.g(X, Z)) && !l.b(X, Z) && l.L(X, Z) <= wl) { f = true; wl = l.L(X, Z); src = l.g(X, Z); fx = X; fz = Z; break; } } if (!f) return; }
        int rg = l.reg(fx, fz), kd = src == G_LAVABED ? 1 : src == G_SWAMPBED ? 2 : rg == R_CRISTAL ? 3 : rg == R_RUBRO ? 4 : 0; float y = wl - .2f; int fd = l.d(fx, fz); V2 fl(0, 0); if (fd > 0 && fd < 9) { float a = (fd - 1) * PIF / 4; fl = V2(std::cos(a), std::sin(a)); }
        int s[4] = { shoreAt(x, z), shoreAt(x + 1, z), shoreAt(x + 1, z + 1), shoreAt(x, z + 1) }; V3 p[4] = { { (float)x,y,(float)z },{ x + 1.f,y,(float)z },{ x + 1.f,y,z + 1.f },{ (float)x,y,z + 1.f } };
        auto tipo = [&](int X, int Z) { const int a = l.g(X, Z), r = l.reg(X, Z); return a == G_LAVABED ? 1 : a == G_SWAMPBED ? 2 : r == R_CRISTAL ? 3 : r == R_RUBRO ? 4 : 0; }; // a cor propria da agua (brejo, cristal, sangue) some aos poucos perto de agua de outra cor
        auto tom = [&](float vx, float vz) { if (kd < 2) return 255; static const int D8[8][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 }, { 1, 1 }, { -1, 1 }, { 1, -1 }, { -1, -1 } }; int ig = 0, n = 0; for (int R : { 3, 6, 10 }) for (auto& d : D8) { const int q = d[0] && d[1] ? R * 7 / 10 : R, X = (int)vx + d[0] * q, Z = (int)vz + d[1] * q; if (!l.in(X, Z) || !isLiquid(l.g(X, Z)) || l.b(X, Z)) continue; n++; ig += tipo(X, Z) == kd; } return n ? clampT((2 * ig - n) * 255 / n, 0, 255) : 255; }; const int tm[4] = { tom(p[0].x, p[0].z), tom(p[1].x, p[1].z), tom(p[2].x, p[2].z), tom(p[3].x, p[3].z) };
        auto W = [&](V3 q, int sd, int sh) { WVtx v; v.x = q.x; v.y = q.y; v.z = q.z; v.fx = fl.x; v.fz = fl.y; v.kind = (u8)kd; v.side = (u8)sd; v.shore = (u8)sh; v.pad = (u8)tm[(q.x > x + .5f ? (q.z > z + .5f ? 2 : 1) : (q.z > z + .5f ? 3 : 0))]; w.push_back(v); };
        bool alt = (s[0] + s[2]) < (s[1] + s[3]); if (alt) for (int m : { 0,1,3,1,2,3 }) W(p[m], 0, s[m]); else for (int m : { 0,1,2,0,2,3 }) W(p[m], 0, s[m]);
        if (me) for (int d = 0; d < 4; d++) { int X = x + DX[d], Z = z + DZ[d]; if (!l.in(X, Z) || l.b(X, Z)) continue; const bool nv = nuvem(l, X, Z); float ly = nv ? NUVEM - .8f : isLiquid(l.g(X, Z)) ? waterY(l, X, Z) : groundY(l, X, Z); if (ly > y - .4f || (l.g(X, Z) == G_VOID && !nv)) continue; V3 a = p[d], b = p[(d + 1) % 4], n((float)DX[d], 0, (float)DZ[d]); a += n * .07f; b += n * .07f; V3 a2(a.x, ly, a.z), b2(b.x, ly, b.z); for (V3 q : { a, b, b2, a, b2, a2 }) W(q, 1, 0); }
    }
    void G(float x, float y, float z, int idx, Col c, int mode, int w = 16, int h = 16) { GrassInst q; q.x = x; q.y = y; q.z = z; q.idx = (u8)idx; q.w = (u8)w; q.h = (u8)h; q.phase = (u8)(hash2((int)(x * 64), (int)(z * 64), 3) & 255); q.r = c.r; q.g = c.g; q.b = c.b; q.mode = (u8)mode; gi.push_back(q); }
    void scatter(int x, int z) {
        u32 i = l.idx(x, z); if (l.blk[i]) return; int ob = l.obj[i]; if (ob && !objSmall(ob) && !mapa::vazio(l, x, z)) return; int g = l.gnd[i], rg = l.flag[i] >> 4; if (g == G_VOID || g >= G_WOOD) return; if (mapa::mato(l, x, z, [&](float a, float y, float b, int id, Col c, int m, int w, int h) { G(a, y, b, id, c, m, w, h); })) return; float y = l.lvl[i]; u32 h = hash2(x, z, 5); Rng r(h); Col gc = mapa::tinge(l, x, z, groundColor(g)); auto rp = [&](float& a, float& b) { a = x + r.f(.04f, .96f); b = z + r.f(.06f, .98f); };
        float a, b; if (isLiquid(g)) { if ((g == G_BED || g == G_SWAMPBED) && l.kind == LK_SURFACE && r.chance(vnoise(x * .13f, z * .13f, 41) > .62f ? .5f : .02f)) { rp(a, b); G(a, y - .35f, b, CD_REED, rg == R_BREJO ? Col(110, 90, 50) : Col(138, 100, 60), 3); } return; }
        bool gr = grassy(g); if (gr) {
            float dn = vnoise(x * .11f, z * .11f, 21); if (g == G_GRASS_CEU) dn = std::min(1.f, dn + .12f); int n = g == G_GRASS_DEAD || g == G_GRASS_DRY ? (dn > .45f ? 3 : 1) : g == G_GRASS_DARK ? 4 + (dn > .5f) * 2 : 3 + (dn > .5f) * 2; if (l.flag[i] & CF_SAFE) n = std::max(1, n - 2); if (ob) n = std::min(n, 3);
            bool tall = dn > .66f && !(l.flag[i] & CF_SAFE); for (int k = 0; k < n; k++) { rp(a, b); Col c = shade(gc, r.f(-.04f, .16f)); int id = tall && r.chance(.6f) ? CD_TALL0 + r.i(0, 3) : CD_GRASS0 + r.i(0, 5); G(a, y, b, id, c, 1); }
            float fn = vnoise(x * .16f + 50, z * .16f, 33); float fp = fn > .68f ? .55f : fn > .55f ? .08f : .015f; if (r.chance(fp)) { static const u32 FC[R_COUNT][4] = { {0xe8c84a,0xd8582a,0xf0e8d8,0xc86a9a},{0xc8d8f0,0x9a6ad8,0xe8e0f0,0x70b8d8},{0xb8c040,0x9a4a6a,0xd8d0a0,0x7a9a50},{0xf0e0e8,0x70a8d8,0xe8d870,0xd87a9a},{0xe8b85a,0xd86a3a,0xe0d0a0,0xc89a4a},{0xe8f0ff,0xa8c8f0,0xc0b0e8,0xffffff},{0xff8a3a,0xe05a2a,0xc03a2a,0xffb84a},{0xa8f0f0,0xd8a0ff,0xff9ae0,0x90b0ff},{0x8a2a3a,0x6a5a7a,0xa89ab0,0x7a2a4a},{0xf0e0e8,0x70a8d8,0xe8d870,0xd87a9a},{0x8a6ad8,0x6a5ad8,0x7a4ac8,0x9a8ad8},{0x8a6ad8,0x6a5ad8,0x7a4ac8,0x9a8ad8},{0xe8c84a,0xd8582a,0xf0e8d8,0xc86a9a},{0xe8c84a,0xd8582a,0xf0e8d8,0xc86a9a},{0xe8d890,0x8ae0d8,0xf0f0f4,0xb0c8f0},{0xe02848,0xff5a78,0xa01838,0xf090a8} }; int kind = (int)(vnoise(x * .05f, z * .05f, 90 + rg) * 7.99f); Col c = hex(FC[std::min(rg, (int)R_COUNT - 1)][hashU(kind * 7 + rg) & 3]); int fl = CD_FLOWER0 + (hashU(kind * 13 + rg * 5) % 6); int m = g == G_GRASS_ASTRAL || (g == G_GRASS_RUBRO && (h >> 7 & 3) == 0) ? 2 : 3; int cnt = r.i(1, 3); for (int k = 0; k < cnt; k++) { rp(a, b); G(a, y, b, fl, shade(c, r.f(-.12f, .1f)), m); } }
            if ((g == G_GRASS_DARK || g == G_GRASS_SWAMP) && r.chance(.10f)) { rp(a, b); G(a, y, b, CD_FERN0 + r.i(0, 1), shade(gc, .12f), 1); }
            if (g == G_GRASS_DARK && r.chance(vnoise(x * .2f, z * .2f, 62) > .66f ? .3f : .01f)) { rp(a, b); G(a, y, b, CD_SHROOM, r.chance(.5f) ? Col(196, 60, 44) : Col(200, 150, 70), 3); }
            if (g == G_GRASS_DEAD && r.chance(.06f)) { rp(a, b); G(a, y, b, r.chance(.5f) ? CD_THISTLE : CD_TWIG0, r.chance(.5f) ? Col(120, 60, 90) : Col(90, 80, 74), 3); }
            if (g == G_GRASS_RUBRO && r.chance(.07f)) { rp(a, b); G(a, y, b, r.chance(.5f) ? CD_THISTLE : CD_TWIG0 + r.i(0, 1), r.chance(.5f) ? Col(170, 34, 58) : Col(64, 40, 46), 3); }
            if (r.chance(.05f)) { rp(a, b); G(a, y, b, CD_CLOVER, shade(gc, .1f), 1); } return; }
        auto one = [&](float p, int id, Col c, int mode) { if (r.chance(p)) { rp(a, b); G(a, y, b, id, c, mode); } };
        switch (g) {
        case G_SNOW: one(.05f, CD_TWIG0 + r.i(0, 1), Col(120, 104, 100), 0); one(.02f, CD_PEBBLE, Col(150, 160, 180), 0); break; case G_SAND: one(.035f, CD_TWIG0, Col(170, 140, 90), 0); one(.03f, CD_PEBBLE, Col(190, 170, 130), 0); one(.012f, CD_BONES, Col(222, 208, 176), 0); break;
        case G_BONE: one(.06f, CD_BONES, Col(230, 218, 190), 0); one(.05f, CD_TWIG0, Col(150, 124, 84), 0); break; case G_ASH: one(.05f, CD_EMBERWEED, Col(255, 120, 40), 2); one(.05f, CD_TWIG0, Col(70, 60, 60), 0); one(.05f, CD_PEBBLE, Col(110, 100, 100), 0); break;
        case G_LEAVES: { int n = r.i(1, 3); for (int k = 0; k < n; k++) { rp(a, b); G(a, y, b, CD_GRASS0 + r.i(0, 5), shade(Col(150, 120, 56), r.f(-.1f, .1f)), 0); } break; } case G_MYCEL: one(.5f, CD_GLOWSHROOM, r.chance(.6f) ? Col(90, 230, 210) : Col(190, 130, 250), 2); one(.25f, CD_SHROOM, Col(130, 90, 180), 3); one(.4f, CD_GRASS0 + r.i(0, 5), Col(104, 96, 140), 0); break;
        case G_DIRT: case G_PATH: case G_GRAVEL: one(.04f, CD_PEBBLE, Col(140, 128, 112), 0); one(.03f, CD_GRASS0 + r.i(0, 5), Col(138, 140, 70), 0); break; case G_MUD: one(.08f, CD_REED, Col(120, 96, 56), 3); one(.06f, CD_GRASS0 + r.i(0, 5), Col(100, 108, 56), 0); break;
        case GC_STONE: one(.07f, CD_PEBBLE, Col(140, 130, 120), 0); one(.02f, CD_BONES, Col(200, 190, 170), 0); one(.012f, CD_SHROOM, Col(190, 120, 70), 3); break; case GC_MOSS: one(.35f, CD_GRASS0 + r.i(0, 5), Col(104, 120, 62), 0); one(.10f, CD_FERN0, Col(98, 124, 60), 0); one(.08f, CD_GLOWSHROOM, Col(150, 230, 120), 2); break;
        case GC_MUD: one(.14f, CD_REED, Col(110, 96, 50), 3); one(.05f, CD_GLOWSHROOM, Col(170, 220, 70), 2); one(.05f, CD_BONES, Col(190, 180, 140), 0); break; case GC_SAND: one(.09f, CD_BONES, Col(226, 212, 180), 0); one(.06f, CD_PEBBLE, Col(180, 150, 110), 0); break;
        case GC_ICE: one(.07f, CD_CRYSTALS, Col(160, 220, 255), 2); one(.05f, CD_PEBBLE, Col(180, 210, 230), 0); break; case GC_ASH: one(.08f, CD_EMBERWEED, Col(255, 110, 30), 2); one(.07f, CD_PEBBLE, Col(90, 80, 82), 0); break; case GC_CRYSTAL: one(.14f, CD_CRYSTALS, r.chance(.5f) ? Col(190, 140, 255) : Col(120, 210, 255), 2); one(.05f, CD_PEBBLE, Col(120, 100, 170), 0); break;
        case GC_CEU: one(.08f, CD_PEBBLE, Col(150, 166, 180), 0); one(.07f, CD_CRYSTALS, Col(120, 230, 216), 2); one(.05f, CD_GRASS0 + r.i(0, 5), Col(104, 140, 124), 0); break; case GC_RUBRO: one(.10f, CD_TWIG0 + r.i(0, 1), Col(84, 40, 46), 0); one(.07f, CD_GLOWSHROOM, Col(255, 70, 90), 2); one(.05f, CD_BONES, Col(190, 170, 160), 0); break;
        case G_PETALA: { int n = r.i(1, 3); for (int k = 0; k < n; k++) { rp(a, b); G(a, y, b, CD_GRASS0 + r.i(0, 5), shade(Col(112, 40, 54), r.f(-.1f, .1f)), 0); } one(.22f, CD_FLOWER0 + r.i(0, 5), r.chance(.5f) ? Col(224, 44, 74) : Col(150, 20, 48), (h >> 9 & 3) ? 3 : 2); break; }
        case GC_CRYPT: one(.08f, CD_BONES, Col(196, 188, 176), 0); one(.02f, CD_WEB, Col(150, 150, 160), 0); break; case GC_TIDE: one(.05f, CD_PEBBLE, Col(130, 160, 160), 0); one(.06f, CD_GLOWSHROOM, Col(70, 200, 220), 2); break; case GC_DEEP: one(.05f, CD_GLOWSHROOM, Col(140, 110, 240), 2); one(.05f, CD_PEBBLE, Col(80, 72, 100), 0); one(.025f, CD_BONES, Col(150, 144, 160), 0); break;
        }
    }
};
}
void buildChunk(Layer& l, int cx, int cz) {
    static Builder* B = nullptr; Builder b(l); (void)B; b.t.reserve(8000); int x1 = std::min(l.w, (cx + 1) * CH), z1 = std::min(l.h, (cz + 1) * CH);
    for (int z = cz * CH; z < z1; z++) for (int x = cx * CH; x < x1; x++) { if (l.blk[l.idx(x, z)]) b.solid(x, z); else b.open(x, z); b.water(x, z); b.scatter(x, z); }
    gfx::uploadChunk(l.mesh[cz * l.cw + cx], b.t, b.gi, b.w);
}
static Layer* cellLayer = nullptr; static int cellX = -999, cellZ = -999;
static void updateCells(Layer& l, V3 c) {
    int cx = ifloor(c.x), cz = ifloor(c.z); if (cellLayer == &l && !l.cellsDirty && std::abs(cx - cellX) < 8 && std::abs(cz - cellZ) < 8) return; cellLayer = &l; cellX = cx; cellZ = cz; l.cellsDirty = false;
    static vector<u8> d(128 * 128 * 4); for (int j = -64; j < 64; j++) for (int i = -64; i < 64; i++) { int x = cx + i, z = cz + j; u8* p = &d[((z & 127) * 128 + (x & 127)) * 4]; if (!l.in(x, z)) { p[0] = 0; p[1] = 255; p[2] = 255; p[3] = 0; continue; } u32 k = l.idx(x, z); int b = l.blk[k]; float top = columnY(l, x, z); if (l.obj[k] && !b && !mapa::vazio(l, x, z)) { int hh = objHeight16(l, x, z); if (hh) top = l.lvl[k] + hh / 16.f; } p[0] = (u8)mapa::chaoVisto(l, x, z, l.gnd[k]); p[1] = (u8)clampT((int)std::lround(top * 12), 0, 255); p[2] = (u8)((b ? 128 : 0) | (l.lvl[k] & 127)); p[3] = l.flag[k]; }
    gfx::setCells(d);
}
void drawLayer(Layer& l, V3 c, int maxBuild) {
    updateCells(l, c); float r = .5f * std::sqrt((gfx::W / 16.f) * (gfx::W / 16.f) + (gfx::H / 12.f) * (gfx::H / 12.f)) + 6; int x0 = std::max(0, ifloor((c.x - r) / CH)), x1 = std::min(l.cw - 1, ifloor((c.x + r) / CH)), z0 = std::max(0, ifloor((c.z - r) / CH)), z1 = std::min(l.chh - 1, ifloor((c.z + r) / CH)); int built = 0;
    for (int pass = 0; pass < 2; pass++) for (int z = z0; z <= z1; z++) for (int x = x0; x <= x1; x++) {
        V3 m(x * CH + 8.f, c.y, z * CH + 8.f); bool vis = gfx::visible(m, 15); if (!vis) continue; int k = z * l.cw + x;
        if (pass == 0) { if (l.dirty[k] && (built < maxBuild || !l.mesh[k].ready)) { buildChunk(l, x, z); l.dirty[k] = 0; built++; } } else gfx::chunk(&l.mesh[k]); }
    // libera malhas distantes de vez em quando
    static int tick = 0; if (++tick % 120 == 0) for (int z = 0; z < l.chh; z++) for (int x = 0; x < l.cw; x++) { int k = z * l.cw + x; if (l.mesh[k].ready && (std::abs(x * CH + 8 - c.x) > 110 || std::abs(z * CH + 8 - c.z) > 110)) { gfx::freeChunk(l.mesh[k]); l.dirty[k] = 1; } }
}
static float visTop(Layer& l, int x, int z) { u32 k = l.idx(x, z); int b = l.blk[k]; if (!b) return std::max(groundY(l, x, z), isLiquid(l.gnd[k]) ? waterY(l, x, z) : 0.f); float H = blockH(b, l.data[k]); { bool nt = naturalBlock(b); V2 d(-gfx::F.x, -gfx::F.z); float m = std::max(std::fabs(d.x), std::fabs(d.y)); d = d * (1 / m); for (int i = 1; i <= 4; i++) { int X = x + (int)std::lround(d.x * i), Z = z + (int)std::lround(d.y * i); if (!l.b(X, Z) && (nt || l.g(X, Z) >= G_WOOD)) { H = std::min(H, i - (nt ? .66f : .52f)); break; } } } return l.lvl[k] + H; }
float visTopY(Layer& l, int x, int z) { return visTop(l, x, z); }
RayHit pickCell(Layer& l, float mx, float my) {
    RayHit h; V3 o, d; gfx::unproject(mx, my, o, d); int px = -9999, pz = -9999; for (float s = 0; s < 80; s += .04f) { V3 p = o + d * s; if (p.y > 26) continue; if (p.y < -3) break; int x = ifloor(p.x), z = ifloor(p.z); if (!l.in(x, z)) continue; float t = visTop(l, x, z); if (p.y <= t) { h.ok = true; h.x = x; h.z = z; h.p = p; h.top = (px == x && pz == z) || px == -9999; if (!h.top) { h.nx = clampT(px - x, -1, 1); h.nz = clampT(pz - z, -1, 1); } return h; } px = x; pz = z; } return h;
}
