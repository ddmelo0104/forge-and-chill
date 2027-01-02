// A cara de cada tipo de masmorra: qual ladrilho aparece, a cor do ar e o que se mexe no ambiente. Nada disto vai para o disco
#include "masm2.h"
#include "pele.h"
namespace masm2 {
struct Pele { const Layer* l = nullptr; int id = -1, tipo = -1, reg = 0, fl = 0, fl2 = 0, muro = 0; u32 sem = 0; }; static Pele pl;
static bool pele(const Layer& l) { if (l.kind != LK_DUNGEON || !ehMasm(l.id)) return false; if (pl.l != &l || pl.id != l.id || pl.sem != l.seed) { pl = Pele(); pl.l = &l; pl.id = l.id; pl.sem = l.seed; if (const Masm* q = masmDe(l.id)) { pl.tipo = clampT(q->tipo, 0, (int)MM_TIPOS - 1); pl.reg = q->reg; masmTemaDe(q->reg, q->tipo, pl.fl, pl.fl2, pl.muro); } } return pl.tipo >= 0; }
int tipoAqui() { return G.cur && pele(*G.cur) ? pl.tipo : -1; }
int chaoVisto(const Layer& l, int x, int z, int g) { (void)x; (void)z; if (!pele(l)) return g; return g == pl.fl ? PELE_CHAO + pl.tipo * 2 : g == pl.fl2 ? PELE_CHAO + pl.tipo * 2 + 1 : g; }
int paredeVista(const Layer& l, int x, int z, int b) { if (!pele(l) || (b && b != pl.muro)) return 0; const int p = PELE_PAREDE + pl.tipo * 3; if (!b) return p; static const int cada[MM_TIPOS] = { 3, 5, 3, 5, 3, 3, 5, 3 }; if (l.b(x, z + 1) || l.b(x - 1, z + 1) || l.b(x + 1, z + 1) || !l.b(x - 1, z) || !l.b(x + 1, z) || (x + (int)(l.seed % 7)) % cada[pl.tipo]) return p; const int o = l.o(x, z + 1); return o && o != O_REF && !objSmall(o) ? p : p + 2; }
const float* tintaPele() { static const V3 T[R_COUNT] = { { 1, 1, 1 }, { .92f, 1.05f, .92f }, { .96f, 1.03f, .84f }, { .90f, 1.f, 1.10f }, { 1.20f, 1.06f, .84f }, { .88f, 1.06f, 1.28f }, { .88f, .76f, .76f }, { 1.f, .90f, 1.24f }, { .90f, .88f, 1.02f }, { .84f, 1.f, 1.14f }, { .74f, .72f, .88f }, { .76f, .68f, .92f }, { 1.10f, .98f, .84f }, { .90f, 1.08f, .88f }, { 1.05f, 1.10f, 1.18f }, { 1.14f, .80f, .84f } }; static const V3 um(1, 1, 1); return G.cur && pele(*G.cur) ? &T[clampT(pl.reg, 0, (int)R_COUNT - 1)].x : &um.x; }
// ---------- o ar ----------
struct Ar8 { V3 t; float am; V3 nevoa; float fog; V3 lo, hi; float sat; };
static const Ar8 AR[MM_TIPOS] = {
    { { .74f, .98f, 1.30f }, 1.10f, { .20f, .36f, .42f }, .26f, { .84f, .98f, 1.16f }, { 1.02f, 1.04f, 1.00f }, .94f }, { { 1.26f, 1.02f, .72f }, 1.06f, { .36f, .26f, .16f }, .18f, { .98f, .92f, .94f }, { 1.10f, 1.02f, .88f }, 1.02f },
    { { 1.16f, .98f, 1.18f }, 1.30f, { .36f, .26f, .44f }, .12f, { .96f, .90f, 1.14f }, { 1.10f, 1.04f, .88f }, 1.06f }, { { 1.24f, .78f, .74f }, .92f, { .30f, .10f, .10f }, .24f, { 1.02f, .86f, .98f }, { 1.10f, .96f, .88f }, 1.04f },
    { { 1.22f, .94f, .74f }, 1.04f, { .34f, .22f, .16f }, .16f, { .96f, .90f, 1.04f }, { 1.12f, 1.00f, .86f }, 1.06f }, { { .92f, .98f, 1.16f }, 1.10f, { .40f, .24f, .14f }, .17f, { .88f, .96f, 1.12f }, { 1.14f, 1.00f, .84f }, 1.06f },
    { { .74f, 1.20f, .96f }, 1.34f, { .14f, .36f, .26f }, .20f, { .86f, 1.06f, 1.02f }, { 1.02f, 1.06f, .92f }, 1.10f }, { { 1.06f, .96f, .98f }, 1.02f, { .30f, .24f, .24f }, .14f, { .96f, .94f, 1.04f }, { 1.10f, .99f, .92f }, .98f } };
void arMasm(float dt) { static float k = 0; static Ar8 a = AR[0]; const int t = tipoAqui(); if (t >= 0) { const Ar8& b = AR[t]; const float q = k < .02f ? 1 : 1 - std::exp(-dt * 2); a.t = lerp(a.t, b.t, q); a.am += (b.am - a.am) * q; a.nevoa = lerp(a.nevoa, b.nevoa, q); a.fog += (b.fog - a.fog) * q; a.lo = lerp(a.lo, b.lo, q); a.hi = lerp(a.hi, b.hi, q); a.sat += (b.sat - a.sat) * q; } k = G.cur && G.cur->kind == LK_DUNGEON ? approach(k, t >= 0 ? 1.f : 0.f, dt * 1.5f) : 0; if (k < .003f) return;
    Env& e = gfx::env; const V3 m = lerp(V3(1, 1, 1), a.t * a.am, k); e.ambSky = e.ambSky * m; e.ambGround = e.ambGround * m; e.fog = lerpf(e.fog, a.fog, k); e.fogCol = lerp(e.fogCol, a.nevoa, k); e.tintLow = lerp(e.tintLow, a.lo, k); e.tintHigh = lerp(e.tintHigh, a.hi, k); e.sat = lerpf(1, a.sat, k); }
}
