// Miolo da frente masmorras da 2.0: bencaos, salas novas, planta. As outras frentes nao precisam disto.
#pragma once
#include "frentes.h"
#include "gen.h"
#include "objs.h"
#include "mesh.h"
#include "saque.h"
namespace masm2 {
// ---------- bencaos (bencao.cpp, emblemas.cpp) ----------
enum Fam : u8 { FA_BRASA = 0, FA_VEU, FA_RAIZ, FA_MARE, FAMS };
enum Bencao : u8 { // a ordem e a da gravacao: nova so entra no fim
    B_ESTOPIM = 0, B_PAVIO, B_PEGADAS, B_BIGORNA, B_FOLE, B_COROA, B_FORNO, B_FAGULHAS, B_TRATO, B_FEBRE,
    B_SOMBRA, B_COLHEITA, B_LUTO, B_COSTAS, B_RISCADO, B_CEIFA, B_GOLE, B_VAZIO, B_DIVIDA, B_GUMES,
    B_RASTRO, B_CASCA, B_CHA, B_SEMENTE, B_TROCO, B_SEIVA, B_RAIZ, B_POLEN, B_TRONCO, B_JEJUM,
    B_SOPRO, B_ESTILHACO, B_FAROL, B_ONDA, B_BRILHO, B_RAIOS, B_CALMA, B_BOLHA, B_REFLEXO, B_PROMESSA,
    B_VAPOR, B_VELORIO, B_JARDIM, B_ORVALHO, B_N };
struct BencaoDef { const char* chave,* nome; u8 fam, fam2; bool preco; string (*faz)(); const char* custo; }; // fam2 = FAMS: nao e dueto
extern const BencaoDef BE[B_N]; extern const u32 FCOR[FAMS]; extern const char* FNOME[FAMS];
bool tem(int b); int quantasB(); void ganhaB(int b, bool quieto = false); void perdeB(int b); void soltaB(bool aviso); vector<int> ofertaB(u32 semente, int n); // tres cartas que fazem sentido para quem pede
void emblema(int b, float x, float y, int lado, float alfa = 1); void emblemaPx(int b, int n, vector<u8>& px); // 2D, em pixels virtuais (lado multiplo de 32, ou 16)
bool altarAcordado(Layer& l, u32 k); void altarDesenha(Layer& l); void altarQuadro(float dt); bool altarUsa(Layer& l, int x, int z, TileEnt& e); string altarRotulo(Layer& l, int x, int z, TileEnt& e); bool telaBencao(); void bencaoZera(); void bencaoIo(Ar& a); void bencaoQuadro(float dt); void bencaoDesenha(); void bencaoPainel();
void bencaoAtributos(Stats& s); void bencaoAcertou(Mob& m, const Hit& h, float d, bool crit); void bencaoApanhou(float& d, Mob* q, int el); void bencaoRolou(bool perfeita); void bencaoMorreu(Mob& m);
extern double medida[4]; bool emLuta(); // ha inimigo acordado por perto
// ---------- estados no TileEnt (faixa 60 a 79, vao para o disco) ----------
enum : int { TE_BENCAO = 60 /* a ordem, b sala (x | z<<10 | w<<20 | h<<25), c 0 dorme 1 acordado 2 usado, d trocas, s cartas */, TE_PLANTA = 61 /* canto do mapa: b salas vistas (bits), s "x z w h tipo;..." */, TE_SALA2 = 62 /* sala nova: a tipo, b c meia largura e altura, d estado, t relogio, s dados */, TE_PECA = 63 /* peca de sala nova: a qual, b celula da sala, c e d do jeito dela */, TE_PERIGO = 64 /* perigo da casa: a tipo de masmorra, b direcao, c sorte */, TE_ATALHO = 65 /* arco com barras: a o outro arco, b 0 preso 1 aberto, c 0 na chegada 1 no fundo */, TE_CACA = 66 /* canto do mapa: a parada atual, b feridas, c quantas paradas, s "x z ..." */, TE_COVIL = 67 /* sala da historia nos covis: a chefe, b lembranca (3 = a pedra), c tocada (na pedra: quantas), d pronta */ };
// ---------- salas novas ----------
enum Sala2 : int { S2_NADA = 0, S2_LAMINAS, S2_SETAS, S2_PISO, S2_RITMO, S2_ESPELHOS, S2_SANTOS, S2_AMPULHETA, S2_IRMAOS, S2_ROLETA, S2_FORJA, S2_BANQUETE, S2_MERCADOR, S2_DESCANSO, S2_PRESO, S2_N }; // vai para o disco: so acrescente no fim
struct Sala2Def { const char* chave,* nome,* dica,* feito; u32 cor; }; extern const Sala2Def S2D[S2_N]; extern int soSala; // soSala: cena de teste e menu livre pedem uma sala so
struct Loc { /* sala em coordenadas dela: u anda da porta para o fundo, v atravessa */ int cx = 0, cz = 0, w = 0, h = 0, d = 0; int L() const { return d < 2 ? 2 * w + 1 : 2 * h + 1; } int H() const { return d < 2 ? h : w; }
    void cel(int u, int v, int& x, int& z) const { if (d == 0) { x = cx - w + u; z = cz + v; } else if (d == 1) { x = cx + w - u; z = cz + v; } else if (d == 2) { x = cx + v; z = cz - h + u; } else { x = cx + v; z = cz + h - u; } }
    V3 pos(float u, float v, float y) const { if (d == 0) return V3(cx - w + u + .5f, y, cz + v + .5f); if (d == 1) return V3(cx + w - u + .5f, y, cz + v + .5f); if (d == 2) return V3(cx + v + .5f, y, cz - h + u + .5f); return V3(cx + v + .5f, y, cz + h - u + .5f); }
    void uv(V3 p, float& u, float& v) const { if (d == 0) { u = p.x - cx + w - .5f; v = p.z - cz - .5f; } else if (d == 1) { u = cx + w + .5f - p.x; v = p.z - cz - .5f; } else if (d == 2) { u = p.z - cz + h - .5f; v = p.x - cx - .5f; } else { u = cz + h + .5f - p.z; v = p.x - cx - .5f; } } };
inline Loc locDe(const TileEnt& e) { return { e.b & 1023, e.b >> 10 & 1023, e.b >> 20 & 31, e.b >> 25 & 31, e.c }; }
vector<int> nums(const string& s); bool traca(const Layer& l, const TileEnt& sala, vector<V2>* pts); // o caminho da luz; verdadeiro se toca a flor
void resolve(Layer& l, u32 k, TileEnt& e, V3 p); void nasce(Layer& l, int x, int z, int bau, u32 sem); bool salaVazia(Layer& l, int box); void moldura2(float x, float y, float w, float h, Col c, Col c2, int a, float t, bool preco); // pecas que as salas dividem
void mapaCala(); void grupoZera(); void grupoSempre(Layer& l, u32 k, TileEnt& e, float dt); void grupoQuadro(Layer& l, u32 k, TileEnt& e, const Loc& o, float dt, bool in, float dist); string grupoRotulo(Layer& l, int x, int z, int param, TileEnt& e); bool grupoUsa(Layer& l, int x, int z, int param, TileEnt& e); bool forjaAberta(); bool telaForja(); void grupoDesenha(Layer& l, u32 k, TileEnt& e, const Loc& o, float vs, float y0); void grupoPainel(); void grupoObjetos(); void grupoTestes();
MB ampulhetaM(); MB pedampM(); MB roletaM(); MB suporteM(); MB jaulaM(bool aberta); MB ferreiroM(); MB mercadorM(); MB elosM(); MB ossinhoM(); MB fornoM(); bool vaiSala(int t, float u = 0, float v = 0); void grupoAmigos(); void masmNovidades();
void dicaB(int b); void mapaZera(); void mapaEntrou(Layer& l); void mapaQuadro(float dt); void mapaPainel(); bool telaPlanta(); MB caldeiraM(); MB avisoM();
void salasEntrou(Layer& l); void salasQuadro(float dt); void salasDesenha(); void salasPainel(); bool salasUsa(Layer& l, int x, int z, int param, TileEnt& e); string salasRotulo(Layer& l, int x, int z, int param, TileEnt& e); void salasObjetos(); void salasZera();
MB laminaM(); MB vigaM(); MB bocaM(); MB olhinhosM(); MB lajeM(int v); MB compassoM(int v); MB baseAlavM(); MB bracoM(); MB espelhoM(); MB olhoM(); MB florM(bool aberta); MB santoM(int i); MB joiaM(); MB placaM(); MB runaPlacaM(); MB recomecoM(); // art_masm.cpp
inline int caixa(int x, int z, int w, int h) { return x | z << 10 | w << 20 | h << 25; }
const char* nomeLuz(int t); const char* nomePilar(int t); const char* nomePeca(int t); const char* nomePerigo(int t); void peleObjetos(); void perigoEntrou(Layer& l); void perigoQuadro(float dt); void perigoDesenha(); bool perigoQuebrou(Layer& l, int x, int z, const ObjDef& d); /* masm_perigo.cpp */ int tipoAqui(); /* tipo da masmorra em que o heroi esta, -1 fora */ float agora(); // dia + hora/24, o relogio das ninhadas
// ---------- andares, atalho e formas que brotam (formas.cpp, gen_alto.inl) ----------
int tipoAlto(const Masm& q); int tipoAqui(); void formasObjetos(); void formasZera(); void formasEntrou(Layer& l); void formasQuadro(float dt); void formasDesenha(); void formasPainel(); string atalhoRotulo(const TileEnt& e); bool atalhoUsa(Layer& l, int x, int z, TileEnt& e); void atalhoAbre(Layer& l); void formasTestes(); const char* formaFrase(int f); int formaSorteada(const Masm& q, Rng& r); int feridasDaCaca(Layer& l); MB arcoM(bool aberto); string formaSelo(Layer& l, const Masm& q);
// ---------- covis dos chefes (covis.cpp) ----------
void covilMonta(Layer& l, int k, int x, int z, Rng& r); void covilLimpa(Layer& l); void covilObjetos(); void covilZera(); void covilQuadro(float dt); void covilDesenha(); void covilPainel(); string covilRotulo(Layer& l, const TileEnt& e); bool covilUsa(Layer& l, int x, int z, TileEnt& e); void covilTestes();
// ---------- guardioes (guardioes.cpp, art_guarda.cpp) ----------
void guardaZera(); void guardaChega(V3 p, int gr, const string& nome, const string& sub); void guardaPronto(Mob& m); V3 guardaOlhar(); bool guardaCena(); void guardaPainel(); void guardaQuadro(float dt); void guardaDesenha(); void guardaTestes(); extern double apanhado[2]; /* so para medir */ int bauGuarda(int tipo, int reg, int gr);
// ---------- desenho ----------
MB altarM(); MB lasca(); MB espinheiro(int v); MB planta(); MB cascaM(); MB almaM(); // art_masm.cpp
}
