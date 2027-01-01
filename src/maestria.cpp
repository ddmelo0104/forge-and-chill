// Maestria: cada tipo de arma sobe de 1 a 10 com o uso. Estado proprio, gravado pelo gancho da frente "armas" (mestreIo).
#include "golpes.h"
#include "art.h"
#include "uikit.h"
#include "ar.h"
static constexpr int N = 26;
static struct { float xp[N]; u8 esc[N], viu[N]; } M; static int nivelTeste = 0; void mestreTeste(int n) { nivelTeste = n; }
static const float XPN[11] = { 0, 0, 40, 110, 230, 420, 700, 1100, 1650, 2400, 3400 };
static int nivelDe(float xp) { int n = 1; while (n < 10 && xp >= XPN[n + 1]) n++; return n; }
int maestria(int t) { const int i = armaIdx(t); return i < 0 ? 0 : nivelTeste ? nivelTeste : nivelDe(M.xp[i]); } int mestreEscolha(int t) { const int i = armaIdx(t); return i < 0 || maestria(t) < 6 ? 0 : M.esc[i]; }
void mestreZera() { M = {}; } void mestreIo(Ar& a) { int n = N; a & n; for (int i = 0; i < n && !a.bad; i++) { float x = i < N ? M.xp[i] : 0; u8 e = i < N ? M.esc[i] : 0, v = i < N ? M.viu[i] : 0; a & x; a & e; a & v; if (i < N) { M.xp[i] = clampf(x, 0, 1e6f); M.esc[i] = e > 2 ? 0 : e; M.viu[i] = v; } } }
// ---------- o que cada degrau da ----------
enum { X_ECO = 1, X_ESCUDO, X_CURA, X_GELO, X_TONTO, X_PUXA, X_PRESSA, X_AREA, X_RAPIDA, X_FORTE, X_SANGRA, X_CRITS };
struct Var { const char* n, * d; int x; }; struct Mest { const char* ult; /* o que o degrau 4 faz */ Var v[2]; const char* pn, * pd; };
static const Mest MS[N] = {
    { "A meia-lua voa mais longe e bate mais.", { { "Lua dobrada", "O Corte Crescente sai de novo logo depois, mais fraco.", X_ECO }, { "Lua guardiã", "O Corte Crescente dá um escudo de 14% da sua vida.", X_ESCUDO } }, "Embalo", "Fechar a sequência dá 15% de ritmo por 3 segundos." },
    { "O giro dá uma segunda volta, mais larga.", { { "Olho do furacão", "O Ciclone puxa quem está em volta antes de girar.", X_PUXA }, { "Mão pesada", "Ciclone 35% mais forte, mas demora um pouco mais a voltar.", X_FORTE } }, "Peso morto", "Enquanto golpeia, você apanha 25% menos." },
    { "As costas doem mais.", { { "Fantasma ligeiro", "Passo Fantasma volta 30% mais depressa.", X_RAPIDA }, { "Três sombras", "Os próximos três golpes são críticos, não só um.", X_CRITS } }, "Pé leve", "Acertar pelas costas adianta a habilidade em 1 segundo." },
    { "O sangramento quase dobra.", { { "Dois machados", "O arremesso se repete logo depois, mais fraco.", X_ECO }, { "Machado cego", "O arremesso faz sangrar quem está por perto.", X_SANGRA } }, "Faro", "15% a mais de dano em quem sangra." },
    { "A rachadura vai mais longe e atordoa mais.", { { "Abalo maior", "O Terremoto alcança 35% mais longe.", X_AREA }, { "Chão mudo", "O Terremoto atordoa quem está em volta.", X_TONTO } }, "Cabeça dura", "20% a mais de dano em quem está atordoado." },
    { "Um segundo furo segue o primeiro.", { { "Vai e vem", "A Investida volta 30% mais depressa.", X_RAPIDA }, { "Ponta de gelo", "A Investida congela quem está perto da chegada.", X_GELO } }, "Distância é saúde", "20% a mais de dano em quem está a mais de dois passos." },
    { "Cada alvo puxado devolve um pouco de vida.", { { "Colheita farta", "A Colheita Sombria alcança 35% mais longe.", X_AREA }, { "Colheita dobrada", "A Colheita se repete logo depois, mais fraca.", X_ECO } }, "Hora certa", "Quem cai pela foice devolve 2% da sua vida." },
    { "O corte atrasado corta mais.", { { "Lâmina fria", "O Corte Relâmpago congela quem ficou por perto.", X_GELO }, { "Sede de saque", "Os próximos três golpes depois dele são críticos.", X_CRITS } }, "Primeiro risco", "O primeiro golpe em quem está inteiro é sempre crítico." },
    { "As duas voltas da bola vão mais longe.", { { "Meteoro gordo", "O Meteoro explode 35% maior.", X_AREA }, { "Dois meteoros", "Outro Meteoro cai logo depois, mais fraco.", X_ECO } }, "Embalada", "Cada acerto seguido soma 4% de dano, até 20%." },
    { "Saem cinco flechas em vez de três.", { { "Nuvem carregada", "A Chuva cobre 35% mais chão.", X_AREA }, { "Chuva rala", "A Chuva volta 30% mais depressa.", X_RAPIDA } }, "Olho longe", "20% a mais de dano em quem está a mais de seis passos." },
    { "O virote de coice explode no fim.", { { "Mais pólvora", "Virotes 35% mais fortes, recarga um pouco maior.", X_FORTE }, { "Segunda leva", "Mais três virotes logo depois, mais fracos.", X_ECO } }, "Gatilho quente", "Cada abate apressa os próximos três tiros." },
    { "O orbe cresce até quase o dobro.", { { "Meteoro gêmeo", "Cai outro Meteoro logo depois, menor.", X_ECO }, { "Céu aberto", "O Meteoro estoura 35% maior.", X_AREA } }, "Corrente arcana", "O orbe gordo que acerta adianta a habilidade em 1 segundo." },
    { "O capítulo sai com sete folhas.", { { "Nota de rodapé", "A Legião dá um escudo de 14% da sua vida.", X_ESCUDO }, { "Edição de bolso", "A Legião volta 30% mais depressa.", X_RAPIDA } }, "Leitura em dia", "A cada 12 acertos, um escudo de 4% da sua vida." },
    { "Os dois discos saem maiores.", { { "Ciranda larga", "Os discos da Dança alcançam 35% mais longe.", X_AREA }, { "Ciranda ligeira", "A Dança dá 25% de ritmo por 4 segundos.", X_PRESSA } }, "Volta certa", "O disco que volta bate 30% mais forte." },
    { "O empurrão no fim da rajada dói muito mais.", { { "Duzentos Punhos", "A enxurrada se repete, mais fraca.", X_ECO }, { "Punho de ferro", "Os Cem Punhos atordoam quem está perto.", X_TONTO } }, "Sangue quente", "A cada 10 acertos, 20% de ritmo por 3 segundos." },
    { "O laço traz até quatro de uma vez.", { { "Laço cortante", "O Laço faz sangrar quem ele traz.", X_SANGRA }, { "Nó de marinheiro", "O Laço atordoa quem ele traz.", X_TONTO } }, "Respeito", "Quem apanha do chicote bate 15% mais fraco por 3 segundos." },
    { "O redemoinho dá mais um corte.", { { "Passo ligeiro", "A Dança volta 30% mais depressa.", X_RAPIDA }, { "Fôlego de dança", "A Dança cura 6% da sua vida.", X_CURA } }, "Cadência", "Cada acerto seguido dá 2% de ritmo, até 20%." },
    { "A sentença alcança quem está abaixo de 45% da vida.", { { "Pena maior", "Meia-Lua 35% mais forte, recarga um pouco maior.", X_FORTE }, { "Ordem no pátio", "A Meia-Lua atordoa quem foi puxado.", X_TONTO } }, "Sem recurso", "30% a mais de dano em quem está abaixo de 35% da vida." },
    { "A última ponta vira um crítico maior.", { { "Resposta pronta", "O Contratempo volta 30% mais depressa.", X_RAPIDA }, { "Etiqueta", "Depois dele, os próximos três golpes são críticos.", X_CRITS } }, "Olho no olho", "Esquivar no último instante deixa três golpes críticos." },
    { "A investida vai mais longe e protege mais.", { { "Muro dobrado", "O Disco dá mais 14% de escudo.", X_ESCUDO }, { "Disco teimoso", "O Disco volta 30% mais depressa.", X_RAPIDA } }, "Casco grosso", "Com escudo de pé, você bate 15% mais forte." },
    { "Sai mais chumbo pelos dois canos.", { { "Bala teimosa", "Outro tiro de canhão logo depois, mais fraco.", X_ECO }, { "Susto geral", "O Tiro de Canhão atordoa quem está perto.", X_TONTO } }, "À queima-roupa", "30% a mais de dano em quem está a dois passos." },
    { "O acorde alcança mais longe.", { { "Refrão", "A Canção dá 25% de ritmo por 4 segundos.", X_PRESSA }, { "Bis", "A Canção volta 30% mais depressa.", X_RAPIDA } }, "Ouvido absoluto", "O acorde com três notas ou mais cura 2% da sua vida." },
    { "A onda vai mais longe.", { { "Maré alta", "O Maremoto é 35% mais forte, recarga um pouco maior.", X_FORTE }, { "Repuxo", "O Maremoto puxa quem está em volta antes de quebrar.", X_PUXA } }, "Ferro velho", "Todo golpe faz cambalear por um instante." },
    { "O pé de vento sai maior e dura mais.", { { "Dois tufões", "Outro Tufão logo depois, menor.", X_ECO }, { "Brisa boa", "O Tufão dá 25% de ritmo por 4 segundos.", X_PRESSA } }, "Vento a favor", "Fechar a sequência deixa você 12% mais ligeiro por 4 segundos." },
    { "O bife amacia ainda mais.", { { "Faca afiada", "O Picadinho faz sangrar quem está por perto.", X_SANGRA }, { "Prova do chef", "O Picadinho cura 6% da sua vida.", X_CURA } }, "Provadinha", "Cada abate cura 3% da sua vida." },
    { "A fincada marca mais fundo.", { { "Bandeira de paz", "Fincar cura 6% da sua vida.", X_CURA }, { "Bandeira de guerra", "Fincar atordoa quem está perto.", X_TONTO } }, "Moral alta", "Os golpes depois da fincada batem 20% mais forte, não 10%." },
};
struct Degrau { const char* n, * d; };
static Degrau degrau(int t, int n) { const int i = std::max(0, armaIdx(t)); switch (n) { case 1: return { "Jeito próprio", "A sequência da arma e o golpe de arrancada." }; case 2: return { "Golpe carregado", "Segure o botão direito, espere brilhar e solte." }; case 3: return { "Mão firme", "5% a mais de dano, e a arrancada faz cambalear." }; case 4: return { "Último golpe II", MS[i].ult }; case 5: return { "Fôlego", "5% a mais de ritmo, e a sequência espera o dobro por você." }; case 6: return { "Duas lições", "Escolha uma variação da habilidade. Pode trocar quando quiser." }; case 7: return { "Braço pronto", "O carregado fica pronto 25% mais depressa." }; case 8: return { MS[i].pn, MS[i].pd }; case 9: return { "Mão de mestre", "7% a mais de dano, e o carregado cheio é sempre crítico." }; default: return { "Forma desperta", "A arma acorda: muda de forma, e o último golpe ecoa." }; } }
// ---------- momento ----------
static struct { float embalo = 0, vento = 0, punho = 0, segT = 0, costas = 0, xpT = 0, bate = 0; int seg = 0, folhas = 0, socos = 0, tiros = 0, crits = 0, eco = 0; u32 alvo = 0; bool cajado = false; vector<std::pair<u32, float>> fraco; /* quem apanhou do chicote */ } E;
struct Cartao { int t; int n; /* nivel novo, ou 0 = primeira vez com a arma */ float s = 0; }; static vector<Cartao> cart; static int maoT = -1; static float maoS = 0;
void mestreLimpa() { E = {}; cart.clear(); maoT = -1; maoS = 0; }
static bool pas(int t, int q) { return t == q && maestria(t) >= 8; } static int mao() { return held().ok() ? held().type - 1 : -1; }
float mestreMul(const Mob& m, const Hit& h) {
    const int t = mao(), n = maestria(t); if (n < 3) return 1; float k = n >= 9 ? 1.12f : 1.05f; if (n < 8) return k; const float d = distXZ(m.p, P.p) - m.r; (void)h;
    switch (t) { case W_MACHADO: if (m.s.on(S_BLEED)) k *= 1.15f; break; case W_MARTELO: if (m.s.on(S_STUN)) k *= 1.20f; break; case W_LANCA: if (d > 1.6f) k *= 1.20f; break; case W_MANGUAL: k *= 1 + .04f * std::min(5, E.seg); break; case W_ARCO: if (d > 5.5f) k *= 1.20f; break; case W_ALABARDA: if (m.hp < m.mhp * .35f) k *= 1.30f; break; case W_ESCUDO: if (P.shield > 0) k *= 1.15f; break; case W_BACAMARTE: if (d < 1.9f) k *= 1.30f; break; default: break; } return k;
}
float mestreCrit(const Mob& m) { const int t = mao(); return E.crits > 0 || (pas(t, W_KATANA) && m.hp >= m.mhp * .999f) || (maestria(t) >= 9 && golpeDado() == 3 && golpeCheio()) ? 1.f : 0.f; }
float mestreRitmo() { const int t = mao(), n = maestria(t); float k = n >= 5 ? 1.05f : 1.f; if (E.embalo > 0) k *= 1.15f; if (E.punho > 0) k *= 1.20f; if (E.eco > 0) k *= 1.f; if (E.tiros > 0 && t == W_BESTA) k *= 1.5f; if (pas(t, W_GEMEAS)) k *= 1 + .02f * std::min(10, E.seg); return k * (E.bate > 0 ? 1.25f : 1.f); }
float mestrePasso() { return E.vento > 0 ? 1.12f : 1.f; }
void mestreAmortece(float& d, Mob* q) { const int t = mao(); if (pas(t, W_ESPADAO) && P.atkT >= 0 && P.spinT <= 0) d *= .75f; if (q) for (auto& f : E.fraco) if (f.first == q->id) { d *= .85f; break; } }
void mestreGolpe(int t) { if (E.tiros > 0 && t == W_BESTA) E.tiros--; E.cajado = false; } // comecou um golpe
void mestreFechou(int t) { if (maestria(t) < 8) return; if (t == W_ESPADA) E.embalo = 3; if (t == W_LEQUE) E.vento = 4; } void mestreAcorde(int notas) { if (pas(mao(), W_LIRA) && notas >= 3) healPlayer(P.st.mhp * .02f); } bool mestreMoral() { return pas(mao(), W_ESTANDARTE); }
static void ganha(int t, float x) {
    const int i = armaIdx(t); if (i < 0 || x <= 0) return; const int a = nivelDe(M.xp[i]); if (a >= 10) return; M.xp[i] += x; const int b = nivelDe(M.xp[i]); if (b <= a) return; for (int n = a + 1; n <= b; n++) cart.push_back({ t, n }); recalcStats();
}
void mestreAcertou(Mob& m, const Hit& h, float d, bool crit) {
    const int t = mao(), i = armaIdx(t); if (i < 0 || h.noproc || !h.mine) return; (void)d; (void)crit; const bool boneco = m.D().key == "boneco_treino"; if (!boneco && !critter(m) && E.xpT <= 0) { E.xpT = .16f; ganha(t, golpeDado() == 2 ? 2.5f : golpeDado() == 3 ? 2.f : 1.f); }
    if (E.crits > 0) E.crits--; if (E.segT > 0 && E.alvo) E.seg = std::min(20, E.seg + 1); else E.seg = 1; E.alvo = m.id; E.segT = 2.2f; if (golpeDado() == 1 && maestria(t) >= 3 && !m.boss && !(m.D().fl & MF_BIG)) applyStatus(m.s, S_STUN, .3f); if (maestria(t) < 8) return;
    switch (t) { case W_ADAGA: { V3 v = m.p - P.p; v.y = 0; if (E.costas <= 0 && dot(norm(v), fwd(m.yaw)) > .35f) { E.costas = .3f; for (int k = 0; k < 2; k++) P.abCd[k] = std::max(0.f, P.abCd[k] - 1.f); fx::burst(P.p + V3(0, .9f, 0), 3, hex(0xc0a0ff), hex(0x5030a0), 1.8f, 3, .3f, PT_STAR, true); } break; }
    case W_CAJADO: if (golpeDado() == 2 && !E.cajado) { E.cajado = true; for (int k = 0; k < 2; k++) P.abCd[k] = std::max(0.f, P.abCd[k] - 1.f); } break; case W_GRIMORIO: if (++E.folhas >= 12) { E.folhas = 0; P.shield = std::max(P.shield, std::min(P.st.mhp * .25f, P.shield + P.st.mhp * .04f)); fx::ring(P.p, 1.f, hex(0xf0dcb0), .4f, .10f); } break;
    case W_MANOPLA: if (++E.socos >= 10) { E.socos = 0; E.punho = 3; fx::ring(P.p, .9f, hex(0xff9050), .35f, .12f); } break; case W_CHICOTE: { bool ja = false; for (auto& f : E.fraco) if (f.first == m.id) f.second = 3, ja = true; if (!ja && E.fraco.size() < 24) E.fraco.push_back({ m.id, 3.f }); break; }
    case W_ANCORA: if (!m.boss && !(m.D().fl & MF_BIG)) applyStatus(m.s, S_STUN, .22f); break; default: break; }
}
void mestreMorreu(Mob& m) { const int t = mao(); if (armaIdx(t) < 0 || m.noDrop || critter(m) || m.D().key == "boneco_treino") return; ganha(t, m.boss ? 60.f + 4 * m.lvl : (4 + m.lvl / 3.f) * (m.elite ? 2.5f : 1.f)); if (maestria(t) < 8) return; if (t == W_FOICE) healPlayer(P.st.mhp * .02f); if (t == W_CUTELO) healPlayer(P.st.mhp * .03f); if (t == W_BESTA) E.tiros = 3; }
void mestreRolou(bool perf) { if (perf && pas(mao(), W_FLORETE)) { E.crits = 3; fx::text(P.p + V3(0, 1.9f, 0), "Olho no olho", hex(0xf0d8ff), .9f); } }
// ---------- as duas licoes da habilidade ----------
static float ecoando = 0; static int lic(int t) { const int e = mestreEscolha(t); return e ? MS[armaIdx(t)].v[e - 1].x : 0; }
float mestreHabW(int t) { return (lic(t) == X_FORTE ? 1.35f : 1.f) * (ecoando > 0 ? ecoando : 1.f); } float mestreHabAr(int t) { return (lic(t) == X_AREA ? 1.35f : 1.f) * (ecoando > 0 ? .9f : 1.f); } float mestreHabCd(int t) { const int x = lic(t); return x == X_RAPIDA ? .70f : x == X_FORTE ? 1.20f : 1.f; }
static vector<u32> volta(float R) { vector<u32> v; for (auto& m : G.mobs) if (hostile(m) && !critter(m) && m.dead < 0 && distXZ(m.p, P.p) < R + m.r && std::fabs(m.p.y - P.p.y) < 3) v.push_back(m.id); return v; }
void mestreHab(int k, int t, float W, Col c) { // chamado logo que a habilidade comeca
    if (ecoando > 0) return; const int x = lic(t); const float ar = std::sqrt(P.st.area); switch (x) {
    case X_ECO: later(.62f, [=] { if (P.dead >= 0 || mao() != t || P.swimming || P.rollT >= 0) return; ecoando = .45f; const float a = P.abCd[k], b = P.abMax[k]; P.abCd[k] = 0; useAbility(k); P.abCd[k] = a; P.abMax[k] = b; ecoando = 0; }); break;
    case X_ESCUDO: later(.05f, [=] { P.shield = std::max(P.shield, std::min(P.st.mhp * .45f, P.shield + P.st.mhp * .14f)); fx::ring(P.p, 1.3f, hex(0xffe8b0), .5f, .14f); snd::play("escudo", P.p, .4f, 1.3f); }); break; case X_CURA: healPlayer(P.st.mhp * .06f); break; case X_PRESSA: E.bate = 4; fx::ring(P.p, 1.2f, c, .4f, .12f); break;
    case X_GELO: later(.42f, [=] { for (u32 id : volta(3.4f * ar)) if (Mob* m = mobById(id)) applyStatus(m->s, m->boss ? S_SLOW : S_FREEZE, m->boss ? 1.5f : 1.2f); fx::ring(P.p, 3.4f * ar, hex(0x90e0ff), .5f, .2f); fx::elem(P.p + V3(0, .5f, 0), EL_ICE, 14); snd::play("freeze", P.p, .6f); }); break;
    case X_TONTO: later(.40f, [=] { for (u32 id : volta(4.2f * ar)) if (Mob* m = mobById(id)) applyStatus(m->s, S_STUN, m->boss ? .35f : 1.1f); fx::ring(P.p, 4.2f * ar, hex(0xffe090), .45f, .18f); }); break; case X_SANGRA: later(.30f, [=] { for (u32 id : volta(4.4f * ar)) if (Mob* m = mobById(id)) { applyStatus(m->s, S_BLEED, 5, W * .16f); fx::burst(m->p + V3(0, .6f, 0), 5, hex(0xd02838), hex(0x601018), 2.6f, 3, .4f); } }); break;
    case X_PUXA: { const V3 q = P.p + fwd(P.yaw) * 1.1f; for (u32 id : volta(5.f * ar)) if (Mob* m = mobById(id)) if (!m->boss && m->D().ai != AI_TURRET) { V3 v = q - m->p; v.y = 0; const float L = len(v); if (L > .4f) m->push += v * (std::min(14.f, L * 5.f) * ((m->D().fl & MF_BIG) ? .4f : 1.f) / L); } fx::ring(P.p, 5.f * ar, c, .35f, .14f); break; } case X_CRITS: later(.3f, [] { E.crits = 3; }); break; default: break; }
}
