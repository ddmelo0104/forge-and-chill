// Provas da frente vida: medida da regra de ouro (algo para ver a cada 30 s, algo para fazer a cada minuto) e passeios de conferencia. So existe nos alvos de teste.
#include "frentes.h"
#include "mapa.h"
#include "vida.h"
#include <map>
#include "lugares.h"
#include "fauna.h"
#ifndef SEM_TESTE
#include <unordered_set>
namespace {
const float PASSO = 4.7f; const int REG12[12] = { R_VALE,R_BOSQUE,R_BREJO,R_COSTA,R_ERMOS,R_GELO,R_CINZAS,R_CRISTAL,R_REINO,R_MATA,R_CEU,R_RUBRO };
struct Ponto { int x, z; bool faz; };
bool anda(const Layer& l, int x, int z, int reg) { if (x < 20 || z < 20 || x > l.w - 21 || z > l.h - 21 || l.reg(x, z) != reg) return false; for (auto& t : G.W.towns) if (!t.layer && std::hypot(t.x - x, t.z - z) < t.r + 12) return false; return true; }
bool chao(const Layer& l, int x, int z) { return !l.b(x, z) && !isLiquid(l.g(x, z)) && !nuvem(l, x, z); }
void ouro(int total, u32 sem) {
    Layer& l = *G.layers[0]; const int B = 32, M = l.w / B + 1; vector<vector<Ponto>> q(M * M); auto poe = [&](int x, int z, bool faz) { if (l.in(x, z)) q[(z / B) * M + x / B].push_back({ x, z, faz }); };
    int nl = 0; for (auto& p : G.W.pois) if (!p.layer) poe(p.x, p.z, false); for (auto& e : l.ents) { const int x = e.first % l.w, z = e.first / l.w, k = e.second.kind; if (k == TE_CHEST || k == TE_SIGN || k == TE_STAIRS || k == TE_ALTAR || k == TE_SHRINE || k == TE_WAY || k == TE_NEST || k == TE_BEE || (k == TE_HOUSE && e.second.a < 0) || k >= 40) poe(x, z, k != TE_SIGN); nl += k >= 110; }
    for (int z = 0; z < l.h; z++) for (int x = 0; x < l.w; x++) { const int o = l.obj[l.idx(x, z)]; if (o && o != O_REF) { const string& k = objDef(o).key; if (!k.compare(0, 4, "rui_")) poe(x, z, false); } }
    // junta o que esta colado (ate 9 casas) num lugar so: uma ruina de trinta pedras conta uma vez
    struct Lug { float x, z; int n; bool faz; }; vector<Lug> L2; vector<vector<int>> ql(M * M); for (auto& c : q) for (auto& p : c) { int m = -1; for (int j = -1; j <= 1 && m < 0; j++) for (int i = -1; i <= 1 && m < 0; i++) { const int bx = p.x / B + i, bz = p.z / B + j; if (bx < 0 || bz < 0 || bx >= M || bz >= M) continue; for (int k : ql[bz * M + bx]) if (std::fabs(L2[k].x - p.x) < 9 && std::fabs(L2[k].z - p.z) < 9) { m = k; break; } } if (m < 0) { m = (int)L2.size(); L2.push_back({ (float)p.x, (float)p.z, 0, false }); ql[(p.z / B) * M + p.x / B].push_back(m); } L2[m].n++; L2[m].faz |= p.faz; }
    printf("  ouro: %d lugares meus, %d lugares no mapa\n", nl, (int)L2.size()); float sv = 0, sf = 0, sa = 0, sb = 0; for (int r : REG12) { Rng g(sem * 97 + r * 13 + 5); vector<u8> ver, faz; int guarda = 0;
        while ((int)ver.size() < total && guarda++ < 40000) { const int x = g.i(20, l.w - 21), z = g.i(20, l.h - 21); if (!anda(l, x, z, r) || !chao(l, x, z)) continue; const float a = g.f(0, TAU); std::unordered_set<int> ja, jf; bool ini = true; for (int t = 0; t < 320 && (int)ver.size() < total; t++) { const int X = ifloor(x + std::cos(a) * t), Z = ifloor(z + std::sin(a) * t); if (!anda(l, X, Z, r)) break; if (!chao(l, X, Z)) continue; bool v = false, f = false; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { const int bx = X / B + i, bz = Z / B + j; if (bx < 0 || bz < 0 || bx >= M || bz >= M) continue; for (int k : ql[bz * M + bx]) { const Lug& p = L2[k]; const float dx = std::fabs(p.x - X), dz = std::fabs(p.z - Z); if (dx < 15 && dz < 10 && ja.insert(k).second) v = true; if (p.faz && dx < 8 && dz < 8 && jf.insert(k).second) f = true; } } ver.push_back(v && !ini); faz.push_back(f && !ini); ini = false; } }
        auto conta = [&](const vector<u8>& v, float seg, int& pior, float& med) { const int J = (int)(seg * PASSO); int s = 0, ok = 0, n = 0, fora = 0, tot = 0; pior = 0; for (size_t i = 0; i < v.size(); i++) { s += v[i]; tot += v[i]; if ((int)i >= J) s -= v[i - J]; if ((int)i >= J - 1) { n++; ok += s > 0; } fora = v[i] ? 0 : fora + 1; pior = std::max(pior, fora); } med = v.size() / PASSO / std::max(1, tot); return n ? 100.f * ok / n : 0.f; };
        int p0, p1; float m0, m1; const float a = conta(ver, 30, p0, m0), b = conta(faz, 60, p1, m1); sv += a; sf += b; sa += m0; sb += m1; printf("  %-22s lugar novo em 30s: %3.0f%%, um a cada %4.1fs, pior %3.0fs | algo a fazer em 60s: %3.0f%%, um a cada %4.1fs, pior %3.0fs\n", regionName(r), a, m0, p0 / PASSO, b, m1, p1 / PASSO); }
    printf("  media: lugar novo em 30s %.0f%% (um a cada %.1fs) | fazer em 60s %.0f%% (um a cada %.1fs)\n", sv / 12, sa / 12, sf / 12, sb / 12);
}
// passeio vivo: o heroi desliza em linha reta pela regiao e conta os bichos e as cenas que passaram pela tela
struct Passeio { bool on = false; int reg = 0; float t = 0, dur = 0; V3 d; std::unordered_set<u32> bichos, feras; std::map<string, int> esp; float semNada = 0, pior = 0; double ms = 0; int q = 0; int cenas = 0; float ult = 0; } S; Rng pg(1);
bool larga(Layer& l) { for (int k = 0; k < 60000; k++) { const int x = pg.i(20, l.w - 21), z = pg.i(20, l.h - 21); if (!anda(l, x, z, S.reg) || !chao(l, x, z) || l.o(x, z)) continue; P.p = V3(x + .5f, l.L(x, z), z + .5f); G.cam = P.p; const float a = pg.f(0, TAU); S.d = V3(std::cos(a), 0, std::sin(a)); return true; } return false; }
}
void provaQuadro(float dt) {
    if (!S.on) return; Layer& l = *G.cur; S.t += dt; S.q++; V3 q = P.p + S.d * (PASSO * dt); const int x = ifloor(q.x), z = ifloor(q.z); static float leg = 0; leg += dt; if (!anda(l, x, z, S.reg) || leg > 70) { leg = 0; larga(l); return; } P.p = V3(q.x, chao(l, x, z) ? (float)l.L(x, z) : P.p.y, q.z); P.yaw = std::atan2(S.d.x, S.d.z); P.an.spd = 1;
    bool v = false; for (auto& m : G.mobs) if (m.dead < 0 && !m.pet && std::fabs(m.p.x - P.p.x) < 17 && std::fabs(m.p.z - P.p.z) < 12) { const bool b = (m.D().fl & MF_PASSIVE) != 0; if (b) { v = true; if (S.bichos.insert(m.id).second) S.esp[m.D().name]++; } else S.feras.insert(m.id); } v |= vida::algoVivo(); if (v) S.semNada = 0; else { S.semNada += dt; S.pior = std::max(S.pior, S.semNada); }
    if (S.t >= S.dur) { S.on = false; string e; for (auto& k : S.esp) e += fmt("%s %d, ", k.first.c_str(), k.second); printf("  passeio %-20s %3.0fs: bichos %d (%.1f por minuto), feras %d, maior tempo sem bicho %.0fs, cenas %d | %s%s\n", regionName(S.reg), S.t, (int)S.bichos.size(), S.bichos.size() / (S.t / 60), (int)S.feras.size(), S.pior, vida::cenasVistas(), e.c_str(), vida::resumo().c_str()); }
}
void provaComandos() {
    auto& C = comandosDev(); auto N = [](const vector<string>& a, size_t i, double d) { return i < a.size() ? std::atof(a[i].c_str()) : d; };
    C["ouro"] = [=](const vector<string>& a) { ouro((int)N(a, 1, 2000), (u32)N(a, 2, 1)); };
    C["passeio"] = [=](const vector<string>& a) { S = Passeio(); S.reg = (int)N(a, 1, 0); S.dur = (float)N(a, 2, 120); pg = Rng((u32)N(a, 3, 1) * 31 + 7); S.on = larga(*G.cur); G.play = std::max(G.play, 5000.0); vida::zeraConta(); };
    // lugar n dx dz: monta o lugar n ali perto | vlugar n k: vai ao k-esimo lugar do tipo n do mundo | ulugar: usa o lugar que estiver a mao
    C["lugar"] = [=](const vector<string>& a) { Layer& l = *G.cur; const int x = ifloor(P.p.x) + (int)N(a, 2, 0), z = ifloor(P.p.z) + (int)N(a, 3, -3); printf("  lugar %s: %d\n", lug::chave((int)N(a, 1, 0)), (int)lug::monta(l, (int)N(a, 1, 0), x, z, (u32)N(a, 4, 5), l.reg(x, z))); };
    C["vlugar"] = [=](const vector<string>& a) { Layer& l = *G.cur; int k = (int)N(a, 2, 0); for (int z = 0; z < l.h; z++) for (int x = 0; x < l.w; x++) { auto* e = l.ent(x, z); if (e && e->kind == TE_LUGAR && e->a == (int)N(a, 1, 0) && k-- == 0) { V3 q(x + .5f, l.L(x, z), z + 2.4f); const float lx = (float)N(a, 3, 0), lz = (float)N(a, 4, 1.9); nearFree(l, V3(x + .5f + lx, l.L(x, z), z + lz), 0, 2.5f, grng, q); P.p = q; G.cam = q; P.yaw = PIF; printf("  achei %s em %d %d (%s)\n", lug::chave(e->a), x, z, regionName(l.reg(x, z))); return; } } printf("  nao achei\n"); };
    // bicho k dx dz: cria o grupo k ali | pose k dx dz nome valor ...: um bicho parado na pose (spd walk sit work guarda chao swim roll air prep)
    C["bicho"] = [=](const vector<string>& a) { V3 p = P.p + V3((float)N(a, 2, 0), 0, (float)N(a, 3, -4)); printf("  bicho %s: %d\n", a[1].c_str(), (int)fauna::prova(a[1], p)); };
    C["pose"] = [=](const vector<string>& a) { const V3 p = P.p + V3((float)N(a, 2, 0), 0, (float)N(a, 3, -4)); Mob& m = spawnMob(monId(a[1]), p, 1); m.an.spawn = 1; m.yaw = (float)N(a, 4, .6); m.an.phase = 0; for (size_t i = 5; i + 1 < a.size(); i += 2) { const float v = (float)atof(a[i + 1].c_str()); const string& k = a[i]; if (k == "spd") m.an.spd = v; if (k == "walk") m.an.walk = v; if (k == "sit") m.an.sit = v; if (k == "work") m.an.work = v; if (k == "guarda") m.an.guarda = v; if (k == "chao") m.an.chao = v; if (k == "swim") m.an.swim = v; if (k == "roll") m.an.roll = v; if (k == "air") { m.an.air = 1; m.air = v; } if (k == "prep") m.an.prep = v; } };
    // margem r k: vai para a k-esima beira de agua da regiao r | segura item: poe na mao | bichos: lista os vivos por especie
    C["margem"] = [=](const vector<string>& a) { Layer& l = *G.cur; int k = (int)N(a, 2, 0); const int r = (int)N(a, 1, 0); for (int z = 60; z < l.h - 60; z += 9) for (int x = 60; x < l.w - 60; x += 9) { if (l.reg(x, z) != r || !freeSpot(l, x, z) || isLiquid(l.g(x, z)) || (l.flag[l.idx(x, z)] & CF_SAFE)) continue; int n = 0; for (int j = -9; j <= -2; j++) for (int i = -6; i <= 6; i++) n += isWater(l.g(x + i, z + j)); if (n < 60 || k-- > 0) continue; P.p = V3(x + .5f, (float)l.L(x, z), z + .5f); G.cam = P.p; P.yaw = PIF; printf("  margem em %d %d\n", x, z); return; } printf("  sem margem\n"); };
    C["segura"] = [=](const vector<string>& a) { held() = mk(a[1], (int)N(a, 2, 5)); };
    C["bichos"] = [=](const vector<string>&) { std::map<string, int> q; for (auto& m : G.mobs) if (m.dead < 0 && !m.gone && critter(m) && !m.stock) q[m.D().key]++; string s; for (auto& i : q) s += fmt("%s %d  ", i.first.c_str(), i.second); printf("  bichos %s: %s\n", regionName(curReg()), s.c_str()); };
    C["limpo"] = [=](const vector<string>& a) { livre::on.vazio = N(a, 1, 1) > 0; livre::on.limpa = N(a, 2, 0) > 0; for (auto& m : G.mobs) if (!m.pet) m.gone = true; G.bannerT = 0; G.toast.clear(); G.toastT = 0; };
    C["ulugar"] = [=](const vector<string>&) { Layer& l = *G.cur; int bx = -1, bz = 0; float b = 5; for (auto& e : l.ents) if (e.second.kind == TE_LUGAR) { const int x = e.first % l.w, z = e.first / l.w; const float d = std::hypot(x + .5f - P.p.x, z + .5f - P.p.z); if (d < b) { b = d; bx = x; bz = z; } } if (bx < 0) { printf("  nada perto\n"); return; } const ObjDef d = objDef(l.o(bx, bz)); auto* e = l.ent(bx, bz); const string r = lug::rotulo(l, bx, bz, d, e); const int t = e->a; G.toast.clear(); const bool u = interact(bx, bz); printf("  gesto %-11s [%s] %d | %s%s\n", lug::chave(t), r.c_str(), (int)u, G.toast.c_str(), G.scr == SC_DIALOG ? (" {" + dlg.text + "}").c_str() : ""); };
    C["objs"] = [=](const vector<string>& a) { string s; const string f = a.size() > 1 ? a[1] : ""; for (size_t i = 1; i < objs.size(); i++) if (f.empty() || objs[i].key.find(f) != string::npos) s += objs[i].key + " "; printf("%s\n", s.c_str()); };
}
#else
void provaQuadro(float) {} void provaComandos() {}
#endif
