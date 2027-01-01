// O que so existe nas regioes novas. Ilhas Partidas: correntes que lancam o heroi de uma ilha a outra, nuvem que nao segura ninguem e devolve o que cai.
// Jardim Carmesim: rosas que brotam onde as criaturas caem e a fonte que troca vida por forca. Nada daqui vai para a gravacao.
#include "game.h"
#include "gen.h"
#include "art.h"

// ---------- vento ----------
static struct Voo { bool on = false; V3 a, b, d; float t = 0, dur = 1, alt = 2; } voo; static V3 boca(-99, 0, -99), firme(-1, 0, -1); static int firmeL = -1;
static fx::Part& sopro(V3 p, V3 v, float life, float size = 2.4f) { fx::Part& q = fx::add(p, v, life, size, hex(0xe0fffa), hex(0x60d0c4), PT_SQ, true); q.drag = .6f; return q; }
static bool pisa(const Layer& l, int x, int z) { if (!l.in(x, z)) return false; const u32 i = l.idx(x, z); const int g = l.gnd[i]; return !l.blk[i] && g != G_VOID && g != G_LAVABED && g != G_DEEPBED; }
static V3 pouso(Layer& l, int tx, int tz, V3 d) { // uns passos alem da outra boca, em chao firme e da mesma altura
    const int L0 = l.L(tx, tz); const float y0 = std::atan2(d.x, d.z); for (float r : { 1.75f, 1.4f, 2.2f, 1.1f }) for (int k = 0; k < 9; k++) { const float a = y0 + ((k + 1) / 2) * (k & 1 ? .42f : -.42f), x = tx + .5f + std::sin(a) * r, z = tz + .5f + std::cos(a) * r; const int X = ifloor(x), Z = ifloor(z); if (!pisa(l, X, Z) || std::abs(l.L(X, Z) - L0) > 1 || solidAt(l, x, z, (float)l.L(X, Z), .30f)) continue; return V3(x, (float)l.L(X, Z), z); } return V3(tx + .5f, (float)L0, tz + .5f);
}
bool ventoNoAr() { return voo.on; }
float ventoAltura(float& vy) { const float u = clampf(voo.t); vy = 1 - 2 * u; return lerpf(voo.a.y, voo.b.y, u) + 4 * u * (1 - u) * voo.alt; }
bool ventoLeva(float dt) { // verdadeiro enquanto o heroi vai pelo ar
    Layer& l = *G.cur; if (!voo.on) {
        if (l.kind != LK_SURFACE || P.dead >= 0 || G.transF || G.cena || P.act == 9 || P.fish || livre::on.fantasma || montariaVoando()) return false; if (boca.x > 0 && distXZ(P.p, boca) > 1.2f) boca.x = -99; const int cx = ifloor(P.p.x), cz = ifloor(P.p.z); const TileEnt* e = nullptr; int bx = 0, bz = 0;
        for (int j = -1; j <= 1 && !e; j++) for (int i = -1; i <= 1 && !e; i++) if (const TileEnt* q = l.ent(cx + i, cz + j)) if (q->kind == TE_VENTO && std::hypot(cx + i + .5f - P.p.x, cz + j + .5f - P.p.z) < .70f) { e = q; bx = cx + i; bz = cz + j; }
        if (!e || boca.x > 0 || !l.in(e->a, e->b)) return false; const V3 m(bx + .5f, 0, bz + .5f), p(e->a + .5f, 0, e->b + .5f); V3 d = p - m; d.y = 0; const float D = len(d); if (D < .5f) return false; d = d * (1 / D); voo = Voo(); voo.on = true; voo.a = P.p; voo.b = pouso(l, e->a, e->b, d); voo.d = norm(V3(voo.b.x - P.p.x, 0, voo.b.z - P.p.z)); voo.dur = clampf(.66f + D * .036f, .85f, 1.5f); voo.alt = 1.8f + D * .15f; boca = p; boca.x = p.x;
        cancelActions(); P.atkT = -1; P.an.atk = -1; P.rollT = -1; P.dashT = 0; P.push = V3(); snd::play("wind", P.p, 1, 1.25f); snd::play("hop", P.p, .7f, 1.1f); fx::ring(m + V3(0, P.p.y, 0), 1.3f, hex(0xa0fff0), .4f, .16f); for (int i = 0; i < 26; i++) { const float a = i * TAU / 13, R = .25f + (i % 4) * .12f; sopro(P.p + V3(std::cos(a) * R, grng.f(0.f, .5f), std::sin(a) * R), V3(-std::sin(a) * 2.6f, grng.f(3.f, 7.f), std::cos(a) * 2.6f) + voo.d * 1.5f, grng.f(.4f, .8f)); }
        static bool disse = false; if (!disse) { disse = true; toast("As correntes levam de uma ilha à outra, nos dois sentidos"); }
    }
    voo.t += dt / voo.dur; const float u = clampf(voo.t), s = u * .72f + u * u * (3 - 2 * u) * .28f; const V3 ant = P.p; P.p.x = lerpf(voo.a.x, voo.b.x, s); P.p.z = lerpf(voo.a.z, voo.b.z, s); P.pvel = (P.p - ant) * (1 / std::max(1e-4f, dt)); P.pvel.y = 0; P.yaw = angDamp(P.yaw, std::atan2(voo.d.x, voo.d.z), 12, dt); P.iframe = std::max(P.iframe, .18f); P.an.spd = damp(P.an.spd, 0, 9, dt); P.an.vf = 1; P.an.vl = 0; P.vy = 0;
    if (grng.chance(dt * 60)) sopro(P.p + grng.inSphere() * .35f + V3(0, .5f, 0), voo.d * -2.2f + V3(0, grng.f(-.3f, .6f), 0), .5f); if (grng.chance(dt * 9)) { auto& q = fx::add(P.p + grng.inSphere() * .4f + V3(0, .7f, 0), voo.d * 1.2f + V3(0, -.2f, 0), 1.4f, 7, hex(0xf4f8f4), hex(0x9ab8b4), PT_FEATHER); q.vr = grng.f(-3, 3); q.shrink = false; q.drag = .8f; }
    if (voo.t >= 1) { voo.on = false; P.p = V3(voo.b.x, voo.b.y, voo.b.z); P.sqv -= 7; P.pvel = voo.d * 3.f; fx::chao(P.p, voo.d, 9); fx::ring(P.p, 1.f, hex(0xa0fff0), .3f, .1f); snd::play("land", P.p, .7f); }
    return true;
}
// ---------- nuvem ----------
static bool segura() { return voo.on || livre::on.fantasma || montariaVoando() || montariaNuvem(); } // quem pode estar sobre a nuvem
void nuvemTick(float dt) { // ninguem fica em cima da nuvem: o vento devolve para a ultima terra firme
    Layer& l = *G.cur; const int x = ifloor(P.p.x), z = ifloor(P.p.z); if (l.kind != LK_SURFACE || P.dead >= 0) return; if (!nuvem(l, x, z)) { if (pisa(l, x, z) && !voo.on) { firme = P.p; firmeL = l.id; } return; } if (segura()) return; static float t = 0; t += dt; if (t < .12f) return; t = 0;
    V3 q = firmeL == l.id && firme.x > 0 && distXZ(firme, P.p) < 40 && pisa(l, ifloor(firme.x), ifloor(firme.z)) ? firme : V3(-1, 0, -1); if (q.x < 0) for (int R = 1; R < 60 && q.x < 0; R++) for (int k = 0; k < R * 8 && q.x < 0; k++) { const float a = k * TAU / (R * 8); const int X = x + (int)std::lround(std::cos(a) * R), Z = z + (int)std::lround(std::sin(a) * R); if (freeSpot(l, X, Z)) q = V3(X + .5f, (float)l.L(X, Z), Z + .5f); } if (q.x < 0) return;
    voo = Voo(); voo.on = true; voo.a = P.p; voo.a.y = std::max(voo.a.y, NUVEM - .5f); voo.b = q; voo.b.y = groundY(l, ifloor(q.x), ifloor(q.z)); voo.d = norm(V3(q.x - P.p.x, 0, q.z - P.p.z) + V3(.001f, 0, 0)); voo.dur = clampf(.6f + distXZ(q, P.p) * .03f, .7f, 1.6f); voo.alt = 2.4f; cancelActions(); P.atkT = -1; P.rollT = -1; P.dashT = 0; fx::smoke(P.p, 8, 1); snd::play("wind", P.p, 1, .8f); toast("A nuvem cedeu, e o vento trouxe você de volta");
}
bool nuvemDevolve(Loot& q, float dt) { // o que cai na nuvem vem planando ate o heroi
    Layer& l = *G.cur; if (q.mag || q.t < .5f || !nuvem(l, ifloor(q.p.x), ifloor(q.p.z))) return false; V3 to = P.p - q.p; to.y = 0; const float L = len(to); if (L > .05f) q.p += to * (std::min(L, dt * (2.5f + q.t * 1.5f)) / L); q.p.y = damp(q.p.y, std::max((float)NUVEM, P.p.y) + .55f + .12f * std::sin(G.t * 3 + q.p.x), 2.5f, dt); q.v = V3(); if (grng.chance(dt * 12)) sopro(q.p + grng.inSphere() * .2f, V3(0, grng.f(.4f, 1.2f), 0), .5f, 2); return true;
}
// ---------- rosas ----------
struct Rosa { V3 p; float t, cura, dano, yaw, abre; }; static vector<Rosa> rosas; static float vigor = 0;
static int rosaM(int f) { static int id[4] = { -1, -1, -1, -1 }; if (id[f] < 0) id[f] = gfx::addMesh(art::rosaViva(f).v); return id[f]; }
float rosaForca() { return vigor > 0 ? 1.12f : 1.f; }
void rosaBrota(V3 p, float cura, float dano) { if (!pisa(*G.cur, ifloor(p.x), ifloor(p.z))) return; if (rosas.size() >= 14) rosas.erase(rosas.begin()); p.y = groundY(*G.cur, ifloor(p.x), ifloor(p.z)); for (auto& r : rosas) if (distXZ(r.p, p) < .5f) { p.x += grng.f(-.5f, .5f); p.z += grng.f(-.5f, .5f); } rosas.push_back({ p, 0, cura, dano, grng.f(0, TAU), 0 }); snd::play("leaf", p, .5f, .8f); for (int i = 0; i < 7; i++) { auto& q = fx::add(p + V3(0, .2f, 0), V3(grng.f(-1.2f, 1.2f), grng.f(1.f, 2.6f), grng.f(-1.2f, 1.2f)), 1, 5, hex(0xff5070), hex(0x801428), PT_PETAL); q.grav = 2; q.vr = 4; } }
void regiaoAbate(const Mob& m) { if (critter(m) || m.stock || curReg() != R_RUBRO) return; if (m.boss || m.elite || grng.chance(.55f)) rosaBrota(m.p, m.boss ? .5f : m.elite ? .14f : .07f, 0); }
static void colhe(Rosa r) {
    healPlayer(P.st.mhp * r.cura); vigor = std::max(vigor, 7.f); snd::play("pick_herb", r.p, .8f, 1.2f); snd::play("star", r.p, .3f, .8f); fx::ring(r.p, 1.1f, hex(0xff5074), .35f, .12f); for (int i = 0; i < 14; i++) { const float a = i * TAU / 14; auto& q = fx::add(r.p + V3(0, .5f, 0), V3(std::cos(a) * 2.4f, grng.f(1.f, 2.8f), std::sin(a) * 2.4f), grng.f(.7f, 1.2f), 6.5f, i & 1 ? hex(0xff90a4) : hex(0xff2e54), hex(0x8a1028), PT_PETAL); q.grav = 2.2f; q.vr = 5; q.drag = 1; }
    if (r.dano > 0) { const V3 p = r.p; const float d = r.dano; later(.02f, [=] { areaHit(p, 1.9f, d, .8f, true, EL_BLOOD); for (int i = 0; i < 12; i++) { const float a = i * TAU / 12; fx::bolt(p + V3(0, .3f, 0), p + V3(std::cos(a) * 1.7f, .5f, std::sin(a) * 1.7f), hex(0x9a3048), .16f, .05f, false); } }); }
}
void fonteRubra(V3 p) { // oferece um quarto da vida e ganha forca
    if (P.bt[BF_FORCA] > 150) { toast("A fonte já tem o seu gosto. Aproveite o que ela deu"); return; } if (P.hp < P.st.mhp * .35f) { snd::ui("deny", .6f); toast("A fonte recusa: você mal se aguenta em pé"); return; } const float d = P.hp * .25f; P.hp -= d; P.flash = 1; fx::text(P.p + V3(0, 1.6f, 0), fmt("-%d", (int)d), hex(0xff5068), 1.2f); addBuff(BF_FORCA, 300, 2); addBuff(BF_PRESSA, 300, 1); usaGesto(US_PEGA, .8f); snd::play("drink", p, .9f, .7f); snd::play("power", P.p, .6f, .9f); fx::pillar(p + V3(0, .2f, 0), .9f, 5, hex(0xff3050), 1.f); fx::ring(P.p, 1.6f, hex(0xff3050), .6f, .2f); banner("Pacto da Fonte", "Um pouco de você ficou. Muita força veio.", hex(0xff7088)); for (int i = 0; i < 22; i++) { auto& q = fx::add(p + V3(0, 1.3f, 0), (P.p + V3(0, .9f, 0) - p - V3(0, 1.3f, 0)) * grng.f(1.f, 1.7f) + grng.inSphere() * .9f, .7f, 4, hex(0xff5068), hex(0x80101c), i % 3 ? PT_SQ : PT_PETAL, true); q.drag = .2f; }
}
// ---------- ganchos ----------
void regioesZera() { voo = Voo(); rosas.clear(); boca.x = -99; firme.x = -1; }
void regioesTick(float dt) {
    vigor = std::max(0.f, vigor - dt); nuvemTick(dt); if (vigor > 0 && grng.chance(dt * 7)) { auto& q = fx::add(P.p + V3(grng.f(-.4f, .4f), grng.f(.2f, 1.1f), grng.f(-.4f, .4f)), V3(0, .8f, 0), .8f, 5, hex(0xff6a84), hex(0x801428), PT_PETAL); q.vr = 3; }
    for (size_t i = 0; i < rosas.size();) { Rosa& r = rosas[i]; r.t += dt; if (r.t > .9f && P.dead < 0 && distXZ(r.p, P.p) < .85f && std::fabs(r.p.y - P.p.y) < 1.3f) { const Rosa c = r; rosas.erase(rosas.begin() + i); colhe(c); continue; } if (grng.chance(dt * 2)) { auto& q = fx::add(r.p + V3(grng.f(-.2f, .2f), .5f, grng.f(-.2f, .2f)), V3(0, .35f, 0), 1.1f, 2.6f, hex(0xff8a9c), hex(0xa01c34), PT_SQ, true); q.wind = .3f; } if (r.t > 22) rosas.erase(rosas.begin() + i); else i++; }
}
void regioesDesenha() {
    int luz = 0; for (auto& r : rosas) { const int f = r.t < .25f ? 0 : r.t < .55f ? 1 : r.t < .9f ? 2 : 3; const float out = smooth(0, 1.2f, 22 - r.t); gfx::inst(rosaM(f), r.p, r.yaw + .1f * std::sin(G.t * 1.3f + r.p.x), 1.15f + .05f * std::sin(G.t * 3 + r.p.z), Col(), -1, 0, 0, out); gfx::shadowBlob(r.p + V3(0, .02f, 0), .26f, .4f * out); if (f == 3 && luz++ < 5) gfx::light(r.p + V3(0, .5f, 0), V3(1.f, .22f, .32f) * (.7f * out), 2.6f, false); }
    if (G.cur->kind != LK_SURFACE) return; const int cx = ifloor(P.p.x), cz = ifloor(P.p.z); static float busca = 0; static vector<V3> bocas; static int bl = -1; if ((busca -= G.dt) <= 0 || bl != G.cur->id) { busca = .4f; bl = G.cur->id; bocas.clear(); if (G.cur->reg(clampT(cx, 0, G.cur->w - 1), clampT(cz, 0, G.cur->h - 1)) == R_CEU) for (int z = cz - 17; z <= cz + 17; z++) for (int x = cx - 24; x <= cx + 24; x++) if (const TileEnt* e = G.cur->in(x, z) && G.cur->o(x, z) ? G.cur->ent(x, z) : nullptr) if (e->kind == TE_VENTO) { V3 d(e->a - x, 0, e->b - z); bocas.push_back(V3(x + .5f, (float)G.cur->L(x, z), z + .5f)); bocas.push_back(norm(d)); } }
    for (size_t i = 0; i + 1 < bocas.size(); i += 2) { const V3 p = bocas[i], d = bocas[i + 1]; if (grng.chance(G.dt * 26)) { const float a = grng.f(0, TAU), R = grng.f(.15f, .55f); sopro(p + V3(std::cos(a) * R, 0, std::sin(a) * R), V3(-std::sin(a) * 1.6f, grng.f(1.8f, 4.2f), std::cos(a) * 1.6f) + d * .9f, grng.f(.5f, 1.f), 2.2f); } if (grng.chance(G.dt * 7)) { /* fio de vento no rumo da outra boca */ auto& q = sopro(p + V3(0, 1.1f, 0) + grng.inSphere() * .2f, d * grng.f(5.f, 8.f) + V3(0, 2.2f, 0), .9f, 2.6f); q.grav = 3.2f; q.drag = .1f; } }
}
#ifndef SEM_TESTE
string regioesConta() { return fmt("rosas %d vigor %.1f voo %d", (int)rosas.size(), vigor, (int)voo.on); }
#endif
