// Armas da 2.0: golpes proprios de cada tipo, golpe carregado e maestria
#include "frentes.h"
#include "golpes.h"
#include "uidraw.h"
// ---------- boneco de treino ----------
static int bonecoDef = 0; static float medT = 0; static double medD = 0; static bool medOn = false;
static void criaturasA() { MonDef& d = novoMon("boneco_treino", "Boneco de Treino", AI_TURRET, 1000, 0, 0, 1, 1, 0, {}, {}); visualGente(d, [](Look& l) { l.hat = HT_STRAW; l.body = BD_RAGS; l.shirt = hex(0xc8a050); l.skin = hex(0xd8b878); l.hs = HR_NONE; }); d.snd = "wood"; d.r = .35f; bonecoDef = monId("boneco_treino"); }
static void painelA() { golpePainel(); mestrePainel(); }
static void acertouA(Mob& m, const Hit& h, float d, bool crit) { if (held().type == W_LIRA + 1 && !h.noproc && h.mine) golpeNota(); mestreAcertou(m, h, d, crit); lendaAcertou(m, h, d, crit); }
static void quadroA(float dt) { mestreTick(dt); lendaQuadro(dt); for (auto& m : G.mobs) if (m.def == bonecoDef && m.dead < 0) { m.atkCd = 9; m.awake = true; m.lost = 0; m.barT = 1; if (medOn) { medD += m.mhp - m.hp; } m.hp = m.mhp; } if (medOn) medT += dt; }
#ifndef SEM_TESTE
static void comandosA() {
    auto& c = comandosDev(); auto N = [](const vector<string>& a, size_t i, double d = 0) { return i < a.size() ? atof(a[i].c_str()) : d; };
    c["alvos"] = [=](const vector<string>& a) { /* alvos n [vida]: bonecos parados na frente do heroi, em bando; comeca a medir */ for (auto& m : G.mobs) if (hostile(m)) { m.hp = 0; m.dead = 9; m.gone = true; } const int n = (int)N(a, 1, 1); static const float px[5] = { 0, -.75f, .75f, -.4f, .4f }, pz[5] = { 0, .75f, .75f, 1.6f, 1.6f }; for (int i = 0; i < n && i < 5; i++) { Mob& m = spawnMob(bonecoDef, P.p + V3(px[i], 0, (float)N(a, 4, 2.0) + pz[i]), 1); m.hp = m.mhp = (float)N(a, 2, 1e6); m.arm = (float)N(a, 3, 0); m.an.spawn = 1; m.awake = true; } medOn = true; medT = 0; medD = 0; };
    c["clareira"] = [=](const vector<string>& a) { /* tira arvore e mato em volta: campo limpo para medir e fotografar */ Layer& l = *G.cur; const int R = (int)N(a, 1, 7), X = ifloor(P.p.x), Z = ifloor(P.p.z); for (int z = Z - R; z <= Z + R; z++) for (int x = X - R; x <= X + R; x++) if (l.in(x, z) && l.obj[l.idx(x, z)]) { l.obj[l.idx(x, z)] = 0; l.touch(x, z, 3); } };
    c["passo"] = [=](const vector<string>& a) { /* o proximo golpe e o de numero n da sequencia */ golpePassoTeste(held().type - 1, (int)N(a, 1)); };
    c["mestre"] = [=](const vector<string>& a) { mestreTeste((int)N(a, 1, 10)); };
    c["placar"] = [=](const vector<string>& a) { const Item& h = held(); logf("placar %-16s x%s dps %7.2f  por dano base %6.3f  (dano %.1f ritmo %.2f) em %.1fs", h.type ? wdef(h.type - 1).name : "nada", a.size() > 1 ? a[1].c_str() : "1", medD / std::max(.1f, medT), medD / std::max(.1f, medT) / std::max(.01f, weaponDmg() / std::max(.01f, h.type ? wdef(h.type - 1).dmg : 1.f)), weaponDmg(), h.spd, medT); medOn = false; };
}
#endif
static void objetosA() {
    paginas().push_back({ "Armas", ui::SP_SWORD, mestrePagina });
#ifndef SEM_TESTE
    comandosA();
#endif
}
Frente frenteArmas() { Frente f; f.nome = "armas"; f.criaturas = criaturasA; f.quadro = quadroA; f.painel = painelA; f.zera = [] { mestreZera(); lendaZera(); }; f.io = mestreIo; f.acertou = acertouA; f.morreu = mestreMorreu; f.rolou = [](bool p) { mestreRolou(p); lendaRolou(p); }; f.desenha = lendaDesenha; f.apanhou = lendaApanhou;
    f.objetos = objetosA;
    return f; }
