#include "gen.h"
#include <thread>
#include <unordered_set>
#include <queue>
std::atomic<float> genProg{ 0 }; std::atomic<int> genStage{ 0 };
static const int N = WORLD; static const float MG = 90, CS = (N - 2 * MG) / 3;
static const u8 RMAP[3][3] = { { R_CRISTAL,R_GELO,R_REINO },{ R_BOSQUE,R_VALE,R_ERMOS },{ R_BREJO,R_COSTA,R_CINZAS } };
struct RP { float base, amp, terr, mnt; }; // altura, amplitude, terracos, limiar de montanha
static const RP rp[9] = { { 3.6f,3.6f,.35f,.735f },{ 4.2f,4.6f,.30f,.755f },{ 2.6f,1.3f,0,.83f },{ 2.9f,2.8f,.25f,.80f },{ 4.4f,5.5f,1.f,.74f },{ 6.2f,7.5f,.7f,.655f },{ 4.8f,5.2f,.6f,.70f },{ 5.6f,6.2f,.9f,.72f },{ 4.6f,4.0f,.5f,.745f } };
int rockOf(int r) { static const u8 k[] = { B_ROCK, B_MOSS, B_MUD, B_TIDE, B_SAND, B_ICE, B_BASALT, B_CRYSTAL, B_CRYPT, B_TIDE, B_SLATE, B_SLATE, B_DWARF, B_MOSS }; return k[clampT(r, 0, (int)R_COUNT - 1)]; }
int floorOf(int r) { static const u8 k[] = { GC_STONE, GC_MOSS, GC_MUD, GC_TIDE, GC_SAND, GC_ICE, GC_ASH, GC_CRYSTAL, GC_CRYPT, GC_TIDE, GC_DEEP, GC_DEEP, GC_STONE, GC_MOSS }; return k[clampT(r, 0, (int)R_COUNT - 1)]; }
static int grassOf(int r) { static const u8 k[] = { G_GRASS, G_GRASS_DARK, G_GRASS_SWAMP, G_GRASS, G_GRASS_DRY, G_SNOW, G_ASH, G_GRASS_ASTRAL, G_GRASS_DEAD, G_SAND, GC_DEEP, GC_DEEP, GC_STONE, G_GRASS_DARK }; return k[clampT(r, 0, (int)R_COUNT - 1)]; }
const char* styleKey(int r) { static const char* k[] = { "vale","bosque","brejo","costa","ermos","gelo","cinza","cristal","oco","costa","oco","oco","oco","bosque" }; return k[clampT(r, 0, (int)R_COUNT - 1)]; }
int regionLevel(int r, int d) { static const int b[] = { 1,4,7,7,10,13,16,19,22,8,24,25,17,5 }; int v = b[clampT(r, 0, (int)R_COUNT - 1)]; return r >= R_BREU && r != R_MATA ? v : v + d * 3; }
int regionTier(int r, int d) { static const int b[] = { 1,2,3,3,4,5,6,7,8,3,8,9,7,3 }; return std::min(11, b[clampT(r, 0, (int)R_COUNT - 1)] + d); }
// indices: 0 cobre 1 estanho 2 ferro 3 ambar 4 fungita 5 prata 6 ouro 7 toxinita 8 coralina 9 ossalita 10 fulgurita 11 gelidita 12 mitril 13 ignita 14 obsidiana 15 solarita 16 lunarita 17 hemalita 18 umbrita 19 ecoita 20 astralita 21 gravitita 22 runita 23 adamantina 24 aetherita 25 draconio 26 cronita 27 caosita 28 oricalco 29 abissalita 30 primordial
const vector<OreW>& oreTable(int r, int d) {
    static vector<OreW> T[R_COUNT][4]; static bool ok = false; if (!ok) { ok = true;
        auto S = [&](int r, int d, vector<OreW> v) { T[r][d] = v; }; auto M = [&](int r, int d, vector<OreW> v) { T[r][d].insert(T[r][d].end(), v.begin(), v.end()); };
        S(0, 0, { {0,5},{1,4},{2,2} }); S(0, 1, { {0,4},{1,3},{2,5},{5,1} }); S(0, 2, { {2,5},{5,3},{6,2},{3,1},{17,.6f} }); S(1, 0, { {0,3},{2,3},{3,3} }); S(1, 1, { {2,4},{3,4},{4,4},{5,1} }); S(1, 2, { {4,4},{5,3},{6,2},{18,.8f},{7,1} });
        S(2, 0, { {2,4},{7,2} }); S(2, 1, { {2,3},{7,5},{5,2},{17,.7f} }); S(2, 2, { {7,4},{17,2.5f},{6,2},{18,1} }); S(3, 0, { {2,3},{8,3} }); S(3, 1, { {8,5},{5,4},{2,3} }); S(3, 2, { {8,3},{5,3},{6,3},{12,1},{10,1} });
        S(4, 0, { {9,3},{2,3},{6,1.5f} }); S(4, 1, { {9,5},{6,3},{10,3} }); S(4, 2, { {10,4},{9,3},{6,3},{15,1.2f},{17,1.5f} }); S(5, 0, { {11,3},{2,3},{5,2} }); S(5, 1, { {11,5},{12,3},{5,3} }); S(5, 2, { {12,5},{11,3},{16,1.5f},{19,.8f} });
        S(6, 0, { {13,3},{14,2},{2,2} }); S(6, 1, { {13,5},{14,4},{15,1} }); S(6, 2, { {13,3},{14,3},{15,3},{25,.7f},{17,1.5f} }); S(7, 0, { {20,3},{16,2},{12,1} }); S(7, 1, { {20,4},{16,4},{21,2},{19,1} }); S(7, 2, { {20,3},{21,4},{16,2},{22,1.5f},{24,.5f} });
        S(8, 0, { {18,3},{12,2},{22,1} }); S(8, 1, { {18,4},{22,3},{19,3},{23,1} }); S(8, 2, { {23,3},{22,3},{19,3},{18,2},{26,.4f} }); for (int r = 0; r < 9; r++) S(r, 3, { {23,3},{25,2.4f},{24,2},{26,1.6f},{27,1.2f},{28,.8f},{29,.9f},{22,2},{21,2} });
        S(9, 0, { {8,3},{5,2} }); for (int d = 1; d < 3; d++) S(9, d, { {8,4},{5,3},{12,1} }); for (int d = 0; d < 4; d++) { S(10, d, T[0][3]); S(11, d, { {29,3},{24,3},{25,3},{26,2.5f},{27,2.5f},{28,1.6f},{23,3},{30,.12f} }); S(12, d, { {23,2},{22,3},{6,3},{12,3},{28,.5f} }); }
        S(13, 0, { {3,3},{2,2.5f},{4,1.5f} }); S(13, 1, { {3,3},{4,3},{5,2},{2,2} }); S(13, 2, { {3,3},{5,2},{6,2},{18,1},{12,.8f} }); S(13, 3, T[0][3]);
        // os 33 novos. 31 pirita 32 malaquita 33 grafita 34 niquel 35 magnetita 36 cinabrio 37 enxofre 38 rodocrosita 39 turquesa 40 lapis 41 bismuto 42 cobalto 43 jade 44 cerejita 45 nacarita 46 fluorita 47 titanio 48 fatuita 49 nectarita 50 auroralita 51 espectrita 52 meteorita 53 tempestita 54 magmatita 55 radiolita 56 prismalita 57 vorpalita 58 nebulita 59 celestium 60 infernita 61 gaiana 62 singularita 63 eternium
        M(0, 0, { {31,2.5f},{32,2.5f},{33,2},{34,2} }); M(0, 1, { {31,2},{34,2},{35,2},{38,1.5f} }); M(0, 2, { {35,2},{38,2},{40,1.5f} }); M(1, 0, { {32,3},{33,1.5f} }); M(1, 1, { {32,1.5f},{38,1.5f},{43,1} }); M(1, 2, { {43,2.5f},{49,1} });
        M(2, 0, { {37,3},{36,1.5f} }); M(2, 1, { {37,2},{36,3},{48,.8f} }); M(2, 2, { {48,2},{55,.6f} }); M(3, 0, { {39,3} }); M(3, 1, { {39,3},{45,2} }); M(3, 2, { {45,3},{53,.7f} });
        M(4, 0, { {39,2.5f},{36,2} }); M(4, 1, { {46,1.5f},{52,.8f} }); M(4, 2, { {46,2},{52,1.8f},{51,1.2f} }); M(5, 0, { {42,3} }); M(5, 1, { {42,2.5f},{47,2.5f} }); M(5, 2, { {47,2.5f},{50,2.5f},{59,.35f} });
        M(6, 0, { {37,2.5f} }); M(6, 1, { {52,2},{54,1} }); M(6, 2, { {54,2.5f},{60,.4f} }); M(7, 0, { {41,3},{46,2} }); M(7, 1, { {41,1.5f},{46,2},{56,.8f} }); M(7, 2, { {56,2},{58,.5f} });
        M(8, 0, { {51,2.5f},{40,1} }); M(8, 1, { {51,2.5f},{57,1} }); M(8, 2, { {57,2.2f},{55,1},{63,.25f} });
        const vector<OreW> breu = { {53,1.2f},{54,1.2f},{55,1},{56,1.4f},{57,1.4f},{58,.9f},{59,.7f},{60,.8f},{61,.7f},{62,.3f} }; for (int r = 0; r < 9; r++) M(r, 3, breu); M(9, 3, T[0][3]); M(13, 3, breu);
        for (int d = 0; d < 4; d++) { if (d < 3) M(9, d, { {39,2},{45,1} }); M(10, d, breu); M(11, d, { {56,1.5f},{57,1.5f},{58,2.5f},{59,2},{60,2.2f},{61,2},{62,1.2f},{63,.9f} }); M(12, d, { {47,3},{42,2},{63,.2f} }); }
        M(13, 0, { {32,3},{44,2} }); M(13, 1, { {44,3},{49,1.5f} }); M(13, 2, { {44,2},{49,2.5f},{61,.3f} }); }
    return T[clampT(r, 0, (int)R_COUNT - 1)][clampT(d, 0, 3)];
}
static int pickOre(int r, int d, Rng& g) { const auto& t = oreTable(r, d); float s = 0; for (auto& o : t) s += o.w; float k = g.f() * s; for (auto& o : t) { k -= o.w; if (k <= 0) return o.metal; } return t[0].metal; }
template<class F> static void par(int n, F f) { int k = clampT((int)std::thread::hardware_concurrency(), 1, 8); vector<std::thread> th; for (int t = 0; t < k; t++) th.emplace_back([=, &f]() { for (int i = n * t / k; i < n * (t + 1) / k; i++) f(i); }); for (auto& t : th) t.join(); }
template<class F> static void disc(Layer& l, int x, int z, float r, F f) { int R = (int)std::ceil(r); for (int j = -R; j <= R; j++) for (int i = -R; i <= R; i++) { float d = std::sqrt((float)i * i + j * j); if (d <= r && l.in(x + i, z + j)) f(x + i, z + j, d); } }
static bool put(Layer& l, int x, int z, int id, int rot = 0, bool strict = true) { if (!id || !l.in(x, z)) return false; const ObjDef& d = objDef(id); if (!canPlace(l, x, z, id, strict)) return false; for (int j = 0; j < d.fd; j++) for (int i = 0; i < d.fw; i++) { int X = x - d.fw / 2 + i, Z = z - d.fd / 2 + j; if (l.o(X, Z)) removeObj(l, X, Z); } placeObj(l, x, z, id, rot); return true; }
static bool put(Layer& l, int x, int z, const string& k, int rot = 0, bool strict = true) { return put(l, x, z, objId(k), rot, strict); }
static TileEnt& te(Layer& l, int x, int z, int kind, int a = 0, int b = 0, int c = 0, const string& s = "") { TileEnt& e = l.ents[l.idx(x, z)]; e.kind = kind; e.a = a; e.b = b; e.c = c; e.s = s; return e; }
static void chest(Layer& l, int x, int z, const char* k, int tier, int reg) { if (put(l, x, z, k)) te(l, x, z, TE_CHEST, tier, reg); }
static void spawner(Layer& l, int x, int z, const char* mon, int n, int r, int extra = 0) { while (l.ents.count(l.idx(x, z))) x++; TileEnt& e = te(l, x, z, TE_SPAWN, monId(mon), n, r); e.d = extra; }
static void setG(Layer& l, int x, int z, int g) { if (l.in(x, z) && !l.blk[l.idx(x, z)]) l.gnd[l.idx(x, z)] = (u8)g; }
static void clearO(Layer& l, int x, int z) { if (l.o(x, z)) removeObj(l, x, z); }
static int flat(Layer& l, int x, int z, float r, float blend = 5, int force = -1) { // aplaina um disco; devolve o nivel
    long s = 0; int n = 0, mw = 0; disc(l, x, z, r, [&](int X, int Z, float) { s += l.L(X, Z); n++; }); disc(l, x, z, r + 3, [&](int X, int Z, float) { if (isLiquid(l.g(X, Z))) mw = std::max(mw, l.L(X, Z)); }); int L = force >= 0 ? force : std::max(mw, (int)std::lround(s / (float)std::max(n, 1)));
    disc(l, x, z, r + blend, [&](int X, int Z, float d) { u32 i = l.idx(X, Z); if (isLiquid(l.gnd[i])) return; clearO(l, X, Z); if (d <= r) { l.lvl[i] = (u8)L; l.blk[i] = 0; } else { float k = (d - r) * .8f; l.lvl[i] = (u8)clampT((int)l.lvl[i], (int)std::ceil(L - k), (int)std::floor(L + 1 + k)); if (d < r + 1.6f) l.blk[i] = 0; } }); return L; }
static bool dry(Layer& l, int x, int z, float r) { bool ok = true; disc(l, x, z, r, [&](int X, int Z, float) { if (isLiquid(l.g(X, Z)) || (l.flag[l.idx(X, Z)] & (CF_ROAD | CF_SAFE))) ok = false; }); return ok && x > r + 4 && z > r + 4 && x < l.w - r - 4 && z < l.h - r - 4; }

struct Gen {
    u32 s; Layer** L; WorldInfo& W; Layer& S; vector<u8> rb, rvD, rvL, sea; vector<float> hf; int vx = 0, vz = 0; Rng g;
    Gen(u32 seed, Layer** l, WorldInfo& w) : s(seed), L(l), W(w), S(*l[0]), g(seed * 7 + 3) {}
    int reg(int x, int z) { return rb[(size_t)z * N + x]; }
    // ---------- relevo ----------
    void base() {
        rb.assign((size_t)N * N, 0); hf.assign((size_t)N * N, 0); sea.assign((size_t)N * N, 0); vx = (int)(MG + CS * 2.55f) + g.i(-30, 30); vz = (int)(MG + CS * 2.45f) + g.i(-30, 30);
        par(N, [&](int z) { for (int x = 0; x < N; x++) { size_t i = (size_t)z * N + x;
            float wx = x + (fbm(x * .0045f, z * .0045f, s + 1, 3) - .5f) * 270 + (vnoise(x * .035f, z * .035f, s + 2) - .5f) * 16, wz = z + (fbm(x * .0045f + 40, z * .0045f, s + 3, 3) - .5f) * 270 + (vnoise(x * .035f + 9, z * .035f, s + 4) - .5f) * 16;
            float u = clampf((wx - MG) / CS, 0, 2.999f), v = clampf((wz - MG) / CS, 0, 2.999f); int r = RMAP[(int)v][(int)u]; rb[i] = (u8)r; float cu = clampf(u - .5f, 0, 1.999f), cv = clampf(v - .5f, 0, 1.999f); int iu = (int)cu, iv = (int)cv; float fu = smooth(.30f, .70f, cu - iu), fv = smooth(.30f, .70f, cv - iv); RP q{ 0,0,0,0 }; float wc = 0;
            for (int j = 0; j < 2; j++) for (int k = 0; k < 2; k++) { float w = (k ? fu : 1 - fu) * (j ? fv : 1 - fv); int rr = RMAP[iv + j][iu + k]; const RP& p = rp[rr]; q.base += p.base * w; q.amp += p.amp * w; q.terr += p.terr * w; q.mnt += p.mnt * w; if (rr == R_COSTA) wc += w; }
            float e = (float)std::min(std::min(x, z), std::min(N - 1 - x, N - 1 - z)) + (fbm(x * .007f, z * .007f, s + 5, 4) - .5f) * 170 + (fbm(x * .04f, z * .04f, s + 6, 2) - .5f) * 14; if (wc > 0) e -= wc * std::max(0.f, fbm(x * .014f, z * .014f, s + 7, 3) * 230 - 86);
            float h = q.base + (fbm(x * .0105f, z * .0105f, s + 8, 4) - .5f) * 2.1f * q.amp + (vnoise(x * .06f, z * .06f, s + 11) - .5f) * .5f; float m = ridge(x * .0082f, z * .0082f, s + 9, 4) + (fbm(x * .035f, z * .035f, s + 10, 3) - .5f) * .30f;
            float mk = q.terr * smooth(.38f, .60f, vnoise(x * .018f, z * .018f, s + 12)); h = lerpf(h, std::floor(h / 2) * 2 + .5f, mk); int b = 0; float bd = 0; if (m > q.mnt && e > 100) { b = 1; bd = (m - q.mnt) * 14 + vnoise(x * .11f, z * .11f, s + 13) * 1.2f; }
            if (r == R_CINZAS) { float dx = (float)x - vx, dz = (float)z - vz, d = std::sqrt(dx * dx + dz * dz) + (fbm(x * .05f, z * .05f, s + 14, 3) - .5f) * 14; if (d < 100) { h = lerpf(h, 9.f, smooth(100, 26, d)); float an = std::fabs(wrapAngle(std::atan2(dx, dz) - .3f - d * .012f)); if (d < 14) { b = 0; h = 8.2f; sea[i] = 2; } else if (d < 19) { b = 0; h = 9; } else if (d < 46 && an * d > 4.5f) { b = 1; bd = 1 + (46 - d) * .1f; } else if (d < 60 && an * d < 6) b = 0; } }
            if (e < 84) { sea[i] = 1; h = 2; b = 0; } else if (e < 128) h = lerpf(2.2f, std::max(h, 2.f), smooth(86, 128, e)); h = clampf(h, 2.f, 13.f); hf[i] = h;
            S.lvl[i] = (u8)h; S.blk[i] = b ? (u8)rockOf(r) : 0; S.data[i] = b ? (u8)clampT((int)bd, 0, 3) : 0; S.setReg(x, z, sea[i] == 1 && e < 70 ? R_MAR : r); int gr = grassOf(r); if (sea[i] == 1) { gr = e < 77 ? G_DEEPBED : G_BED; } else if (sea[i] == 2) gr = G_LAVABED;
            else if (b) gr = floorOf(r); else if (e < 91 + vnoise(x * .1f, z * .1f, s + 15) * 7) gr = r == R_GELO ? G_SNOW : r == R_CINZAS ? G_ASH : G_SAND;
            else { float a1 = fbm(x * .035f, z * .035f, s + 16, 3), a2 = vnoise(x * .08f, z * .08f, s + 17);
                switch (r) { case R_VALE: if (a1 > .66f && a2 > .4f) gr = G_LEAVES; else if (a2 > .90f) gr = G_DIRT; break; case R_BOSQUE: if (a1 > .62f) gr = G_LEAVES; else if (a1 < .33f) gr = G_MYCEL; break; case R_BREJO: if (a1 < .47f && h < 3.6f) { gr = G_SWAMPBED; S.lvl[i] = 2; } else if (a1 < .53f) gr = G_MUD; break; case R_COSTA: if (a1 < .42f) gr = G_SAND; break; case R_ERMOS: gr = a1 > .56f ? G_GRASS_DRY : a1 < .36f ? G_BONE : G_SAND; break; case R_GELO: if (a1 > .68f) gr = G_GRAVEL; break; case R_CINZAS: gr = a1 > .60f ? G_GRASS_DEAD : a1 < .30f ? G_GRAVEL : G_ASH; break; case R_CRISTAL: if (a1 < .30f) gr = GC_CRYSTAL; break; case R_REINO: if (a1 > .66f) gr = G_GRAVEL; else if (a1 < .34f) gr = G_DIRT; break; } }
            S.gnd[i] = (u8)gr; } });
        // pocas do brejo: garante que a margem nao fique abaixo da agua
    }
    void catmull(const vector<V2>& p, float step, std::function<void(V2, V2, float)> f) { int n = (int)p.size(); for (int i = 0; i + 1 < n; i++) { V2 a = p[std::max(i - 1, 0)], b = p[i], c = p[i + 1], d = p[std::min(i + 2, n - 1)]; float L = std::max(1.f, len(c - b)); for (float t = 0; t < 1; t += step / L) { float t2 = t * t, t3 = t2 * t; V2 q = (b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * t2 + (b * 3 - a - c * 3 + d) * t3) * .5f; V2 v = ((c - a) + (a * 2 - b * 5 + c * 4 - d) * (2 * t) + (b * 3 - a - c * 3 + d) * (3 * t2)) * .5f; f(q, v, i + t); } } }
    // ---------- rios ----------
    void rivers() {
        const int K = 4, M = N / K; vector<float> ch(M * M), fill(M * M, 1e9f); vector<int> to(M * M, -1); vector<u8> isSea(M * M); auto at = [&](int c) { return (size_t)((c / M) * K + 2) * N + (c % M) * K + 2; };
        for (int c = 0; c < M * M; c++) { size_t i = at(c); isSea[c] = sea[i] == 1; ch[c] = isSea[c] ? 0 : hf[i] + (S.blk[i] ? 2.2f : 0) + vnoise((c % M) * .21f, (c / M) * .21f, s + 20) * 1.4f + (sea[i] == 2 ? 30 : 0); }
        typedef std::pair<float, int> PI; std::priority_queue<PI, vector<PI>, std::greater<PI>> q; for (int c = 0; c < M * M; c++) if (isSea[c]) { fill[c] = 0; q.push({ 0.f,c }); }
        while (!q.empty()) { PI t = q.top(); q.pop(); int c = t.second; if (t.first > fill[c]) continue; int cx = c % M, cz = c / M; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) if (i || j) { int X = cx + i, Z = cz + j; if (X < 1 || Z < 1 || X >= M - 1 || Z >= M - 1) continue; int e = Z * M + X; float f = std::max(ch[e], t.first + (i && j ? .014f : .01f)); if (f < fill[e] - 1e-5f) { fill[e] = f; to[e] = c; q.push({ f,e }); } } }
        vector<int> RL(M * M, 99); vector<float> wd(M * M, 0); vector<V2> src; for (int k = 0; k < 900 && src.size() < 24; k++) { int x = g.i(130, N - 130), z = g.i(130, N - 130), r = reg(x, z); if (r == R_CINZAS || (r == R_ERMOS && src.size() < 20) || sea[(size_t)z * N + x]) continue; int c = (z / K) * M + x / K, n = 0; for (int e = c; e >= 0 && !isSea[e] && n < 2000; e = to[e]) n++; if (n < 45 || (hf[at(c)] < 5 && k < 500)) continue; bool ok = true; for (auto& p : src) if (len(p - V2((float)x, (float)z)) < 120) ok = false; if (!ok) continue; src.push_back({ (float)x,(float)z });
            int rl = 99; float w = 1.15f; for (int e = c; e >= 0 && n-- > -3; e = to[e]) { rl = std::max(2, std::min(rl, (int)hf[at(e)])); if (isSea[e]) rl = 2; RL[e] = std::min(RL[e], rl); rl = RL[e]; w = std::min(3.3f, w + .016f); if (wd[e] > 0) w = std::min(3.6f, std::max(w, wd[e]) + .1f); wd[e] = std::max(wd[e], w); if (isSea[e]) break; } }
        rvD.assign((size_t)N * N, 255); rvL.assign((size_t)N * N, 0); vector<u8> dir((size_t)N * N, 0); vector<u8> drawn(M * M, 0);
        for (auto& p : src) { vector<V2> pt; vector<int> ce; int c = ((int)p.y / K) * M + (int)p.x / K; for (int n = 0; c >= 0 && n < 3000; n++) { pt.push_back({ (c % M) * K + 2 + (hash01(c, 1, s) - .5f) * 3.f, (c / M) * K + 2 + (hash01(c, 2, s) - .5f) * 3.f }); ce.push_back(c); if (drawn[c] || isSea[c]) break; drawn[c] = 1; c = to[c]; }
            catmull(pt, .5f, [&](V2 q, V2 v, float t) { int k = (int)t, c0 = ce[k], c1 = ce[std::min(k + 1, (int)ce.size() - 1)]; float w = lerpf(wd[c0], wd[c1], t - k); int lv = (t - k) < .5f ? RL[c0] : RL[c1]; float a = std::atan2(v.y, v.x); int fd = 1 + imod((int)std::lround(a / (PIF / 4)), 8); int R = (int)w + 8; for (int j = -R; j <= R; j++) for (int i = -R; i <= R; i++) { int X = (int)q.x + i, Z = (int)q.y + j; if (X < 2 || Z < 2 || X >= N - 2 || Z >= N - 2) continue; float d = std::sqrt((X + .5f - q.x) * (X + .5f - q.x) + (Z + .5f - q.y) * (Z + .5f - q.y)) - w; int e = clampT((int)((d + 5) * 16), 0, 254); size_t n = (size_t)Z * N + X; if (e < rvD[n]) { rvD[n] = (u8)e; rvL[n] = (u8)lv; dir[n] = (u8)fd; } } }); }
        for (size_t i = 0; i < rvD.size(); i++) { if (rvD[i] == 255 || sea[i]) continue; float d = rvD[i] / 16.f - 5; int lv = rvL[i]; bool gelo = rb[i] == R_GELO; if (d < 0) { S.lvl[i] = (u8)lv; S.blk[i] = 0; S.gnd[i] = d < -1.7f ? G_DEEPBED : (rb[i] == R_BREJO ? G_SWAMPBED : G_BED); S.data[i] = dir[i]; if (gelo && lv > 5) { S.gnd[i] = G_ICE; S.data[i] = 0; } }
            else { S.lvl[i] = (u8)clampT((int)S.lvl[i], lv, lv + 1 + (int)(d * .75f)); if (d < 1.3f) { S.blk[i] = 0; S.data[i] = 0; } if (d < .9f + hash01((int)(i % N), (int)(i / N), s + 21) * 1.1f && !S.blk[i] && !gelo && rb[i] != R_REINO) S.gnd[i] = rb[i] == R_BREJO || rb[i] == R_BOSQUE ? G_MUD : G_SAND; if (isLiquid(S.gnd[i])) S.gnd[i] = G_MUD; } }
    }
    void lake(int x, int z, float r, int kind) { // kind: solo liquido
        int mn = 99, mx = 0; for (int k = 0; k < 24; k++) { int X = x + (int)(std::cos(k * TAU / 24) * (r + 1.5f)), Z = z + (int)(std::sin(k * TAU / 24) * (r + 1.5f)); if (!S.in(X, Z)) return; mn = std::min(mn, S.L(X, Z)); mx = std::max(mx, S.L(X, Z)); } if (mx - mn > 4) return; bool bad = false; disc(S, x, z, r + 5, [&](int X, int Z, float) { size_t i = S.idx(X, Z); if (sea[i] || rvD[i] < 255) bad = true; }); if (bad) return; int lv = std::max(2, mn); u32 h = hash2(x, z, s);
        disc(S, x, z, r * 1.35f + 7, [&](int X, int Z, float) { u32 i = S.idx(X, Z); float dx = X - x, dz = Z - z, a = std::atan2(dz, dx), d = std::sqrt(dx * dx + dz * dz), R = r * (.78f + .5f * vnoise(std::cos(a) * 1.4f + 9, std::sin(a) * 1.4f + 9, h)); float k = d - R; if (k < 0) { S.lvl[i] = (u8)lv; S.blk[i] = 0; S.data[i] = 0; S.gnd[i] = (u8)(kind == G_BED && k < -2.6f ? G_DEEPBED : kind); rvD[i] = 60; rvL[i] = (u8)lv; } else { S.lvl[i] = (u8)clampT((int)S.lvl[i], lv, lv + 1 + (int)(k * .7f)); if (isLiquid(S.gnd[i]) && S.lvl[i] < lv + 1) S.gnd[i] = G_MUD; if (k < 1.4f) { S.blk[i] = 0; S.data[i] = 0; if (kind == G_BED) S.gnd[i] = rb[i] == R_BOSQUE ? G_MUD : rb[i] == R_CRISTAL ? GC_CRYSTAL : G_SAND; else if (kind == G_LAVABED) S.gnd[i] = G_GRAVEL; } } });
    }
    void lakes() { int n = 0; for (int k = 0; k < 900 && n < 95; k++) { int x = g.i(120, N - 120), z = g.i(120, N - 120); size_t i = (size_t)z * N + x; if (sea[i] || S.blk[i]) continue; int r = reg(x, z); int kd = r == R_GELO ? (g.chance(.75f) ? G_ICE : G_BED) : r == R_CINZAS ? G_LAVABED : r == R_BREJO ? G_SWAMPBED : G_BED; float rr = g.f(4.5f, r == R_ERMOS ? 6.5f : r == R_CINZAS ? 8.f : 13.f); lake(x, z, rr, kd); n++; }
        // o oeste/sudoeste alagado: nivela bordas do pantano
        for (int z = 1; z < N - 1; z++) for (int x = 1; x < N - 1; x++) { u32 i = S.idx(x, z); if (S.gnd[i] != G_SWAMPBED || S.lvl[i] != 2) continue; for (int d : { 1,-1,N,-N }) if (S.lvl[i + d] < 2) S.lvl[i + d] = 2; } }
    // cidades e estradas (gen_town.inl)
    bool site(int k, int& ox, int& oz); int addHouse(Layer& l, int town, const string& role, const string& key, int x, int front, int style); void street(Layer& l, float x0, float z0, float x1, float z1, float w, int gr); void layTown(int k, Layer& l, int cx, int cz); void roads(); void towns(); void farm(Layer& l, int x, int z, int w, int h, int kind);
    // natureza e pontos de interesse (gen_wild.inl)
    void firstMine(Layer& l); bool poi(const string& k, int x, int z); void addPoi(const string& key, const string& name, int layer, int x, int z, int a = 0) { Poi p; p.key = key; p.name = name; p.layer = layer; p.x = x; p.z = z; p.a = a; W.pois.push_back(p); } void lairs(); void secrets(); void plants(); void entrances(); void ores(Layer& l, int depth); void wild(); vector<V2> holes[3];
    // cavernas (gen_cave.inl)
    void cave(int d); bool cavePoi(Layer& l, int d, const string& k, int x, int z, Rng& g); void karak(); void caves();
};
#include "gen_town.inl"
#include "gen_wild.inl"
#include "gen_cave.inl"
#include "gen_inner.inl"
void genWorld(u32 seed, Layer* L[4], WorldInfo& w) {
    double t0 = nowSec(); w.seed = seed; w.towns.clear(); w.houses.clear(); w.pois.clear(); static const char* nm[4] = { "Superfície","Cavernas Rasas","Galerias Profundas","O Breu" }; for (int i = 0; i < 4; i++) { L[i]->init(N, N); L[i]->id = i; L[i]->kind = i ? LK_CAVE : LK_SURFACE; L[i]->depth = i; L[i]->name = nm[i]; L[i]->seed = seed + i; L[i]->ambient = i ? .05f - i * .01f : 1; }
    Gen g(seed, L, w); auto st = [&](int s, float p) { genStage = s; genProg = p; logf("  mundo %d em %.2fs", s, nowSec() - t0); }; st(0, .02f); g.base(); st(1, .15f); g.rivers(); st(2, .28f); g.lakes(); st(3, .34f); g.towns(); st(4, .44f); g.wild(); st(5, .62f); g.caves(); st(6, 1.f);
}
// ---------- mapa de conferencia ----------
#include "raylib.h"
void genMapPng(Layer& l, const WorldInfo& w, const string& file, int step) {
    int W = l.w / step, H = l.h / step; vector<u8> px(W * H * 3); for (int z = 0; z < H; z++) for (int x = 0; x < W; x++) { u32 i = l.idx(x * step, z * step); Col c = l.blk[i] ? mulc(blockColor(l.blk[i]), l.id ? .35f : .8f) : groundColor(l.gnd[i]); if (isWater(l.gnd[i]) && !l.blk[i]) c = l.gnd[i] == G_DEEPBED ? hex(0x24506a) : hex(0x3a7a94); if (l.gnd[i] == G_LAVABED && !l.blk[i]) c = hex(0xff7a20); if (!l.blk[i]) { float k = .80f + l.lvl[i] * .035f; c = mulc(c, k); int o = l.obj[i]; if (o && o != O_REF && objDef(o).tool == TL_AXE && objDef(o).hp >= 4) c = mix(c, hex(0x2a4420), .55f); } else if (l.obj[i] && l.id == 0) c = mix(c, hex(0xffe080), .5f); if (l.flag[i] & CF_ROAD) c = hex(0xe8d090); if (l.obj[i] == O_REF) c = hex(0xb04030); px[(z * W + x) * 3] = c.r; px[(z * W + x) * 3 + 1] = c.g; px[(z * W + x) * 3 + 2] = c.b; }
    auto dot = [&](int x, int z, Col c, int r) { for (int j = -r; j <= r; j++) for (int i = -r; i <= r; i++) { int X = x / step + i, Z = z / step + j; if (X < 0 || Z < 0 || X >= W || Z >= H) continue; u8* p = &px[(Z * W + X) * 3]; p[0] = c.r; p[1] = c.g; p[2] = c.b; } }; for (auto& p : w.pois) if (p.layer == l.id) dot(p.x, p.z, p.key.find("covil") == 0 && p.key.size() < 7 ? hex(0xff2020) : p.key == "mina" || p.key == "descida" ? hex(0x20e0ff) : p.a ? hex(0xff40ff) : hex(0xffffff), 1); for (auto& t : w.towns) if (t.layer == l.id) dot(t.x, t.z, hex(0xffff00), 5);
    Image im = { px.data(), W, H, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8 }; ExportImage(im, file.c_str());
}
