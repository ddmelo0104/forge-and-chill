// Masmorras da 2.0: liga as bencaos, as salas novas e a planta ao resto do jogo
#include "masm2.h"
#include "uikit.h"
#include "raylib.h"
using namespace masm2; int bencaoDona();
static void objetos() {
    { ObjDef& o = novoObj("altar_bencao", "Altar dos Esquecidos", { altarM() }, 1); o.r = .66f; o.inter = IN_MASM2; o.param = 1; o.shake = false; o.snd = "stone"; o.h16 = 10; }
    salasObjetos(); grupoObjetos(); peleObjetos(); formasObjetos(); covilObjetos(); masmNovidades();
#ifndef SEM_TESTE
    grupoTestes(); guardaTestes(); formasTestes(); covilTestes();
#endif
#ifndef SEM_TESTE
    auto N = [](const vector<string>& a, size_t i, int d) { return i < a.size() ? std::atoi(a[i].c_str()) : d; };
    comandosDev()["medida"] = [](const vector<string>& a) { /* forca exata das bencaos: o que elas puseram por cima dos golpes */ const double m = (1 + medida[1] / std::max(1., medida[0])) * (medida[3] > 0 ? medida[2] / medida[3] : 1) * (tem(B_TRATO) ? 1.25 : 1) * (tem(B_GUMES) ? 1.22 : 1) * (tem(B_FEBRE) ? 1.22 : 1); if (a.size() > 1) logf("medida %-9s forca %+3.0f%% (golpes %.0f)", a[1].c_str(), (m - 1) * 100, medida[3]); for (double& v : medida) v = 0; };
    comandosDev()["irtipo"] = [N](const vector<string>& a) { /* irtipo <SL_*> [dx dz] [pula n]: vai para a sala desse tipo; -1 = a ultima sala comum */ if (!G.cur) return; Layer& l = *G.cur; const int t = N(a, 1, 0), dx = N(a, 2, 0), dz = N(a, 3, 0); int pula = N(a, 4, 0); for (auto& e : l.ents) if (e.second.kind == TE_PLANTA) { const vector<int> v = nums(e.second.s); int mx = -1, mz = 0, ma = 0; for (size_t i = 0; i + 5 < v.size(); i += 6) if (v[i + 4] == t && pula-- <= 0 && v[i + 2] * v[i + 3] > ma) { mx = v[i]; mz = v[i + 1]; ma = v[i + 2] * v[i + 3]; } if (mx < 0) { logf("  irtipo: nao ha %d (%d salas)", t, (int)v.size() / 6); return; } P.p = V3(mx + dx + .5f, floorAt(l, mx + dx + .5f, mz + dz + .5f), mz + dz + .5f); logf("  irtipo %d em %d,%d", t, mx, mz); return; } };
    comandosDev()["limpo"] = [](const vector<string>&) { G.bannerT = 0; G.toastT = 0; }; /* tira letreiro e aviso da frente da foto */
    comandosDev()["parados"] = [N](const vector<string>& a) { livre::on.calma = N(a, 1, 1) != 0; }; /* inimigo nao anda nem bate: mede so a forca */
    comandosDev()["bencao"] = [](const vector<string>& a) { /* bencao <chave|todas|nada> ... */ for (size_t i = 1; i < a.size(); i++) { if (a[i] == "nada") { soltaB(false); continue; } for (int b = 0; b < B_N; b++) if (a[i] == BE[b].chave || a[i] == "todas") ganhaB(b, true); } logf("bencaos: %d | vida %.0f/%.0f dano %.1f ritmo %.2f crit %.2f", quantasB(), P.hp, P.st.mhp, weaponDmg(), P.st.aspd, P.st.crit); };
    comandosDev()["folhaemb"] = [](const vector<string>& a) { const int S = 128, C = 11, nl = (B_N + C - 1) / C; Image im = GenImageColor(S * C, S * nl, Color{ 26, 20, 28, 255 }); ImageFormat(&im, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8); u8* D = (u8*)im.data; for (int b = 0; b < B_N; b++) for (int g = 0; g < 2; g++) { const int n = g ? 16 : 32, k = g ? 2 : 3, ox = b % C * S + (g ? 92 : 2), oy = b / C * S + (g ? 92 : 2); vector<u8> px; emblemaPx(b, n, px); for (int y = 0; y < n * k; y++) for (int x = 0; x < n * k; x++) { const u8* q = &px[((y / k) * n + x / k) * 4]; if (q[3] && ox + x < S * C && oy + y < S * nl) memcpy(D + ((oy + y) * S * C + ox + x) * 4, q, 4); } } ExportImage(im, a.size() > 1 ? a[1].c_str() : "emb.png"); UnloadImage(im); };
    comandosDev()["logx"] = [](const vector<string>& a) { string s; for (size_t i = 1; i < a.size(); i++) s += a[i] + " "; logf("logx %s", s.c_str()); };
    comandosDev()["altar"] = [](const vector<string>&) { /* vai ao altar mais perto, acorda e abre */ Layer& l = *G.cur; float bd = 1e9f; u32 k = 0; for (auto& q : l.ents) if (q.second.kind == TE_BENCAO && q.second.c != 2) { const float d = std::hypot(q.first % l.w - P.p.x, q.first / l.w - P.p.z); if (d < bd) { bd = d; k = q.first; } } if (bd > 1e8f) { logf("altar: nenhum"); return; } const int x = k % l.w, z = k / l.w; P.p = V3(x + .5f, l.lvl[k], z + 1.9f); l.ents[k].c = 1; interact(x, z); logf("altar %d em %d,%d cartas %s", l.ents[k].a, x, z, l.ents[k].s.c_str()); };
#endif
}
static void zera() { guardaZera(); formasZera(); covilZera(); bencaoZera(); salasZera(); mapaZera(); }
static void io(Ar& a) { bencaoIo(a); }
static void quebrou(Layer& l, int x, int z, const ObjDef& d) { if (ehMasm(l.id)) perigoQuebrou(l, x, z, d); }
static void entrou(Layer& l) { guardaZera(); formasEntrou(l); salasEntrou(l); perigoEntrou(l); mapaEntrou(l); const bool ab = l.kind == LK_ABYSS; if (quantasB()) { const int d = bencaoDona(); if (!(ehMasm(l.id) && d == l.id) && !(ab && d == (int)LID_ABYSS)) soltaB(true); } }
static void quadro(float dt) { bencaoQuadro(dt); altarQuadro(dt); if (G.cur && ehMasm(G.cur->id)) salasQuadro(dt), perigoQuadro(dt), guardaQuadro(dt), formasQuadro(dt); covilQuadro(dt); mapaQuadro(dt); }
static void desenha() { if (!G.cur) return; if (ehMasm(G.cur->id) || G.cur->kind == LK_ABYSS) altarDesenha(*G.cur); if (ehMasm(G.cur->id)) salasDesenha(), perigoDesenha(), guardaDesenha(), formasDesenha(); grupoAmigos(); bencaoDesenha(); covilDesenha(); }
static void painel() { if (!guardaCena()) { bencaoPainel(); mapaPainel(); } salasPainel(); grupoPainel(); covilPainel(); guardaPainel(); }
static bool tela(int sc) { if (sc == SC_MASM) return forjaAberta() ? telaForja() : telaBencao(); if (sc == SC_MASM2) return telaPlanta(); return false; }
static string rotulo(Layer& l, int x, int z, const ObjDef& d, TileEnt* e) { if (!e) return ""; switch (d.param) { case 1: return altarRotulo(l, x, z, *e); case 40: return atalhoRotulo(*e); case 41: case 42: return covilRotulo(l, *e); default: return salasRotulo(l, x, z, d.param, *e); } }
static bool usa(Layer& l, int x, int z, const ObjDef& d, TileEnt* e) { if (!e) return false; switch (d.param) { case 1: return altarUsa(l, x, z, *e); case 40: return atalhoUsa(l, x, z, *e); case 41: case 42: return covilUsa(l, x, z, *e); default: return salasUsa(l, x, z, d.param, *e); } }
Frente frenteMasm() { Frente f; f.nome = "masm"; f.objetos = objetos; f.zera = zera; f.io = io; f.entrou = entrou; f.quadro = quadro; f.desenha = desenha; f.painel = painel; f.tela = tela; f.rotulo = rotulo; f.usa = usa; f.atributos = bencaoAtributos; f.acertou = bencaoAcertou; f.apanhou = bencaoApanhou; f.rolou = bencaoRolou; f.morreu = bencaoMorreu; f.quebrou = quebrou; return f; }
