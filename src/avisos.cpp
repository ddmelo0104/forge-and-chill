// Fila unica de avisos na tela. Ver avisos.h
#include "avisos.h"
#include "frentes.h"
#include "uikit.h"
#include "gfx.h"
#include "input.h"
#include "saque_int.h"
#include <map>
namespace avisos {
// ---------- de quem e a vez ----------
static const int PR[FILAS] = { 1, 1, 2, 3, 4, 1, 2, 5, 0, 0, 2, 6 }; static const bool CEDE[FILAS] = { false, false, false, true, true, false, false, true, false, false, false, false };
static float pediu[FILAS], rel = 10, folga = 0, briga = 0, calma = 0, tecla = 9, semDica = 99, desde = 0; static int dono = -1;
static int letras(const string& s) { int n = 0; for (char q : s) n += (q & 0xC0) != 0x80; return n; }
bool vez(int c) {
    pediu[c] = rel; if (dono == c) return true; const bool briga1 = briga > 0 && calma < 25; if (briga1 && PR[c] > 1) return false; /* na briga, novidade espera; se a briga nao acaba, a novidade passa */
    if (dono >= 0) { if (CEDE[dono] && PR[c] < PR[dono] && (PR[c] < 2 || (dono != MAESTRIA && rel - desde > 4))) { dono = -1; folga = .35f; } return false; } /* so o letreiro e o mundo interrompem; novidade espera a dica ser lida */ if (folga > 0 || (PR[c] > 4 && semDica < (c == DICA ? 4.f : 12.f))) return false;
    for (int k = 0; k < FILAS; k++) if (k != c && PR[k] < PR[c] && rel - pediu[k] < .12f) return false; dono = c; desde = rel; return true;
}
bool calmo() { if (dono >= 0 || folga > 0) return false; for (float q : pediu) if (rel - q < .12f) return false; return true; }
// ---------- letreiro ----------
struct Faixa { string a, b; Col c; float t; bool lugar = false; }; static vector<Faixa> fx_; static float fT = 4.2f; static bool fL = false;
float faixaT() { return fT; } static void poeFaixa(const Faixa& q) { G.banner = q.a; G.bannerSub = q.b; G.bannerC = q.c; fL = q.lugar; fT = clampf((letras(q.a) + letras(q.b)) / 15.f + 1.7f, fx_.empty() ? 3.4f : 2.8f, 6.5f); G.bannerT = fT; }
void faixaJa(const string& a, const string& b, Col c) { if (G.bannerT > 1.f && fT - G.bannerT < 1.6f && G.banner != a) fx_.insert(fx_.begin(), { G.banner, G.bannerSub, G.bannerC, 0, fL }); poeFaixa({ a, b, c, 0, false }); dono = LETREIRO; pediu[LETREIRO] = rel; }
void faixa(const string& a, const string& b, Col c, bool ja) { if (ja) { faixaJa(a, b, c); return; } if (G.bannerT > .6f && G.banner == a) return; for (auto& q : fx_) if (q.a == a) return; /* o mesmo nome duas vezes vira um */ fx_.push_back({ a, b, c, 0, false }); }
static void tiraLugar() { for (size_t i = 0; i < fx_.size();) if (fx_[i].lugar) fx_.erase(fx_.begin() + i); else i++; }
void faixaLugar(const string& a, const string& b, Col c) { tiraLugar(); if (G.bannerT > .6f && G.banner == a) return; if (fL && fT - G.bannerT > 1.2f) G.bannerT = std::min(G.bannerT, .35f); for (auto& q : fx_) if (q.a == a) return; fx_.push_back({ a, b, c, 0, true }); pedido(LETREIRO, a); }
void calaLugar() { tiraLugar(); if (fL || fT - G.bannerT > fT * .6f) G.bannerT = std::min(G.bannerT, .25f); }
void calaFaixa() { fx_.clear(); G.bannerT = 0; }
// ---------- aviso curto ----------
struct Curto { string s; int k; float t, ate; }; static vector<Curto> cs; static int noAr = -1; static bool resp = false; /* o que esta no ar responde a uma tecla */ static float cT = 3.2f; static float curtoDur(const string& s) { return clampf(letras(s) / 17.f + 1.3f, 2.4f, 6.5f); }
static void poeCurto(const string& s, int k, bool r = false) { resp = r; G.toast = s; G.toastT = cT = curtoDur(s); noAr = k; }
static void enfila(const string& s, int k, float ate) { if (s.empty() || (G.toastT > 0 && G.toast == s)) return; for (auto& q : cs) if (q.s == s) return; size_t i = cs.size(); while (i > 0 && PR[cs[i - 1].k] > PR[k]) i--; cs.insert(cs.begin() + i, { s, k, 0, ate }); }
void curto(const string& s) { // resposta a uma tecla, tela aberta ou briga: na hora. O resto espera a vez
    if (G.state == GS_PLAY && tecla > .7f && G.scr == SC_NONE && briga <= 0) { enfila(s, AVISO, 7); return; } if (G.toastT > 0 && noAr >= 0 && !resp && G.toast != s && cT - G.toastT < cT * .6f) cs.insert(cs.begin(), { G.toast, noAr, 0, noAr == AVISO ? 15.f : 40.f }); /* noticia interrompida antes de ser lida volta depois */ poeCurto(s, AVISO, tecla <= .7f || G.scr != SC_NONE); }
void noticia(const string& s) { enfila(s, NOTICIA, 60); } void dica(const string& s) { enfila(s, LEMBRETE, 240); }
// ---------- relogio ----------
void quadro(float dt) {
    rel += dt; folga = std::max(0.f, folga - dt); tecla = In.use || In.heal || In.craft || In.monta ? 0 : tecla + dt; if (dono == DICA || dono == LEMBRETE) semDica = 0; else semDica += dt;
    static float ve = 0; if ((ve -= dt) <= 0) { ve = .2f; briga = saque::perigo() ? 1.2f : std::max(0.f, briga - .2f); } calma = briga > 0 ? calma + dt : 0; if (dono >= 0 && rel - pediu[dono] > .12f) { dono = -1; folga = .55f; }
    if (G.bannerT > 0) { G.bannerT -= dt; vez(LETREIRO); } else if (!fx_.empty()) { for (size_t i = 0; i < fx_.size();) if ((fx_[i].t += dt) > 30) fx_.erase(fx_.begin() + i); else i++; if (!fx_.empty() && vez(LETREIRO)) { const Faixa q = fx_[0]; fx_.erase(fx_.begin()); poeFaixa(q); } }
    for (size_t i = 0; i < cs.size();) if ((cs[i].t += dt) > cs[i].ate) cs.erase(cs.begin() + i); else i++; if (G.toastT > 0) { G.toastT -= dt; if (noAr >= 0 && (noAr != AVISO || dono == AVISO)) vez(noAr); } else if (!cs.empty() && vez(cs[0].k)) { const Curto q = cs[0]; cs.erase(cs.begin()); poeCurto(q.s, q.k); }
}
void parado(float dt) { if (G.toastT > 0 && noAr == AVISO && G.scr != SC_DIALOG) G.toastT -= dt; /* na conversa o aviso fica escondido: espera ela acabar */ if (G.bannerT > 0 && fT - G.bannerT > 1.4f) G.bannerT -= dt; } /* quem ja abriu conversa ou tela leu o letreiro: ele nao volta depois */
void zera() { fx_.clear(); cs.clear(); dono = noAr = -1; folga = briga = calma = 0; tecla = 9; semDica = 99; for (auto& q : pediu) q = rel - 9; }
#ifndef SEM_TESTE
// ---------- medida: o que esta escrito na tela a cada quadro, para contar quantos avisos e quantos ao mesmo tempo ----------
static const char* CN[CANAIS] = { "letreiro","aviso","cartao","maestria","lugar","gigante","entrada","dica","fala","tecla" };
struct Visto { int c; string s; float x, y, w, h, t; bool on; }; static vector<Visto> vivos; static vector<string> linhas; static std::map<string, int> sorte; static int nEv[CANAIS] = {}, nPed[CANAIS] = {}, nCorta = 0, nTot = 0, maxJ = 0; static double seg = 0, seg2 = 0, seg3 = 0, cob[CANAIS + 1][CANAIS] = {}; static std::map<string, int> sons; static bool diz = false; static vector<double> quando;
static float precisa(const string& s) { int n = 0; for (char q : s) n += (q & 0xC0) != 0x80; return .6f + n / 17.f; }
void visto(int c, const string& s, float x, float y, float w, float h) { for (auto& v : vivos) if (v.c == c && v.s == s) { v.x = x; v.y = y; v.w = w; v.h = h; v.on = true; return; } vivos.push_back({ c, s, x, y, w, h, 0, true }); if (c < FALA) { nEv[c]++; nTot++; quando.push_back(seg); } else nEv[c]++; if (diz && c != TECLA) logf("   [%s %.1f] %s: %s", timeStr().c_str(), seg, CN[c], s.c_str()); }
void pedido(int c, const string&) { nPed[c]++; } void som(const char* n) { sons[n]++; }
static void fecha(const Visto& v) { const bool curta = v.t < precisa(v.s) * .8f; if (v.c < FALA) { int& q = sorte[string(1, char(65 + v.c)) + v.s]; q = std::max(q, curta ? 1 : 2); } if (v.c < FALA && curta) { nCorta++; linhas.push_back(fmt("%s %.1fs de %.1fs: %s", CN[v.c], v.t, precisa(v.s), v.s.c_str())); } }
void olha(float dt) {
    if (G.state != GS_PLAY || !G.cur) return; if (G.scr == SC_NONE) seg += dt; int n = 0; const V2 a = gfx::toScreen(P.p + V3(0, 1.65f, 0)), b = gfx::toScreen(P.p); const float S = (float)ui::S, hx = a.x / S - 6, hy = a.y / S + 1, hw = 12, hh = (b.y - a.y) / S - 3; auto bate = [](float x, float y, float w, float h, const Visto& v) { return x < v.x + v.w && v.x < x + w && y < v.y + v.h && v.y < y + h; };
    for (size_t i = 0; i < vivos.size();) { Visto& v = vivos[i]; if (!v.on) { fecha(v); vivos.erase(vivos.begin() + i); continue; } v.t += dt; n += v.c < FALA; if (P.dead < 0 && G.scr == SC_NONE && bate(hx, hy, hw, hh, v)) cob[CANAIS][v.c] += dt; for (size_t j = 0; j < i; j++) if (bate(v.x, v.y, v.w, v.h, vivos[j])) cob[std::min(v.c, vivos[j].c)][std::max(v.c, vivos[j].c)] += dt; i++; }
    if (diz) { static int du = -9; if (du != dono) { du = dono; static const char* DN[FILAS] = { "letreiro","mundo","cartao","maestria","lugar","gigante","entrada","dica","-","-","novidade","lembrete" }; logf("   (%.1f vez de %s%s)", seg, dono < 0 ? "ninguem" : DN[dono], briga > 0 ? ", briga" : ""); } }
    for (auto& v : vivos) v.on = false; maxJ = std::max(maxJ, n); if (n > 1) seg2 += dt; if (n > 2) seg3 += dt;
}
static void zeraConta() { vivos.clear(); linhas.clear(); for (int i = 0; i < CANAIS; i++) { nEv[i] = nPed[i] = 0; for (int j = 0; j <= CANAIS; j++) cob[j][i] = 0; } nCorta = nTot = maxJ = 0; sorte.clear(); seg = seg2 = seg3 = 0; sons.clear(); quando.clear(); }
static void conta(const string& nome) {
    const double m = std::max(.01, seg / 60); string s, c, o; for (int i = 0; i < FALA; i++) if (nEv[i] || nPed[i]) s += fmt(" %s %d%s", CN[i], nEv[i], nPed[i] > nEv[i] ? fmt("(de %d)", nPed[i]).c_str() : ""); int pico = 0; for (size_t i = 0; i < quando.size(); i++) { int k = 0; for (size_t j = i; j < quando.size() && quando[j] < quando[i] + 30; j++) k++; pico = std::max(pico, k); }
    for (int i = 0; i <= CANAIS; i++) for (int j = 0; j < CANAIS; j++) if (cob[i][j] > .25) c += fmt(" %s+%s %.1fs", i == CANAIS ? "HEROI" : CN[i], CN[j], cob[i][j]); int ns = 0; vector<std::pair<int, string>> v; for (auto& q : sons) { ns += q.second; v.push_back({ q.second, q.first }); } std::sort(v.rbegin(), v.rend()); for (size_t i = 0; i < v.size() && i < 9; i++) o += fmt(" %s %d", v[i].second.c_str(), v[i].first);
    logf("AVISOS %s: %.1f min, %d avisos = %.1f por min, pico %d em 30s |%s | falas %d | juntos: ate %d, 2+ em %.0f%% do tempo, 3+ em %.0f%% | cortados %d | um por cima do outro:%s", nome.c_str(), m, nTot, nTot / m, pico, s.c_str(), nEv[FALA], maxJ, 100 * seg2 / std::max(1., seg), 100 * seg3 / std::max(1., seg), nCorta, c.empty() ? " nada" : c.c_str()); int nunca = 0; string quais; for (auto& q : sorte) if (q.second < 2) { nunca++; quais += "\n  NUNCA LIDO " + string(CN[q.first[0] - 65]) + ": " + q.first.substr(1); } logf("LIDOS %s: %d textos diferentes, %d nunca ficaram tempo de ler%s", nome.c_str(), (int)sorte.size(), nunca, quais.c_str()); logf("SONS %s: %.1f por min |%s", nome.c_str(), ns / m, o.c_str()); for (size_t i = 0; i < linhas.size() && i < 14; i++) logf("  CORTADO %s", linhas[i].c_str());
}
static struct Liga { Liga() { comandosDev()["avisos"] = [](const vector<string>& a) { /* avisos zera | avisos diz | avisos nome (conta e zera) */ const string q = a.size() > 1 ? a[1] : "-"; if (q == "zera") zeraConta(); else if (q == "diz") { diz = true; zeraConta(); } else { conta(q); zeraConta(); } }; comandosDev()["minutos"] = [](const vector<string>& a) { G.play = std::atof(a.size() > 1 ? a[1].c_str() : "0") * 60; }; } } liga;
#endif
}
