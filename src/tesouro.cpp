// Caca ao tesouro: o mapa vira um X no mundo; tres golpes de pa, sobe um bau e, as vezes, os antigos donos
#include "avisos.h"
#include "game.h"
#include "saque.h"
#include "gen.h"
#include "chars.h"
#include "gfx.h"
#include "objs.h"
#include "tex.h"
#include "input.h"
namespace {
int cavando = -1; float cavT = 0; const float CAVA = 2.65f;
V3 meio(const Mapa& m) { return V3(m.x + .5f, floorAt(*G.cur, m.x + .5f, m.z + .5f), m.z + .5f); }
bool chaoBom(const Layer& l, int x, int z) { if (!l.in(x - 3, z - 3) || !l.in(x + 3, z + 3)) return false; const int lv = l.L(x, z); for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) { const int X = x + i, Z = z + j; if (!freeSpot(l, X, Z) || l.L(X, Z) != lv || isLiquid(l.g(X, Z)) || (l.flag[l.idx(X, Z)] & (CF_SAFE | CF_ROAD | CF_MINE))) return false; if (std::abs(i) < 2 && std::abs(j) < 2 && l.o(X, Z)) return false; } return true; }
void desenterra(int k) {
    const Mapa m = G.mapas[k]; G.mapas.erase(G.mapas.begin() + k); Layer& l = *G.cur; const V3 c = meio(m); if (l.o(m.x, m.z)) removeObj(l, m.x, m.z); if (!saque::tesouroSobe(l, m.x, m.z, m.tier, m.reg)) { placeObj(l, m.x, m.z, objId("bau_t")); TileEnt e; e.kind = TE_CHEST; e.a = m.tier; e.b = m.reg; l.ents[l.idx(m.x, m.z)] = e; }
    if (distXZ(P.p, c) < 1.f) { V3 u = distXZ(P.p, c) > .05f ? norm(V3(P.p.x - c.x, 0, P.p.z - c.z)) : V3(0, 0, 1); for (int i = 0; i < 8; i++) { const float a = std::atan2(u.x, u.z) + (i & 1 ? 1 : -1) * ((i + 1) / 2) * .8f; const V3 q = c + fwd(a) * 1.05f; if (freeSpot(l, ifloor(q.x), ifloor(q.z))) { P.p.x = q.x; P.p.z = q.z; break; } } }
    G.conta[7]++; banner("Tesouro!", "A pá bateu em madeira", hex(0xffd890)); snd::ui("levelup"); snd::play("woodbreak", c, .7f, .8f); fx::ring(c, 1.5f, hex(0xffd070)); fx::flash(c + V3(0, .8f, 0), hex(0xffc860), 5, .5f); fx::burst(c + V3(0, .3f, 0), 22, hex(0x7a5a3c), hex(0x3a2a1e), 3.6f, 4, .8f); fx::burst(c + V3(0, .5f, 0), 14, hex(0xffe080), hex(0xff9030), 3, 2.5f, .8f, PT_STAR, true); fx::shake(.25f); gainXp(SK_COLETA, 18.f + m.tier * 6);
    const int lv = std::max(1, levelAt(c.x, c.z)); if (G.conta[7] > 1 && grng.chance(.5f)) { int n = 0; for (int i = 0; i < 2 + (lv >= 6) + (lv >= 13); i++) { V3 q; if (!nearFree(l, c, 2.4f, 4.6f, grng, q)) continue; Mob& b = spawnMob(monId("pirata"), q, lv, i == 0 && lv >= 8); b.awake = true; b.an.spawn = 0; b.yaw = std::atan2(P.p.x - q.x, P.p.z - q.z); n++; } if (n) { later(.7f, [] { toast("Os antigos donos ouviram a pá"); snd::ui("bone", .8f, .8f); }); } }
}
}
bool tesouroAbre() { // verdadeiro se o mapa foi gasto
    vector<Poi*> v; for (auto& p : G.W.pois) if (p.a == 1 && !p.seen) v.push_back(&p); const V3 eu = G.cur->id == 0 ? P.p : G.cur->exitLayer == 0 ? G.cur->exitPos : G.W.spawn;
    if (!v.empty() && (G.mapas.size() >= 4 || grng.chance(.30f))) { Poi* b = v[0]; for (auto* p : v) if (p->layer == 0 && std::hypot(p->x - eu.x, p->z - eu.z) < std::hypot(b->x - eu.x, b->z - eu.z)) b = p; b->seen = true; avisos::noticia("O mapa mostra um grande segredo: " + b->name); snd::ui("page"); return true; }
    if (G.mapas.size() >= 4) { toast("Quatro mapas abertos já é teimosia. Desenterre um antes"); return false; } auto it = G.layers.find(0); if (it == G.layers.end()) return false; Layer& l = *it->second;
    const int rx = clampT(ifloor(eu.x), 0, l.w - 1), rz = clampT(ifloor(eu.z), 0, l.h - 1), teto = std::max(4, regionLevel(l.reg(rx, rz), 0) + 3) + G.emberCount();
    for (int t = 0; t < 9000; t++) { const float a = grng.f(0, TAU), d = grng.f(70, 260 + t * .08f); const int x = ifloor(eu.x + std::cos(a) * d), z = ifloor(eu.z + std::sin(a) * d); if (!l.in(x, z)) continue; const int reg = l.reg(x, z); if (reg == R_MAR || regionLevel(reg, 0) > teto || !chaoBom(l, x, z)) continue; bool perto = false; for (auto& c : G.W.towns) if (c.layer == 0 && std::hypot(c.x - x, c.z - z) < c.r + 16) perto = true; for (auto& o : G.mapas) if (std::hypot(o.x - x, o.z - z) < 40) perto = true; for (auto& p : G.W.pois) if (p.layer == 0 && std::hypot(p.x - x, p.z - z) < 12) perto = true; if (perto) continue;
        Mapa m; m.x = x; m.z = z; m.reg = reg; m.tier = std::max(1, regionTier(regSup(reg), 0) + 1); m.pista = grng.i(0, 3); G.mapas.push_back(m); /* terra remexida: sem capim em cima do X */ for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { u8& g = l.gnd[l.idx(x + i, z + j)]; if (g == G_GRASS || g == G_GRASS_DARK || g == G_GRASS_SWAMP || g == G_GRASS_DRY || g == G_GRASS_DEAD || g == G_GRASS_ASTRAL || g == G_LEAVES || g == G_MYCEL || g == G_GRASS_CEU || g == G_GRASS_RUBRO || g == G_PETALA) g = G_DIRT; } l.touch(x, z); banner("Mapa do tesouro", "Um X novo apareceu no seu mapa", hex(0xffd890)); snd::ui("page"); return true; }
    toast("A tinta borrou. Tente ler o mapa em outro lugar"); return false;
}
string tesouroPista(const Mapa& m) {
    static const char* D[8] = { "a leste","a sudeste","ao sul","a sudoeste","a oeste","a noroeste","ao norte","a nordeste" }; const Town* t = nullptr; float b = 1e9f; for (auto& c : G.W.towns) if (c.layer == 0) { const float d = std::hypot(c.x - m.x, c.z - m.z); if (d < b) { b = d; t = &c; } } if (!t) return "Um X, e só."; const int k = ((int)std::lround(std::atan2((float)(m.z - t->z), (float)(m.x - t->x)) / (PIF / 4)) + 8) % 8; const string onde = fmt("%d passos %s %s%s", (int)std::lround(b / 10) * 10, D[k], t->name[0] == 'O' ? "do " : "de ", t->name.c_str()), reg = regionName(m.reg);
    int agua = 0, rua = 0, mato = 0; auto it = G.layers.find(0); if (it != G.layers.end()) { const Layer& l = *it->second; for (int j = -9; j <= 9; j++) for (int i = -9; i <= 9; i++) if (l.in(m.x + i, m.z + j)) { agua += isLiquid(l.g(m.x + i, m.z + j)); rua += (l.flag[l.idx(m.x + i, m.z + j)] & CF_ROAD) != 0; mato += !freeSpot(l, m.x + i, m.z + j); } } const string cenario = agua > 6 ? "perto da água" : rua > 3 ? "à vista da estrada" : mato > 45 ? "no meio do mato" : "em campo aberto";
    switch (m.pista) { case 0: return "“" + reg + ". " + onde + ", " + cenario + ". Se achar minhocas, está quase.”"; case 1: return "“Enterrei " + cenario + ", " + onde + ". Contei os passos com sede, então arredonde.”"; case 2: return "“É " + onde + ", " + cenario + ". Se alguém perguntar, você está plantando nabos.”"; default: return "“" + reg + ", " + cenario + ". " + onde + ". A pá é por sua conta.”"; }
}
void tesouroZera() { cavando = -1; cavT = 0; }
bool tesouroCavando() { return cavando >= 0; }
float tesouroTempo() { return cavT * 3.125f; }
int tesouroPerto() { if (cavando >= 0 || !G.cur || G.cur->id != 0 || P.dead >= 0) return -1; for (size_t i = 0; i < G.mapas.size(); i++) if (std::hypot(G.mapas[i].x + .5f - P.p.x, G.mapas[i].z + .5f - P.p.z) < 1.45f) return (int)i; return -1; }
void tesouroCava() { const int k = tesouroPerto(); if (k < 0) return; if (montado()) desmonta(false); cavando = k; cavT = 0; const V3 c = meio(G.mapas[k]); if (distXZ(P.p, c) > .15f) P.yaw = std::atan2(c.x - P.p.x, c.z - P.p.z); P.act = 0; P.atkT = -1; }
void tesouroTick(float dt) {
    if (cavando < 0) return; if (!G.cur || G.cur->id != 0 || cavando >= (int)G.mapas.size() || P.dead >= 0 || len(V3(In.mv.x, 0, In.mv.y)) > .35f || P.rollT >= 0 || P.atkT >= 0 || P.fish || montado()) { cavando = -1; return; }
    const float t0 = cavT; cavT += dt; const V3 c = meio(G.mapas[cavando]); for (int k = 0; k < 3; k++) { const float q = .63f + k * .838f; if (t0 < q && cavT >= q) { snd::play("dig", c, .8f, .9f + k * .08f); fx::burst(c + V3(0, .15f, 0), 12, hex(0x7a5a3c), hex(0x3a2a1e), 2.8f, 3.6f, .6f); fx::chao(c, V3(), 6, 1.4f); fx::shake(.08f); } } if (cavT >= CAVA) { const int k = cavando; cavando = -1; desenterra(k); }
}
void tesouroPa(const M4& mao) { static int pa = -1; if (pa < 0) { WLook w; w.type = W_PA; w.m1 = hex(0x8a90a0); w.h1 = hex(0xc4cad8); w.m2 = hex(0xa8864a); pa = gfx::addMesh(weaponMesh(w).v); } const M4 h = mao * M4::S(.9f); gfx::model(pa, &h, 1); }
void tesouroDesenha() {
    if (!G.cur || G.cur->id != 0 || G.mapas.empty()) return; static int marca = -1, monte = -1; if (marca < 0) {
        MB m; m.mat(MC_SOFT).tex(0).col(0x54402e).ell({ 0,.02f,0 }, { 1.02f,.17f,.84f }, 14, 6); m.col(0x453324).ell({ -.72f,.02f,.46f }, { .30f,.13f,.24f }, 8, 5).ell({ .62f,.02f,.54f }, { .24f,.10f,.20f }, 8, 5); m.tex(MT_CLOTH).col(0xb83028); for (int s = -1; s <= 1; s += 2) m.push().T(0, .19f, 0).RY(s * .785f).box({ 0,0,0 }, { 1.50f,.05f,.26f }).pop();
        m.mat(MC_DEFAULT).tex(MT_LOG).col(0x6a4a30).cyl({ .92f,0,-.52f }, { 1.00f,1.36f,-.55f }, .050f, .040f, 6); m.tex(MT_CLOTH).col(0xb83028).tri({ 1.00f,1.33f,-.55f }, { .98f,.93f,-.55f }, { 1.58f,1.10f,-.52f }).tri({ .98f,.93f,-.55f }, { 1.00f,1.33f,-.55f }, { 1.58f,1.10f,-.52f }); marca = gfx::addMesh(m.v);
        MB t; t.mat(MC_SOFT).tex(0).col(0x5e4632).ell({ 0,0,0 }, { .40f,.26f,.34f }, 10, 6); t.col(0x4a3626).ell({ .22f,0,.12f }, { .24f,.16f,.20f }, 8, 5); monte = gfx::addMesh(t.v); }
    for (size_t i = 0; i < G.mapas.size(); i++) { const V3 c = meio(G.mapas[i]); if (!gfx::visible(c, 2)) continue; const float yaw = (hash2(G.mapas[i].x, G.mapas[i].z, 5) % 100) * .006f - .3f; gfx::inst(marca, c, yaw, 1); if (cavando == (int)i) { const float k = std::min(1.f, cavT / CAVA); gfx::inst(monte, c + V3(-1.05f, 0, .35f), yaw, .35f + .65f * k); } else if (grng.chance(G.dt * .9f)) fx::add(c + V3(grng.f(-.4f, .4f), .15f, grng.f(-.3f, .3f)), V3(0, .35f, 0), .8f, 3.4f, hex(0xffe8a0), hex(0xc07020), PT_STAR, true); }
}
