// O comeco da jornada: a ferreira chama, o heroi forja a primeira arma, uma trilha de fagulhas mostra o caminho
// e as dicas aparecem quando fazem falta. G.inicio[0] guarda o passo (0 = jornada antiga, com o comeco de antes):
// 1 falar com Brunhilda, 2 forjar a primeira arma, 3 mostrar a ela, 4 daqui em diante segue G.story. G.inicio[1]: dicas ja aprendidas
#include "avisos.h"
#include "game.h"
#include "gen.h"
#include "gfx.h"
#include "input.h"
#include "objs.h"
#include "tex.h"
namespace {
enum { D_ANDA, D_ATACA, D_ROLA, D_HAB, D_VEIO, D_MOCHILA, D_MAPA, D_GIRA, D_POCAO, D_POCAO2, D_COZINHA, D_CASA, D_EMPUNHA };
bool sabe(int d) { return G.inicio[1] >> d & 1; } void aprende(int d) { if (sabe(d)) return; G.inicio[1] |= 1 << d; snd::ui("tick", .5f, 1.4f); }
int ferreira() { for (size_t i = 0; i < G.npcs.size(); i++) if (G.npcs[i].town == 0 && G.npcs[i].role == "ferreiro") return (int)i; return -1; }
u32 semF = 0; V3 bigP, forP; bool temB = false, temF = false; int fx0 = 0, fz0 = 0;
void oficina() { /* a bigorna e a fornalha mais perto da casa da ferreira */
    if (semF == G.seed + 1) return; const int i = ferreira(); if (i < 0 || !G.layers.count(0)) return; semF = G.seed + 1; temB = temF = false; const Layer& l = *G.layers[0]; static const int bg = objId("bigorna"), fo = objId("fornalha"); const V3 h = G.npcs[i].home; float mb = 1e9f, mf = 1e9f;
    for (int z = ifloor(h.z) - 16; z <= ifloor(h.z) + 16; z++) for (int x = ifloor(h.x) - 16; x <= ifloor(h.x) + 16; x++) { if (!l.in(x, z)) continue; const int o = l.o(x, z); if (o != bg && o != fo) continue; const V3 c(x + .5f, floorAt(l, x + .5f, z + .5f), z + .5f); const float d = distXZ(c, h); if (o == bg && d < mb) { mb = d; bigP = c; temB = true; } if (o == fo && d < mf) { mf = d; forP = c; fx0 = x; fz0 = z; temF = true; } }
}
int naFornalha() { /* 0 vazia, 1 derretendo, 2 lingote pronto, 3 sem combustivel */ oficina(); if (!temF) return 0; const TileEnt* e = G.layers[0]->ent(fx0, fz0); if (!e || e->items.size() < 3) return 0; return e->items[2].ok() ? 2 : e->items[0].ok() && e->items[0].n >= 2 ? e->b > 0 || e->items[1].ok() ? 1 : 3 : 0; }
int comidas() { int n = 0; for (auto& q : P.inv) if (q.ok() && !q.type && !q.prato && (itemDef(q.id).key == "carne" || itemDef(q.id).key == "cogumelo" || itemDef(q.id).key == "baga" || itemDef(q.id).kind == IK_FISH)) n += q.n; return n; }
int soma(int kind) { int n = 0; for (auto& q : P.inv) if (q.ok() && !q.type && itemDef(q.id).kind == kind) n += q.n; return n; }
static bool querFundir() { return soma(IK_ORE) >= 2 && soma(IK_INGOT) - G.inicio[4] < 3; } // ate render tres lingotes novos, o passo e a fornalha
bool escada(int para, V3& p) { float b = 1e9f; for (auto& q : G.cur->ents) if (q.second.kind == TE_STAIRS && q.second.a == para) { const V3 c(q.first % G.cur->w + .5f, 0, q.first / G.cur->w + .5f); if (const float d = distXZ(c, P.p); d < b) { b = d; p = c; } } return b < 1e8f; }
bool veioPerto(float R, V3& p) { const Layer& l = *G.cur; float b = R; const int cx = ifloor(P.p.x), cz = ifloor(P.p.z), r = (int)R; for (int z = cz - r; z <= cz + r; z++) for (int x = cx - r; x <= cx + r; x++) { if (!l.in(x, z)) continue; const int o = l.o(x, z); if (!o || o == O_REF) continue; const ObjDef& d = objDef(o); if (d.tier > 1 || d.key.compare(0, 5, "veio_")) continue; const V3 c(x + .5f, 0, z + .5f); if (const float q = distXZ(c, P.p); q < b) { b = q; p = c; } } return b < R; }
vector<V3> trilha; float tT = 0, passo = 0, chama = 2, dicaT = 0, andou = 0, venT = 0; V3 ultP, alvo, venP; bool temAlvo = false, venOk = false; int dica = -1; float pocaoCd = 0;
}
// Mina-Escola: a caverna da primeira descida. Jornada nova ganha ali uma sala clara, sem bicho, com cobre e estanho de sobra
static bool escolaOnde(int& x, int& z) { static u32 sm = 0; static int X = 0, Z = 0; static bool tem = false; if (sm != G.seed + 1) { if (!G.layers.count(0) || G.W.towns.empty()) return false; sm = G.seed + 1; tem = false; float b = 1e9f; const Layer& l = *G.layers[0]; const Town& T = G.W.towns[0]; for (auto& q : l.ents) if (q.second.kind == TE_STAIRS && q.second.a == LID_CAVE1) { const int a = q.first % l.w, c = q.first / l.w; if (const float d = std::hypot((float)a - T.x, (float)c - T.z); d < b) { b = d; X = a; Z = c; tem = true; } } } x = X; z = Z; return tem; }
bool naEscola(float x, float z, float R) { int a, c; return G.inicio[0] > 0 && G.cur && G.cur->id == 1 && escolaOnde(a, c) && std::hypot(x - a, z - c) < R; }
static void fazEscola() {
    int ex, ez; if (!escolaOnde(ex, ez) || !G.layers.count(1)) return; Layer& l = *G.layers[1]; const int lv = l.L(ex, ez), chao = floorOf(l.reg(ex, ez)); Rng r(G.seed * 31 + 5);
    for (auto it = l.ents.begin(); it != l.ents.end();) { const int x = it->first % l.w, z = it->first / l.w; if (it->second.kind == TE_SPAWN && std::hypot((float)x - ex, (float)z - ez) < 26) it = l.ents.erase(it); else ++it; }
    for (int j = -16; j <= 16; j++) for (int i = -16; i <= 16; i++) { const int x = ex + i, z = ez + j; const float d = std::hypot((float)i, (float)j); if (!l.in(x, z) || d > 16) continue; const u32 k = l.idx(x, z); if (d > 8.2f + vnoise(x * .35f, z * .35f, G.seed + 3) * 1.6f || d < 3 || l.blk[k] == B_BEDROCK) continue; const int o = l.obj[k]; if (o == O_REF || (o && l.ents.count(k))) continue; if (o && !l.blk[k] && objDef(o).tool == TL_NONE) continue; l.blk[k] = 0; l.data[k] = 0; l.obj[k] = 0; if (isLiquid(l.gnd[k])) l.gnd[k] = (u8)chao; l.lvl[k] = (u8)lv; l.touch(x, z); }
    { Layer& s = *G.layers[0]; for (int j = 0; j <= 8; j++) for (int i = -5; i <= 5; i++) if (s.in(ex + i, ez + j)) if (const int o = s.o(ex + i, ez + j); o && o != O_REF && !objDef(o).key.compare(0, 4, "arv_")) { removeObj(s, ex + i, ez + j); s.touch(ex + i, ez + j); } } /* a entrada aparece de longe */
    static const int cu = objId("veio_cobre"), es = objId("veio_estanho"), to = objId("tocha"); int n = 0; for (int i = 0; i < 18; i++) { const float a = i * TAU / 18 + .17f; const bool luz = i % 6 == 3; for (float d : { luz ? 5.2f : 6.4f, 5.6f, 7.2f }) { const int x = ex + (int)std::lround(std::cos(a) * d), z = ez + (int)std::lround(std::sin(a) * d); if (!l.in(x, z) || l.blk[l.idx(x, z)] || l.o(x, z) || l.L(x, z) != lv) continue; placeObj(l, x, z, luz ? to : n % 3 == 2 ? es : cu); if (!luz) n++; l.touch(x, z); break; } }
}
bool comecoPula = false; // os roteiros de teste comecam ja armados, como antes
bool comecoNovo() { return G.inicio[0] > 0; }
bool comecando() { /* ate a primeira arma, em qualquer lugar; depois, ate mostrar a segunda, so nas redondezas: quem for passear longe acha o mundo como ele e */ if (!G.inicio[0] || G.story >= 4 || !G.cur || G.W.towns.empty()) return false; return G.inicio[0] < 4 || std::hypot(G.W.towns[0].x - P.p.x, G.W.towns[0].z - P.p.z) < 260; }
bool comecoChama() { return G.story == 3 || (G.story == 0 && G.inicio[0] != 2); }
bool comecoGuia() { return comecoNovo() && G.story < 5 && G.set.hints && !G.cena; }
void comecoInicia() { // jornada nova: acorda ao lado da forja, sem arma
    G.inicio[0] = 1; G.inicio[1] = 0; fazEscola(); oficina(); const int i = ferreira(); if (i < 0 || !temB) return; Npc& n = G.npcs[i]; Layer& l = *G.layers[0];
    const int bx = ifloor(bigP.x), bz = ifloor(bigP.z); if (freeSpot(l, bx, bz - 1)) { n.p = n.goal = V3(bx + .5f, floorAt(l, bx + .5f, bz - .42f), bz - .42f); n.st = 1; n.inside = false; n.yaw = 0; n.stT = 999; }
    vector<V3> cam; V3 bom; float nota = -1e9f; for (int z = -2; z <= 7; z++) for (int x = -5; x <= 5; x++) { if (!freeSpot(l, bx + x, bz + z)) continue; const V3 c(bx + x + .5f, floorAt(l, bx + x + .5f, bz + z + .5f), bz + z + .5f); const float d = distXZ(c, bigP); if (d < 2.6f || d > 6.5f) continue; const float q = -std::fabs(d - 4.2f) + z * .35f - std::fabs((float)x) * .1f; if (q > nota && findPath(l, c, V3(bx + .5f, 0, bz + 1.5f), cam, 900)) { nota = q; bom = c; } }
    if (nota > -1e8f) { P.p = bom; P.yaw = std::atan2(bigP.x - bom.x, bigP.z - bom.z); G.cam = P.p; }
}
bool comecoAlvo(V3& p) { // para onde ir agora, na camada em que o heroi esta
    oficina(); const int camada = G.cur->id; bool ok = false; int cm = 0;
    if (G.story == 0) { const int i = ferreira(); if (G.inicio[0] == 2) { p = bigP; ok = temB; } else if (i >= 0) { p = G.npcs[i].inside ? G.npcs[i].home : G.npcs[i].p; ok = true; } }
    else if (G.story == 2) { const int f = naFornalha(); if (querFundir() || f) { p = forP; ok = temF; } else { p = bigP; ok = temB; } }
    else if (G.story == 1 && camada == 1) { if (venOk) p = venP; return venOk; }
    if (!ok) p = storyTarget(ok, cm);
    if (ok && camada != 0) { if (G.cur->kind == LK_CAVE) return escada(camada - 1, p); return false; } return ok;
}
int naFornalhaMinerio() { oficina(); if (!temF) return 0; const TileEnt* e = G.layers[0]->ent(fx0, fz0); if (!e || e->items.size() < 3) return 0; return (e->items[0].ok() ? e->items[0].n : 0) + (e->items[2].ok() ? e->items[2].n * 2 : 0); }
string comecoTexto() { // vazio: vale o texto de sempre
    if (!comecoNovo()) return ""; if (G.story == 0) return G.inicio[0] == 1 ? "Fale com Brunhilda, a ferreira ao lado da bigorna" : G.inicio[0] == 2 ? "Forje sua primeira arma na bigorna" : "Mostre a arma a Brunhilda";
    if (G.story == 1 && G.cur && G.cur->id == 0) return fmt("Siga as fagulhas até a Mina-Escola e traga minério (%d de 12)", std::min(12, minerioTrazido()));
    if (G.story == 2) { if (G.cur && G.cur->kind == LK_CAVE) return "Suba e leve o minério à fornalha da vila"; const int f = naFornalha(); return f == 2 ? "Pegue os lingotes prontos na fornalha" : f == 3 ? "Falta combustível: ponha carvão ou madeira na fornalha" : f == 1 ? "A fornalha está derretendo. Espere os lingotes" : querFundir() ? "Derreta o minério na fornalha: dois viram um lingote" : "Forje uma peça na bigorna com o metal que você trouxe"; }
    return "";
}
bool comecoDica(string& k, string& s) {
    if (dica < 0) return false; static string vaga; switch (dica) {
    case D_POCAO: k = "H"; s = "Vida baixa! Beba uma poção"; break; case D_ANDA: k = "WASD"; s = "Ande"; break; case D_ATACA: k = "Clique"; s = "Ataque na direção do mouse"; break; case D_ROLA: k = "Espaço"; s = "Role para escapar dos golpes"; break; case D_HAB: k = "Direito"; s = "Solte a habilidade da arma"; break;
    case D_VEIO: { const Item& h = held(); if (h.ok() && h.type - 1 == W_PICARETA) { k = "Clique"; s = "Segure para quebrar o veio"; } else { int q = -1; for (int i = 0; i < HOT && q < 0; i++) if (P.inv[i].ok() && P.inv[i].type - 1 == W_PICARETA) q = i; if (q < 0) return false; vaga = fmt("%d", (q + 1) % 10); k = vaga; s = "Pegue a picareta para minerar"; } break; }
    case D_MOCHILA: k = "Tab"; s = "Abra a mochila"; break; case D_MAPA: k = "M"; s = "Veja o mapa: a estrela é o seu objetivo"; break; case D_GIRA: k = "Q  R"; s = "Gire a câmera"; break; case D_EMPUNHA: { vaga.clear(); for (int i = 0; i < HOT && i < (int)P.inv.size(); i++) if (P.inv[i].ok() && P.inv[i].type && P.inv[i].type - 1 != W_MACHADINHA && isWeaponT(P.inv[i].type - 1)) { vaga = fmt("%d", (i + 1) % 10); break; } k = vaga; s = "Empunhe a sua arma"; break; } case D_COZINHA: k = "C"; s = "Crie uma fogueira para cozinhar o que você juntou"; break; case D_CASA: k = "E"; s = "Anoiteceu: durma na cama da sua casa ou na taverna"; break; default: return false; } return true;
}
static bool armaNaMao(); static bool armaNaBarra(); static void comecoVeste();
void comecoPasso(float dt) {
    if (!G.cur || P.dead >= 0) { dica = -1; return; }
    // a dica certa para agora: perigo primeiro
    { const float d = distXZ(ultP, P.p); if (d < 2) andou += d; ultP = P.p; } dicaT += dt; pocaoCd = std::max(0.f, pocaoCd - dt); static float drink = 0; if (P.drinkCd > drink + .5f && P.drinkCd > 0) { if (sabe(D_POCAO)) aprende(D_POCAO2); else aprende(D_POCAO); pocaoCd = 30; } drink = P.drinkCd;
    if (comecoNovo() && G.set.hints && G.scr == SC_NONE && !G.cena) {
        Mob* m = nearestFoe(P.p, 8); const bool luta = m && m->awake; int q = -1; const bool pocao = countItem(P.inv, itemId("pocao_vida")) + countItem(P.inv, itemId("pocao_vida2")) + countItem(P.inv, itemId("pocao_vida3")) > 0;
        if (andou > 1.5f) aprende(D_ANDA); if (luta && P.atkT >= 0) aprende(D_ATACA); if (P.rollT >= 0) aprende(D_ROLA); if (P.abCd[0] > 0) aprende(D_HAB); if (soma(IK_ORE) > 0) aprende(D_VEIO); if (In.rotL || In.rotR) aprende(D_GIRA);
        V3 v; if (!sabe(D_POCAO2) && pocao && P.hp < P.st.mhp * .45f && P.drinkCd <= 0 && P.curaCd <= 0) q = D_POCAO; else if (luta && !armaNaMao() && armaNaBarra()) q = D_EMPUNHA; else if (luta && !sabe(D_ATACA)) q = D_ATACA; else if (luta && !sabe(D_ROLA)) q = D_ROLA; else if (luta && !sabe(D_HAB) && held().ok() && held().type && isWeaponT(held().type - 1)) q = D_HAB; else if (luta) q = -1;
        else if (!sabe(D_ANDA)) q = D_ANDA; else if (!sabe(D_VEIO) && G.cur->kind == LK_CAVE && veioPerto(3.f, v)) q = D_VEIO; else if (G.story >= 1 && !sabe(D_MAPA)) q = D_MAPA; else if (G.story >= 1 && !sabe(D_GIRA)) q = D_GIRA; else if (G.inicio[0] >= 3 && !sabe(D_MOCHILA)) q = D_MOCHILA; else if (!sabe(D_CASA) && G.cur->kind == LK_SURFACE && G.story >= 1 && (G.hour > 20 || G.hour < 4)) q = D_CASA; else if (!sabe(D_COZINHA) && G.cur->kind == LK_SURFACE && G.story >= 2 && comidas() >= 3) q = D_COZINHA;
        const bool urge = q == D_POCAO || q == D_EMPUNHA || q == D_ATACA || q == D_ROLA || q == D_HAB; static float lida[16]; static u32 semL = 0; if (semL != G.seed + 1) { semL = G.seed + 1; for (auto& t : lida) t = 0; } if (q >= 0 && q != dica && lida[q] > 3.6f && (q == D_ROLA || q == D_HAB || q == D_MOCHILA || q == D_MAPA || q == D_GIRA || q == D_CASA || q == D_COZINHA)) { G.inicio[1] |= 1 << q; q = -1; } /* ja deu para ler: nao volta so para gastar o resto */ if (q >= 0 && !urge && !avisos::vez(avisos::DICA)) q = -1; /* na briga a dica e na hora; as outras esperam o resto calar */ if (q != dica) { dica = q; dicaT = 0; }
        if (dica >= 0) { lida[dica] += dt; /* soma entre uma aparicao e outra: quem ja teve tempo de ler nao ve de novo */ if (lida[dica] > (dica == D_ROLA || dica == D_HAB ? 7.f : dica == D_MOCHILA || dica == D_MAPA || dica == D_GIRA || dica == D_CASA || dica == D_COZINHA ? 7.f : 1e9f)) { G.inicio[1] |= 1 << dica; dica = -1; } }
    } else { if (G.scr == SC_INV) aprende(D_MOCHILA); if (G.scr == SC_MAP) aprende(D_MAPA); dica = -1; }
    if (!comecoNovo()) return; if (G.scr == SC_NONE) comecoVeste();
    if (G.story == 0 && G.inicio[0] == 1) { const int i = ferreira(); if (i >= 0 && G.scr == SC_NONE && (chama -= dt) <= 0 && !G.npcs[i].inside && distXZ(G.npcs[i].p, P.p) < 12) { Npc& n = G.npcs[i]; static int k = 0; static const char* f[] = { "Ei, cara nova! Chega mais perto.", "Vem cá, a bigorna não morde.", "Você aí! Precisa de uma arma, não precisa?" }; n.say = f[k++ % 3]; n.sayT = 6; chama = 13; } }
    // trilha de fagulhas ate o objetivo
    if (!comecoGuia() || G.scr != SC_NONE || G.bossMob) return; if ((venT -= dt) <= 0) { venT = 1.2f; venOk = G.story == 1 && G.cur->kind == LK_CAVE && veioPerto(24, venP); }
    if ((tT -= dt) <= 0) { tT = 1.6f; temAlvo = comecoAlvo(alvo); trilha.clear(); if (temAlvo && distXZ(alvo, P.p) > 3) { V3 g = alvo; Rng r(9); if (!freeSpot(*G.cur, ifloor(g.x), ifloor(g.z))) { /* a frente fica ao sul; sorteado podia cair em cima do paredao */ static const int D[10][2] = { {0,1},{0,2},{1,1},{-1,1},{1,2},{-1,2},{1,0},{-1,0},{0,3},{0,-1} }; const int ax = ifloor(alvo.x), az = ifloor(alvo.z), lv = G.cur->L(ax, az); bool ok = false; for (auto& q : D) if (freeSpot(*G.cur, ax + q[0], az + q[1]) && std::abs(G.cur->L(ax + q[0], az + q[1]) - lv) <= 1) { g = V3(ax + q[0] + .5f, 0, az + q[1] + .5f); ok = true; break; } if (!ok) nearFree(*G.cur, alvo, .8f, 2.5f, r, g); } findPath(*G.cur, P.p, g, trilha, 26000); } }
    while (trilha.size() > 1 && distXZ(trilha.front(), P.p) < 1.6f) trilha.erase(trilha.begin());
    if (!trilha.empty() && (passo -= dt) <= 0) { passo = .16f; static float corre = 0; corre = std::fmod(corre + .9f, 11.f); float s = corre + 1.2f; V3 a = P.p; for (auto& q : trilha) { const float L = distXZ(a, q); if (s <= L && L > .01f) { V3 c = a + (q - a) * (s / L); c.y = floorAt(*G.cur, c.x, c.z) + .16f; fx::add(c + V3(grng.f(-.1f, .1f), 0, grng.f(-.1f, .1f)), V3(0, .32f, 0), 1.9f, 4.6f, hex(0xffe08a), hex(0xff8a30), PT_GLOW, true); fx::add(c, V3(0, .2f, 0), 1.7f, 3.2f, hex(0xfff0b0), hex(0xffa040), PT_SQ, true); break; } s -= L; a = q; } }
}
int comecoFoco() { /* bigorna e fornalha lado a lado: a tecla E fica com a que o passo pede */ if (!comecoNovo() || G.story > 2 || !G.cur || G.cur->id) return 0; static const int bg = objId("bigorna"), fo = objId("fornalha"); if (G.story == 0 && G.inicio[0] == 2) return bg; if (G.story != 2) return 0; return naFornalha() || querFundir() ? fo : bg; }
void comecoArma() { /* a primeira arma vai direto para a mao */ for (int i = 1; i < (int)P.inv.size(); i++) if (P.inv[i].ok() && P.inv[i].type && isWeaponT(P.inv[i].type - 1)) { const int t = P.inv[i].type - 1; if (t == W_MACHADINHA || t == W_TOCHA) continue; std::swap(P.inv[0], P.inv[i]); break; } P.hot = 0; recalcStats(); }
static bool armaNaMao() { const Item& h = held(); return h.ok() && h.type && isWeaponT(h.type - 1) && h.type - 1 != W_MACHADINHA; }
static bool armaNaBarra() { for (int i = 0; i < HOT && i < (int)P.inv.size(); i++) if (P.inv[i].ok() && P.inv[i].type && isWeaponT(P.inv[i].type - 1) && P.inv[i].type - 1 != W_MACHADINHA) return true; return false; }
void comecoAbriu(int tela) { if (tela == SC_INV) aprende(D_MOCHILA); else if (tela == SC_MAP) aprende(D_MAPA); else if (tela == SC_CRAFT) aprende(D_COZINHA); }
static void comecoVeste() { // enquanto aprende, o que sai da bigorna ja vai para o corpo
    if (G.story > 4) return; if (!G.inicio[6] && G.inicio[0] >= 3 && armaNaBarra()) { G.inicio[6] = 1; comecoArma(); }
    for (auto& q : P.inv) if (q.ok() && q.type && isArmorT(q.type - 1)) { Item& e = P.eq[q.type - 31]; if (e.ok()) continue; avisos::noticia("Você veste: " + itemName(q)); e = q; q = Item(); recalcStats(); snd::ui("equip"); }
}
bool comecoSeta(V3& p, V3& rumo) { // rumo: um ponto do caminho andavel logo a frente, para a seta nunca mandar contra a parede
    if (!comecoGuia() || !temAlvo) return false; p = rumo = alvo; float s = 0; V3 a = P.p; for (auto& q : trilha) { s += distXZ(a, q); a = q; rumo = q; if (s > 5) return true; } rumo = alvo; return true; }
