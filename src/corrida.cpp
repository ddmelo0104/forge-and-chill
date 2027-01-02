// Corrida da cidade: uma volta por bandeiras em torno das casas, contra o relogio. Bronze da para fazer a pe; ouro pede montaria e caminho certo
#include "avisos.h"
#include "game.h"
#include "gen.h"
#include "gfx.h"
#include "input.h"
#include "objs.h"
#include "tex.h"
namespace {
CorridaInfo C; vector<V3> B; V3 largada; float conta = 0, giro = 0; const float RAIO = 2.3f;
float comprimento(const vector<V3>& v, V3 a) { float s = 0; for (auto& p : v) { s += distXZ(a, p); a = p; } return s; }
bool perto(const Layer& l, V3 c, float r, V3& q) { for (int t = 0; t < 14; t++) { if (!nearFree(l, c, 0, r, grng, q)) return false; const int x = ifloor(q.x), z = ifloor(q.z); bool ok = l.in(x, z) && !isLiquid(l.g(x, z)); for (int j = -1; j <= 1 && ok; j++) for (int i = -1; i <= 1; i++) if (!freeSpot(l, x + i, z + j) || l.L(x + i, z + j) != l.L(x, z)) ok = false; if (ok) return true; } return false; }
// as bandeiras nascem sempre no mesmo lugar em cada cidade, para o recorde valer: a semente vem do mundo e da cidade
bool traca(int t) {
    auto it = G.layers.find(0); if (it == G.layers.end() || G.W.towns[t].layer != 0) return false; Layer& l = *it->second; const V3 ini = P.layer == 0 ? P.p : G.cur->exitPos; const Town& T = G.W.towns[t]; const Rng guarda = grng; grng = Rng(hash2(G.seed, t * 977 + 13)); B.clear(); const V3 c(T.x + .5f, 0, T.z + .5f); V3 de = c; nearFree(l, c, 0, 14, grng, de); const V3 meio = de; vector<V3> cam; float total = 0; const float a0 = grng.f(0, TAU), s = grng.chance(.5f) ? 1.f : -1.f; const int n = 9;
    for (int k = 0; k < n; k++) { bool pos = false; for (int q = 0; q < 10 && !pos; q++) { const float a = a0 + s * (k + grng.f(-.18f, .18f)) * TAU / n, d = T.r * (k % 2 ? .62f : .92f) + (q % 5) * (q & 1 ? 2.5f : -2.5f) + (k % 3 == 0 ? 5.f : 0.f); V3 p; if (!perto(l, c + fwd(a) * d, 3.5f, p) || distXZ(p, de) < 9 || !findPath(l, B.empty() ? meio : de, p, cam, T.r > 60 ? 26000 : 7000)) continue; if (!B.empty()) total += comprimento(cam, de); p.y = floorAt(l, p.x, p.z); B.push_back(p); de = p; pos = true; } }
    grng = guarda; if (B.size() < 6 || !findPath(l, ini, B[0], cam, T.r > 60 ? 30000 : 12000)) { B.clear(); return false; } C.volta = total; return true;
}
float alvo(int m) { return C.volta / (m == 3 ? 6.3f : m == 2 ? 5.2f : 3.9f) + 1.5f; }
string relogio(float t) { return fmt("%d:%04.1f", (int)t / 60, std::fmod(t, 60.f)); }
void larga(int t) { ui::close(); C.on = true; C.town = t; C.i = 0; C.n = (int)B.size(); C.t = 0; conta = 3.2f; if (P.layer != 0) { const V3 s = G.cur->exitPos; gotoLayer(0, s, true); largada = s; } else largada = P.p; snd::ui("horn", .6f); toast("Suba na montaria e vá até a primeira bandeira"); }
void acaba() {
    const int m = C.t <= alvo(3) ? 3 : C.t <= alvo(2) ? 2 : C.t <= alvo(1) ? 1 : 0, tk = clampT((int)(C.t * 10), 1, 90000); int& g = G.corrida[C.town & 15]; const int antes = g & 3, rec = g >> 2; C.on = false; static const char* nm[] = { "Sem medalha", "Bronze", "Prata", "Ouro" }; const Col cor[] = { hex(0xb0a090), hex(0xc88850), hex(0xd0d8e4), hex(0xffd060) };
    const bool novo = !rec || tk < rec; g = (novo ? tk : rec) << 2 | std::max(antes, m); banner(nm[m], relogio(C.t) + (novo && rec ? ", novo recorde!" : m < 3 ? ". Ouro: " + relogio(alvo(3)) : ". Ninguém corre mais"), cor[m]); if (m) { snd::ui("torcida", .8f); snd::ui("levelup"); } else snd::ui("deny"); fx::ring(P.p, 1.6f, cor[m]); fx::burst(P.p + V3(0, 1.4f, 0), 10 + m * 14, cor[m], hex(0xff9030), 3.4f, 3, 1.1f, PT_STAR, true); if (m) dropCoins(P.p, m * 10);
    if (m > antes) { const int lv = std::max(1, regionLevel(G.W.towns[C.town].reg, 0)); int soma = 0; for (int k = antes + 1; k <= m; k++) { soma += (k == 1 ? 40 : k == 2 ? 80 : 150) + lv * 9 * k; if (k == 2) give(mk("gema_bruta", 2)); if (k == 3) give(mk(antes < 3 && C.town % 3 == 0 ? "estrela" : "coracao")); } P.coins += soma; toast(fmt("Prêmio da cidade: %d moedas", soma)); snd::ui("coin"); }
}
}
const CorridaInfo& corrida() { return C; }
void corridaZera() { C = CorridaInfo(); B.clear(); }
bool corridaAlvo(V3& p) { if (!C.on || C.i >= (int)B.size()) return false; p = B[C.i]; return true; }
float corridaMeta(int m) { return alvo(m); }
int corridaOuros() { int n = 0; for (int q : G.corrida) n += (q & 3) == 3; return n; }
void corridaMenu(int i) {
    Npc& n = G.npcs[i]; const int t = n.town; vector<DlgOpt> o; string s;
    if (!traca(t)) s = "Hoje não dá: tem carroça atravessada no caminho. Volte depois."; else { const int g = G.corrida[t & 15]; static const char* md[] = { "nenhuma medalha", "bronze", "prata", "ouro" }; s = fmt("%d bandeiras em volta da cidade. Bronze até %s, prata até %s, ouro até %s.", (int)B.size(), relogio(alvo(1)).c_str(), relogio(alvo(2)).c_str(), relogio(alvo(3)).c_str()); if (g) s += fmt(" Seu melhor: %s, %s.", relogio((g >> 2) / 10.f).c_str(), md[g & 3]); if (!P.temMont) s += " Dá para ir a pé, mas o cavalo que eu vendo ri disso."; o.push_back({ "Largar!", [t] { larga(t); } }); }
    o.push_back({ "Outra hora", [i] { openTalk(i, "A pista não sai do lugar."); } }); say(n.name, n.title, s, o); dlg.npc = n.id; dlg.look = n.look; dlg.hasLook = true;
}
void corridaTick(float dt) {
    giro += dt; if (!C.on) return; if (!G.cur || (G.cur->id != 0 && conta <= 0) || P.dead >= 0) { C.on = false; toast("A corrida ficou para trás"); return; }
    if (conta > 0) { const float a = conta; conta -= dt; if ((int)std::ceil(a) != (int)std::ceil(conta) && conta > 0) { snd::ui("tick", 1.f, .8f); } if (conta <= 0) { snd::ui("gongo", .8f); avisos::faixaJa("Já!", "", hex(0xffd060)); } else if (G.cur->id == 0 && distXZ(P.p, largada) > 3) { conta = 0; C.t = 3; toast("Queimou a largada: 3 segundos a mais"); snd::ui("deny"); } C.conta = conta; return; }
    C.t += dt; if (C.t > alvo(1) * 1.8f + 10 || distXZ(P.p, B[C.i]) > 110) { C.on = false; toast("As bandeiras foram recolhidas. Tente de novo quando quiser"); snd::ui("deny"); return; }
    if (distXZ(P.p, B[C.i]) < RAIO + (montado() ? .5f : 0)) { C.i++; if (C.i >= C.n) { acaba(); return; } snd::ui("bell", .5f, .9f + C.i * .06f); fx::ring(B[C.i - 1], 1.7f, hex(0xffd060)); fx::burst(B[C.i - 1] + V3(0, 1, 0), 14, hex(0xffe8a0), hex(0xff9030), 3, 2, .7f, PT_STAR, true); }
}
void corridaDesenha() {
    if (!C.on || !G.cur || G.cur->id != 0) return; static int arco[2] = { -1, -1 }; if (arco[0] < 0) for (int k = 0; k < 2; k++) { MB m; const u32 pano = k ? 0x5a4a52 : 0xb8342a; for (int s = -1; s <= 1; s += 2) { m.mat(MC_DEFAULT).tex(MT_LOG).col(0x5e4230).cyl({ s * 1.75f,0,0 }, { s * 1.75f,2.95f,0 }, .11f, .08f, 6); m.mat(MC_METAL).tex(MT_METAL).col(0xc49a4c).ell({ s * 1.75f,3.02f,0 }, { .13f,.15f,.13f }, 7, 5); m.mat(MC_DEFAULT).tex(MT_CLOTH).col(pano).tri({ s * 1.75f,2.88f,.02f }, { s * 1.75f,1.92f,.02f }, { s * 2.85f,2.40f,.06f }).tri({ s * 1.75f,1.92f,.02f }, { s * 1.75f,2.88f,.02f }, { s * 2.85f,2.40f,.06f }); } arco[k] = gfx::addMesh(m.v); }
    for (int k = C.i; k < std::min(C.n, C.i + 2); k++) { const V3 p = B[k], a = k ? B[k - 1] : largada; const float yaw = std::atan2(p.x - a.x, p.z - a.z); const bool eu = k == C.i; if (!gfx::visible(p, 4)) continue; gfx::inst(arco[eu ? 0 : 1], p, yaw, 1); if (!eu) continue; for (int i = 0; i < 26; i++) { const float g = i * TAU / 26 + giro * .8f; gfx::part(p + V3(std::sin(g) * RAIO, .10f + .05f * std::sin(giro * 5 + i), std::cos(g) * RAIO), 2.4f, mix(hex(0xff9030), hex(0xffe8a0), .5f + .5f * std::sin(giro * 6 + i)), PT_SQ, true); } gfx::light(p + V3(0, 1.2f, 0), V3(1.f, .70f, .30f) * 1.1f, 5, false); }
}
string corridaTeste(int t) { if (t < 0 || t >= (int)G.W.towns.size() || G.W.towns[t].layer != 0) return "sem pista"; const Town& T = G.W.towns[t]; V3 q; if (!nearFree(*G.layers[0], V3(T.x + .5f, 0, T.z + .5f), 2, 8, grng, q)) return "sem largada"; gotoLayer(0, q, true); if (!traca(t)) return "pista falhou em " + T.name + fmt(" com %d bandeiras", (int)B.size()); return fmt("pista de %s: %d bandeiras, %.0f casas, bronze %s prata %s ouro %s", T.name.c_str(), (int)B.size(), C.volta, relogio(alvo(1)).c_str(), relogio(alvo(2)).c_str(), relogio(alvo(3)).c_str()); }
void corridaLarga(int t) { if (!B.empty()) larga(t); }
