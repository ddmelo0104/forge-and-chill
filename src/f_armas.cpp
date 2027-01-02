// Armas da 2.0: golpes proprios de cada tipo, golpe carregado e maestria
#include "frentes.h"
#include "golpes.h"
#include "uidraw.h"
#include "uikit.h"
#include <deque>
Item randomUnique(int tier, Rng& r); /* systems.cpp */
// ---------- boneco de treino ----------
static std::unordered_map<u32, double> medQ; static int bonecoDef = 0; static float medT = 0; static double medD = 0; static bool medOn = false;
static void criaturasA() { MonDef& d = novoMon("boneco_treino", "Boneco de Treino", AI_TURRET, 1000, 0, 0, 1, 1, 0, {}, {}); visualGente(d, [](Look& l) { l.hat = HT_STRAW; l.body = BD_RAGS; l.shirt = hex(0xc8a050); l.skin = hex(0xd8b878); l.hs = HR_NONE; }); d.snd = "wood"; d.r = .35f; bonecoDef = monId("boneco_treino"); }
// quanto a arma tira por segundo, medido nos ultimos cinco segundos e escrito em cima do boneco
static struct { std::deque<std::pair<float, float>> q; float t = 0, ini = 0, fim = 0, mudo = 99, maior = 0, ult = 0; double tot = 0; } tr;
static Mob* umBoneco() { Mob* b = nullptr; for (auto& m : G.mobs) if (m.def == bonecoDef && m.dead < 0 && (!b || distXZ(m.p, P.p) < distXZ(b->p, P.p))) b = &m; return b && distXZ(b->p, P.p) < 16 ? b : nullptr; }
static void treinoBate(float d) { if (tr.mudo > 3.f) { tr.q.clear(); tr.ini = tr.t; tr.maior = 0; tr.tot = 0; } tr.mudo = 0; tr.fim = tr.t; tr.ult = d; tr.maior = std::max(tr.maior, d); tr.tot += d; tr.q.push_back({ tr.t, d }); }
static void treinoQuadro(float dt) { tr.t += dt; tr.mudo += dt; while (!tr.q.empty() && tr.q.front().first < tr.t - 5.f) tr.q.pop_front(); }
static void treinoPainel() {
    if (G.scr != SC_NONE || G.cena || P.dead >= 0) return; const Mob* b = umBoneco(); if (!b) return; using namespace ui; double s = 0; for (auto& q : tr.q) s += q.second; const float dur = clampf(tr.t - tr.ini, 1.f, 5.f); const bool on = tr.mudo < 3.f && !tr.q.empty();
    const string l2 = tr.maior > 0 ? fmt("último %.0f, maior %.0f", tr.ult, tr.maior) : string("Bata para medir"); const float w = std::max(118, textW(l2) + 18), h = 36, x = 8, y = VH - h - 8; /* no canto livre da tela, para nao cobrir a luta */ panel(x, y, w, h, P_TIP, Col(255, 255, 255, 225));
    if (!on && tr.maior <= 0) { text(x + w / 2, y + 4, "Boneco de treino", hex(0xffd878), F_BODY, 1); text(x + w / 2, y + 17, l2, hex(0xc8b8a4), F_BODY, 1); return; }
    text(x + w / 2, y + 4, fmt(on ? "%.0f por segundo" : "média de %.0f por segundo", on ? s / dur : tr.tot / std::max(1.f, tr.fim - tr.ini)), on ? hex(0xffd878) : hex(0xc8b090), F_BODY, 1); text(x + w / 2, y + 17, l2, hex(0xc8b8a4), F_BODY, 1);
}
static void tiraBonecos() { for (auto& m : G.mobs) if (m.def == bonecoDef) { if (m.dead < 0) fx::burst(m.p + V3(0, .6f, 0), 12, hex(0xe0c070), hex(0x806030), 3, 3, .5f, PT_LEAF, false); m.hp = 0; m.dead = 9; m.gone = true; } tr = {}; }
static void poeBonecos(int n) {
    tiraBonecos(); const float a = P.yaw; static const float off[3] = { 0, -1.05f, 1.05f }; int k = 0; for (int i = 0; i < n; i++) { V3 q; Rng r(grng.next()); const V3 f = fwd(a), l(f.z, 0, -f.x), c = P.p + f * (2.2f + (i ? .5f : 0.f)) + l * off[i % 3]; if (!nearFree(*G.cur, c, 0, 1.2f, r, q)) continue; Mob& m = spawnMob(bonecoDef, q, 1); m.hp = m.mhp = 1e6f; m.arm = 0; m.awake = true; m.noDrop = true; m.an.spawn = 1; m.yaw = a + PIF; fx::dust(q, 6); k++; }
    snd::play("woodbreak", P.p, .5f, 1.3f); toast(k ? "Palha nova, sem rancor. Pode bater" : "Sem espaço aqui. Tente um lugar mais aberto");
}
static void painelA() { golpePainel(); treinoPainel(); mestrePainel(); }
static void acertouA(Mob& m, const Hit& h, float d, bool crit) { if (m.def == bonecoDef) treinoBate(d); if (held().type == W_LIRA + 1 && !h.noproc && h.mine) golpeNota(); mestreAcertou(m, h, d, crit); lendaAcertou(m, h, d, crit); }
static void quadroA(float dt) { mestreTick(dt); lendaQuadro(dt); treinoQuadro(dt); for (auto& m : G.mobs) if (m.def == bonecoDef && m.dead < 0) { m.atkCd = 9; m.awake = true; m.lost = 0; m.barT = 1; if (medOn) { medD += m.mhp - m.hp; medQ[m.id] += m.mhp - m.hp; } m.hp = m.mhp; } if (medOn) medT += dt; }
#ifndef SEM_TESTE
static void comandosA() {
    auto& c = comandosDev(); auto N = [](const vector<string>& a, size_t i, double d = 0) { return i < a.size() ? atof(a[i].c_str()) : d; };
    c["alvos"] = [=](const vector<string>& a) { /* alvos n [vida]: bonecos parados na frente do heroi, em bando; comeca a medir */ for (auto& m : G.mobs) if (hostile(m)) { m.hp = 0; m.dead = 9; m.gone = true; } const int n = (int)N(a, 1, 1); static const float px[5] = { 0, -.75f, .75f, -.4f, .4f }, pz[5] = { 0, .75f, .75f, 1.6f, 1.6f }; for (int i = 0; i < n && i < 5; i++) { Mob& m = spawnMob(bonecoDef, P.p + V3(px[i], 0, (float)N(a, 4, 2.0) + pz[i]), 1); m.hp = m.mhp = (float)N(a, 2, 1e6); m.arm = (float)N(a, 3, 0); m.an.spawn = 1; m.awake = true; } medOn = true; medT = 0; medD = 0; medQ.clear(); };
    c["campo"] = [=](const vector<string>& a) { /* campo [raio]: chao plano, limpo e murado em volta do heroi; as medidas de luta saem sempre do mesmo lugar */ static u32 lim = 0; static V3 meio; Layer& l = *G.cur; const int R = (int)N(a, 1, 13);
        if (lim != l.seed + 1u + l.w) { lim = l.seed + 1u + l.w; const int X = clampT(ifloor(P.p.x), R + 4, l.w - R - 5), Z = clampT(ifloor(P.p.z), R + 4, l.h - R - 5), L0 = l.L(X, Z); for (int z = Z - R - 2; z <= Z + R + 2; z++) for (int x = X - R - 2; x <= X + R + 2; x++) { const u32 i = l.idx(x, z); const bool borda = std::abs(x - X) > R || std::abs(z - Z) > R; l.obj[i] = 0; l.blk[i] = borda ? B_ROCK : 0; l.lvl[i] = (u8)L0; l.gnd[i] = G_GRASS; l.flag[i] &= ~(CF_ROAD | CF_SAFE | CF_MINE); l.data[i] = 0; l.ents.erase(i); l.touch(x, z, 3); } meio = V3(X + .5f, (float)L0, Z + .5f); }
        for (auto& m : G.mobs) if (hostile(m)) { m.hp = 0; m.dead = 9; m.gone = true; } G.projs.clear(); P.p = G.cam = meio; P.yaw = 0; P.push = V3(); P.atkT = -1; P.hp = P.st.mhp; G.play = 1; };
    c["clareira"] = [=](const vector<string>& a) { /* tira arvore e mato em volta: campo limpo para medir e fotografar */ Layer& l = *G.cur; const int R = (int)N(a, 1, 7), X = ifloor(P.p.x), Z = ifloor(P.p.z); for (int z = Z - R; z <= Z + R; z++) for (int x = X - R; x <= X + R; x++) if (l.in(x, z) && l.obj[l.idx(x, z)]) { l.obj[l.idx(x, z)] = 0; l.touch(x, z, 3); } };
    c["eq"] = [=](const vector<string>& a) { /* eq i dano grupo: troca o acerto do tipo de indice i (0 a 25) so nesta rodada */ golpeEq((int)N(a, 1), (float)N(a, 2, 1), (float)N(a, 3, 1)); };
    c["plurais"] = [=](const vector<string>&) { /* nome de cada prefixo em peca de nome plural, feminino e masculino */ for (int t : { (int)E_BOTAS, (int)W_GEMEAS, (int)W_ADAGA, (int)E_ELMO }) { string s; for (int p = 1; p < PREFIXES; p++) { Item it = makeEquip(t, metalId("grafita"), metalId("grafita"), -1, 1, 1); it.prefix = (u8)p; s += equipName(it) + "; "; } logf("plurais %s", s.c_str()); } };
    c["passo"] = [=](const vector<string>& a) { /* o proximo golpe e o de numero n da sequencia */ golpePassoTeste(held().type - 1, (int)N(a, 1)); };
    c["aprende"] = [=](const vector<string>& a) { /* aprende x: experiencia na arma da mao, com o aviso de subida */ void mestreGanha(float); mestreGanha((float)N(a, 1, 50)); };
    c["mestre"] = [=](const vector<string>& a) { mestreTeste((int)N(a, 1, 10)); };
    c["lendabau"] = [=](const vector<string>& a) { /* lendabau [n]: n sorteios de lendario de bau em cada nivel; conta as doze */ Rng r(7); int q[256] = {}, tot = 0; const int n = (int)N(a, 1, 300); for (int t = 1; t <= 10; t++) for (int i = 0; i < n; i++) { const Item it = randomUnique(t, r); tot++; if (it.uniq && lendaDe(it)) q[it.uniq]++; } string s; for (int i = 1; i < 256; i++) if (q[i]) s += fmt("%s %d; ", uniques[i - 1].key, q[i]); logf("lendabau: %d sorteios; %s", tot, s.c_str()); };
    c["placar"] = [=](const vector<string>& a) { const Item& h = held(); double mx = 0; for (auto& q : medQ) mx = std::max(mx, q.second); logf("placar %-16s x%s dps %7.2f  por dano base %6.3f  (dano %.1f ritmo %.2f cota %.3f) em %.1fs", h.type ? wdef(h.type - 1).name : "nada", a.size() > 1 ? a[1].c_str() : "1", medD / std::max(.1f, medT), medD / std::max(.1f, medT) / std::max(.01f, weaponDmg() / std::max(.01f, h.type ? wdef(h.type - 1).dmg : 1.f)), weaponDmg(), h.spd, mx / std::max(1., medD), medT); medOn = false; };
}
#endif
// ---------- menu livre e Ajuda ----------
static void naMao(const Item& it) { Item& h = held(); const Item old = h; h = it; if (old.ok()) give(old, true); recalcStats(); snd::ui("equip"); toast(itemName(it)); }
static int maoTipo() { const Item& h = held(); return h.ok() && h.type && isWeaponT(h.type - 1) ? h.type - 1 : -1; }
static void livreA() {
    static bool ja = false; if (ja) return; ja = true; /* pronto() roda a cada jornada aberta */
    auto poe = [](const string& n, const string& d, std::function<void()> f) { acoesLivres().push_back({ "Armas", n, d, f }); }; auto semArma = [] { toast("Primeiro, uma arma na mão"); snd::ui("nope"); };
    poe("Próximo tipo", "Troca a arma da mão por outra do tipo seguinte, com os mesmos metais, qualidade e aprimoramento. São 26.", [=] { const Item h = held(); const int t = maoTipo(); if (t < 0) { naMao(makeEquip(W_ESPADA, metalId("adamantina"), metalId("ouro"), -1, 4, 7)); return; } Item q = makeEquip(armasTipos[(armaPos(t) + 1) % ARMAS], std::max(0, h.m1 - 1), std::max(0, h.m2 - 1), h.core - 1, h.quality, 7 + armaPos(t)); q.plus = h.plus; computeEquip(q); Item& m = held(); m = q; recalcStats(); snd::ui("equip"); toast(itemName(q)); });
    poe("Arma no auge", "A arma da mão vira lendária e +9, com chama e tudo.", [=] { Item& h = held(); if (maoTipo() < 0) return semArma(); h.quality = 5; h.plus = 9; computeEquip(h); recalcStats(); snd::ui("levelup"); });
    poe("Maestria 10 nesta", "A arma da mão acorda agora: todos os degraus, o carregado e a forma desperta.", [=] { if (maoTipo() < 0) return semArma(); mestreDa(maoTipo(), 10); snd::ui("levelup"); toast(string(wdef(maoTipo()).name) + ": maestria 10"); });
    poe("Maestria 10 em todas", "Os 26 tipos no último degrau.", [] { mestreDa(-1, 10); snd::ui("levelup"); toast("Todas as armas na maestria 10"); });
    poe("Maestria 1 em todas", "Todas as armas esquecem o que aprenderam com você.", [] { mestreDa(-1, 1); snd::ui("tick"); toast("Todas as armas na maestria 1"); });
    poe("Um boneco", "Não cai, não bate e mostra quanto você tira por segundo.", [] { poeBonecos(1); }); poe("Três bonecos", "Para medir golpe em grupo.", [] { poeBonecos(3); }); poe("Guardar bonecos", "Recolhe a palha.", [] { tiraBonecos(); });
    for (size_t i = 0; i < uniques.size(); i++) { Item u; u.uniq = (u8)(i + 1); if (!lendaDe(u)) continue; string nm = uniques[i].name; if (const size_t k = nm.find(" da "); nm.size() > 19 && k != string::npos) nm = nm.substr(0, k); poe(nm, lendaCostume(u), [i] { naMao(makeUnique((int)i)); }); }
}
static void ajudaA() {
    auto& A = ajudas(); for (const char* s : { "Cada tipo de arma tem a própria sequência de três ou quatro golpes. O último é o mais forte e faz algo só dele. Se parar, recomeça do primeiro.", "O golpe dado logo depois de rolar é outro: mais rápido e vai mais longe.", "Maestria: a arma aprende com o uso, de 1 a 10. A página Armas, aqui no diário, conta o que vem em cada degrau.", "A partir da maestria 2, segure o botão direito (LT no controle) até a ponta brilhar e solte: é o golpe carregado.", "Na maestria 6 a habilidade ganha duas variações. Escolha uma na página Armas e troque quando quiser.", "Quem está na mira leva o golpe inteiro. Quem está em volta leva uma parte.", "A arma muda de forma com metais melhores, ganha runas em +3, brasa em +6 e chama em +9. Na maestria 10, ela acorda." }) A.push_back({ "Armas", s });
}
static void objetosA() {
    ajudaA();
    paginas().push_back({ "Armas", ui::SP_SWORD, mestrePagina });
#ifndef SEM_TESTE
    comandosA();
#endif
}
Frente frenteArmas() { Frente f; f.nome = "armas"; f.criaturas = criaturasA; f.quadro = quadroA; f.painel = painelA; f.zera = [] { mestreZera(); lendaZera(); }; f.io = mestreIo; f.acertou = acertouA; f.morreu = mestreMorreu; f.rolou = [](bool p) { mestreRolou(p); lendaRolou(p); }; f.desenha = lendaDesenha; f.apanhou = lendaApanhou;
    f.objetos = objetosA; f.pronto = livreA;
    return f; }
