// Menu livre: os poderes que valem em qualquer lugar, os atalhos F2 a F8 e o que o menu faz com o mundo. As telas ficam em ui_livre.cpp
#include "avisos.h"
#include "game.h"
#include "input.h"
namespace livre {
Poderes on; static int voltaL = -1, esperaNpc = -1, esperaCamada = 0, esperaCena = 0; static V3 voltaP; static string voltaNome; static vector<int> trazidos; // moradores tirados da rotina, por id
void zera() { on = Poderes(); voltaL = -1; esperaNpc = -1; esperaCena = 0; voltaNome.clear(); trazidos.clear(); }
bool usado() { return G.conta[9] > 0; } // esta jornada ja abriu o menu: os atalhos valem
float vel() { static const float v[] = { 1, 1.5f, 2, 3, 5 }; return v[clampT(on.vel, 0, 4)]; }
bool algum() { return on.deus || on.mata || on.pronto || on.fantasma || on.gratis || on.hora || on.clima || on.calma || on.vazio || on.luz || on.obra || on.vel; }
void abre() { // na primeira vez guarda uma copia da jornada como ela estava
    if (!usado()) { if (!copiaInfo().ok) copiaGuarda(); G.conta[9] = 1; } ui::open(SC_LIVRE);
}
// ---------- poderes ----------
bool pousa() { // sai do modo que atravessa paredes: precisa de chao livre por perto
    Layer& l = *G.cur; const int x = ifloor(P.p.x), z = ifloor(P.p.z); P.pvel = P.push = V3(); if (freeSpot(l, x, z) || (isWater(l.g(x, z)) && !l.b(x, z) && !l.o(x, z))) { if (solidAt(l, P.p.x, P.p.z, groundY(l, x, z), .30f)) { V3 o = P.p; if (cabeEm(l, o, .30f)) P.p = V3(o.x, P.p.y, o.z); } on.fantasma = false; return true; }
    Rng r(grng.next()); V3 q; for (float R : { 1.5f, 3.f, 6.f, 12.f, 25.f, 50.f, 90.f }) if (nearFree(l, P.p, 0, R, r, q)) { P.p = V3(q.x, P.p.y, q.z); on.fantasma = false; return true; } return false;
}
void liga(bool& v, const char* nome) {
    v = !v; if (&v == &on.fantasma && !v) { v = true; if (!pousa()) { toast("Não há chão livre por aqui. Ande mais um pouco"); snd::ui("deny"); return; } } if (&v == &on.deus) { G.cheat = v; if (v) P.dead = -1; } if (&v == &on.fantasma && v) { P.fish = 0; P.swimming = false; }
    toast(string(nome) + (v ? ": ligado" : ": desligado")); snd::ui(v ? "jewel" : "tick", .5f, v ? 1.2f : .8f); recalcStats();
}
int elimina(float raio) { // golpe final do jogador: conta como vitoria e solta os achados
    int n = 0; for (size_t i = 0; i < G.mobs.size(); i++) { Mob& m = G.mobs[i]; if (!hostile(m) || critter(m) || m.gone || distXZ(m.p, P.p) > raio) continue; m.inv = 0; Hit h; h.dmg = m.hp * 50 + 1e6f; h.from = P.p; h.noproc = true; hurtMob(m, h); n++; } return n;
}
int some() { int n = 0; for (auto& m : G.mobs) if (!m.pet && !m.gone) { m.gone = true; n++; } G.bossMob = 0; if (G.event == EV_RAID) { G.event = EV_NONE; G.raidLeft = 0; } return n; }
int traz(int def, int nivel, int n, bool elite) {
    if (def <= 0 || def >= (int)mons.size()) return 0; const MonDef& d = mons[def]; Rng r(grng.next()); V3 q;
    if (d.fl & MF_BOSS) { if (G.bossMob) return 0; if (!nearFree(*G.cur, P.p, 4, 7, r, q) && !nearFree(*G.cur, P.p, 1.5f, 10, r, q)) return 0; G.bossItem = 0; snd::ui("bossroar"); fx::shake(1); fx::tele(0, q, 0, 2.2f, 0, 1.6f, hex(0xff3020)); G.wxT = std::max(G.wxT, 60.f);
        later(1.6f, [=] { if (G.bossMob) return; Mob& m = spawnMob(def, q, nivel > 0 ? nivel : std::max(mons[def].lvl, curLevel())); m.boss = true; m.awake = true; m.arena = q; m.patT = 1.2f; G.bossMob = m.id; avisos::faixaJa(m.D().name, m.D().lore, hex(0xff7060)); fx::burst(q + V3(0, 1, 0), 60, hex(0xffa060), hex(0x801010), 7, 4, .9f, PT_PUFF, true); fx::shake(1); }); return 1; }
    int k = 0; for (int i = 0; i < n; i++) { const float a = i * TAU / std::max(1, n) + P.yaw, R = 3.f + (n > 4 ? 1.2f : 0); if (!nearFree(*G.cur, P.p + V3(std::sin(a) * R, 0, std::cos(a) * R), 0, 2.5f, r, q) && !nearFree(*G.cur, P.p, 1, 6, r, q)) continue; Mob& m = spawnMob(def, q, nivel > 0 ? nivel : curLevel(), elite); if (d.fl & MF_LIVESTOCK) { m.stock = true; m.home = q; m.homeR = 4; } fx::smoke(q + V3(0, .4f, 0), 5, .7f); k++; } if (k) snd::ui("warp", .3f, 1.5f); return k;
}
void esvazia() { for (int i = HOT; i < (int)P.inv.size(); i++) if (!P.inv[i].fav) P.inv[i] = Item(); recalcStats(); }
// ---------- viagens ----------
static string ondeEstou() { if (G.cur->kind != LK_SURFACE && G.cur->kind != LK_CAVE) return G.cur->name; for (auto& t : G.W.towns) if (t.layer == P.layer && std::hypot(t.x - P.p.x, t.z - P.p.z) < t.r) return t.name; return regionName(curReg()); }
void vai(int camada, V3 p, const string& nome) {
    if (G.transF || P.dead >= 0) return; if (P.layer != LID_ARENA) { voltaL = P.layer; voltaP = P.p; voltaNome = ondeEstou(); } corridaZera(); esperaNpc = -1; esperaCena = 0; if (montado() && camada > 0) desmonta(false); auto it = G.layers.find(camada); if (p.x >= 0 && it != G.layers.end() && !freeSpot(*it->second, ifloor(p.x), ifloor(p.z))) { V3 q; for (float R : { 3.f, 8.f, 20.f, 50.f, 120.f }) if (nearFree(*it->second, V3(p.x, groundY(*it->second, clampT(ifloor(p.x), 0, it->second->w - 1), clampT(ifloor(p.z), 0, it->second->h - 1)), p.z), 0, R, grng, q)) { p = q; break; } } ui::close(); P.iframe = std::max(P.iframe, 2.f); teleportTo(camada, p, nome);
}
bool volta(string* onde) { if (onde) *onde = voltaNome; return voltaL >= 0; }
void voltaAgora() { if (voltaL < 0) { toast("Ainda não há lugar para voltar"); snd::ui("deny"); return; } const int c = voltaL; const V3 p = voltaP; const string n = voltaNome; vai(c, p, n); }
static bool juntoDaCena(V3& q) { const V3 e = estradaOnde(); for (float R : { 5.f, 9.f, 14.f }) if (nearFree(*G.cur, e, R - 2, R, grng, q)) return true; return false; }
void encontro(int k, const string& nome) { // sem estrada boa por perto, procura uma longe das cidades, de preferencia na mesma regiao
    V3 q; if (P.layer == 0) { estradaTeste(k, -1); if (estrada().tipo == k && juntoDaCena(q)) { vai(0, q, nome); return; } } const Layer& l = *G.layers[0]; const int reg = P.layer == 0 ? curReg() : -1;
    for (int t = 0; t < 600000; t++) { const int x = grng.i(40, l.w - 41), z = grng.i(40, l.h - 41); if (!(l.flag[l.idx(x, z)] & CF_ROAD) || (t < 300000 && reg >= 0 && l.reg(x, z) != reg) || !freeSpot(l, x, z)) continue; bool ok = true; for (auto& w : G.W.towns) if (!w.layer && std::hypot(w.x - x, w.z - z) < w.r + 70) ok = false; if (!ok) continue; vai(0, V3(x + .5f, 0, z + .5f), nome); esperaCena = k; return; }
    toast("Não achei estrada para esse encontro");
}
void revela(int camada) { auto it = G.layers.find(camada); if (it == G.layers.end()) return; Layer& l = *it->second; for (auto& f : l.flag) f |= CF_SEEN; std::fill(l.sdirty.begin(), l.sdirty.end(), 1); for (auto& p : G.W.pois) if (p.layer == camada) p.seen = true; for (auto& t : G.W.towns) if (t.layer == camada) t.seen = true; }
void aprendeTudo() { std::fill(G.codex.begin(), G.codex.end(), 1); std::fill(G.bestiary.begin(), G.bestiary.end(), 1); std::fill(G.itemSeen.begin(), G.itemSeen.end(), 1); if (G.unicos.size() < uniques.size()) G.unicos.resize(uniques.size(), 0); std::fill(G.unicos.begin(), G.unicos.end(), 1); for (auto& n : G.npcs) if (n.par >= 0) n.met = true; }
// ---------- gente ----------
static void devolve(Npc& n) { n.path.clear(); n.p = n.goal = n.home; n.st = -1; n.inside = false; n.spot = -1; }
void trazNpc(int i) {
    Npc& n = G.npcs[i]; const int casa = n.town >= 0 ? G.W.houses[n.house].layer : n.layer; if (G.cur->id != casa) { toast(n.name + (casa == 0 ? " só anda na superfície" : " não sai de Karak Fundo")); snd::ui("deny"); return; }
    if (n.layer != casa) { n.layer = casa; n.hin = -1; } Rng r(grng.next()); V3 q; if (!nearFree(*G.cur, P.p + fwd(P.yaw) * 1.4f, 0, 1.2f, r, q) && !nearFree(*G.cur, P.p, .8f, 4, r, q)) { toast("Falta espaço por aqui"); return; }
    n.p = n.goal = q; n.path.clear(); n.inside = false; n.hin = -1; n.spot = -1; if (n.st < 0) n.st = 2; n.stT = 40; n.tenta = 40; n.yaw = std::atan2(P.p.x - q.x, P.p.z - q.z); fx::smoke(q + V3(0, .5f, 0), 6, .7f); snd::ui("warp", .3f, 1.4f); if (std::find(trazidos.begin(), trazidos.end(), n.id) == trazidos.end()) trazidos.push_back(n.id);
}
void vaiNpc(int i) {
    const Npc& n = G.npcs[i]; const int id = n.id; if (n.town >= 0) { const House& h = G.W.houses[n.house]; vai(h.layer, V3(h.dx + .5f, 0, h.dz + 1.2f), n.name); esperaCamada = h.layer; } else if (n.town == -2) { if (G.merchTown < 0 || G.merchTown >= (int)G.W.towns.size()) { toast(n.name + " está na estrada hoje. Volta em um ou dois dias"); return; } const Town& t = G.W.towns[G.merchTown]; vai(t.layer, V3(t.x + 10.f, 0, t.z + 8.f), n.name); return; } else { vai(n.layer, n.p + V3(0, 0, 1.5f), n.name); return; }
    esperaNpc = id;
}
// ---------- a cada quadro ----------
void atalho(int k) {
    switch (k) {
    case 2: liga(on.deus, "Invencível"); break; case 3: liga(on.fantasma, "Atravessar tudo"); break;
    case 4: { on.vel = (on.vel + 1) % 5; static const char* v[] = { "normal", "uma vez e meia", "o dobro", "o triplo", "cinco vezes" }; toast(string("Velocidade: ") + v[on.vel]); snd::ui("tick", .6f, 1 + on.vel * .1f); break; }
    case 5: liga(on.mata, "Golpe fatal"); break; case 6: { const int n = elimina(24); toast(n > 1 ? fmt("%d criaturas a menos", n) : n ? string("Uma criatura a menos") : string("Ninguém hostil por perto")); break; }
    case 7: voltaAgora(); break; case 8: liga(on.limpa, "Tela limpa"); break; }
}
void tick(float dt) {
    if (G.scr == SC_NONE && In.atalho && usado() && P.dead < 0 && !G.transF && !G.cena) atalho(In.atalho); (void)dt;
    if (on.deus && P.dead < 0) { G.cheat = true; P.hp = P.st.mhp; for (auto& t : P.s.t) t = 0; for (int b : { BF_VENENO, BF_FOGO, BF_GELO, BF_LENTO }) if (P.bt[b] > 0) { P.bt[b] = 0; P.bl[b] = 0; } }
    if (on.pronto) { P.abCd[0] = P.abCd[1] = 0; P.rollCd = P.drinkCd = P.curaCd = P.timeCd = 0; } if (on.gratis && P.coins < 1000000) P.coins = 1000000;
    if (esperaNpc >= 0 && !G.transF && G.scr == SC_NONE) { const int id = esperaNpc; esperaNpc = -1; if (G.cur->id == esperaCamada) for (size_t i = 0; i < G.npcs.size(); i++) if (G.npcs[i].id == id) { trazNpc((int)i); break; } }
    if (esperaCena && !G.transF && G.scr == SC_NONE) { const int k = esperaCena; esperaCena = 0; V3 q; estradaTeste(k, -1); if (P.layer == 0 && estrada().tipo == k) { if (distXZ(estradaOnde(), P.p) > 12 && juntoDaCena(q)) gotoLayer(0, q); } else toast("O encontro não coube nesta estrada. Tente de novo"); }
    for (size_t k = 0; k < trazidos.size();) { Npc* n = nullptr; for (auto& q : G.npcs) if (q.id == trazidos[k]) n = &q; const bool longe = !n || n->layer != G.cur->id || distXZ(n->p, P.p) > 45; if (!longe) { k++; continue; } if (n && n->hin < 0 && n->town >= 0 && !G.transF) devolve(*n); if (!G.transF) trazidos.erase(trazidos.begin() + k); else k++; } // longe dos olhos, cada um volta para a propria rotina
}
}
