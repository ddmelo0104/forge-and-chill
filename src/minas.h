// Minas da 2.0 por dentro: o que os arquivos desta frente (f_minas, minas_bio, minas_arte, minas_velha, minas_cavar) dividem entre si
#pragma once
#include "frentes.h"
#include "art.h"
#include "saque.h"
#include "mapa.h"
#include "chars.h"
namespace minas {
// ---------- biomas de caverna ----------
enum Bio : u8 { BI_NADA = 0, BI_COGU, BI_GEODO, BI_LAVA, BI_GELO, BI_OSSO, BI_RAIZ, BI_AMBAR, BI_LAGO, BI_PETRA, BI_FERRO, BI_MAR, BI_JARDIM, BI_SEDA, BI_ANAO, BI_VULCAO, BI_NUVEM, BI_ADEGA, BI_TOTAL }; // vai para o disco: so cresce no fim
struct Manch { u8 tipo = 0, cam = 1, r = 24, visto = 0; u16 x = 0, z = 0; u32 sem = 0; u8 cor = 0, feito = 0; u16 sobra = 0; }; // uma mancha de bioma. cor: paleta do salao | feito: bits do que ja aconteceu ali
struct BioDef { const char* nome[3]; const char* frase; u32 cor; float am; V3 ar, nevoa; float fog; float pilar; const char* som; };
extern const BioDef bios[BI_TOTAL];
constexpr int LAD_CHAO = 128, LAD_PAREDE = 148; // ladrilhos so do desenho: chao do bioma b = LAD_CHAO + b; parede = LAD_PAREDE + b * 2 (lado), + 1 (topo)
struct Trilho { u16 x, z; u8 forma; }; // forma: ver minas_velha.cpp
struct Carro { u8 cam = 1, dir = 0, cheio = 0, mina = 0; float x = 0, z = 0; };
enum Caso : u8 { CS_INUNDADA = 0, CS_TOMADA, CS_DESABADA, CS_ASSOMBRADA, CS_PRESSA, CS_TOTAL }; // o que deu errado em cada mina
struct Mina { u8 cam = 1, caso = 0, visto = 0, feito = 0; u16 x = 0, z = 0; u32 sem = 0; u16 ex = 0, ez = 0; /* elevador */ u8 elev = 0 /* 0 quebrado 1 andando */, fundo = 2 /* ate que camada desce */, passo = 0 /* quanto do problema ja foi resolvido */, reg = 0; string nome; };
struct Est { u8 versao = 0; /* 0: jornada sem a semeadura da 2.0 */ vector<Manch> man; vector<Mina> minas; vector<Carro> carros; i32 conta[16] = {}; i32 mais[32] = {}; /* gente: 0 salvos 1 dia do embrulho 2 de quem 3 disputas vencidas 4 cafes 5 compras 6 encontros | livro: 8 a 13, ver minas_livro.cpp | 14 dicas dadas */ /* 0 biomas vistos 1 minas vistas 2 reabertas 3 passos de trilho 4 veios-mae ... */ };
extern Est E;
// consultas (baratas: indice por quadro de 8 celulas)
void indexa(); int manchaEm(const Layer& l, int x, int z); /* -1 se nenhuma */ float dentro(const Manch& m, float x, float z); /* > 0 dentro; 1 no centro */ int bioma(const Layer& l, int x, int z, float folga = 0); string manchaNome(const Manch& m); int biomaAqui(); const Manch* manchaAqui();
int chaoVisto(const Layer& l, int x, int z, int g); int paredeVista(const Layer& l, int x, int z, int b); /* 0 = a de sempre */ void ar(float dt); bool mato(const Layer& l, int x, int z, const Capim& F);
// semeadura: serve no gerador (fora da linha principal: nada de G, fx ou malha) e em jornada velha
struct Chao { Layer& l; const Layer& sup; u32 s; Rng r; bool velha; vector<V3> guarda; /* x, raio, z */ vector<u8> tapa; int ox = 0, oz = 0, ol = 0; Chao(Layer& a, const Layer& b, u32 k, bool v) : l(a), sup(b), s(k), r(k), velha(v) {} bool livre(int x, int z, float folga = 0) const; bool bota(int x, int z, int id, int rot = 0); bool bota(int x, int z, const char* k, int rot = 0) { return bota(x, z, objId(k), rot); } TileEnt& ent(int x, int z, int k, int a = 0, int b = 0, int c = 0, const string& s = ""); bool cava(int x, int z, int lv = -1, int g = 0); void ninho(int x, int z, const char* bicho, int n, int raio, int extra = 0); };
void semeiaBiomas(Layer* L[4], const WorldInfo& W, u32 seed, bool velha, V3 longe, vector<Manch>& out, vector<Poi>& pois, const vector<Mina>& minas); void semeiaMinas(Layer* L[4], WorldInfo& W, u32 seed, bool velha, V3 longe, vector<Mina>& out, vector<Carro>& car, const vector<Manch>& man, vector<Poi>& pois);
// desenho e vida
void objetosBio(); void itensBio(); void objetosVelha(); void anima(Layer& l, int x, int z, const ObjDef& d, V3& p, float& yaw, float& s, Col& tint, float& em, float& lk, int& m); // objetos com param >= 9000
void bioZera(); void bioQuadro(float dt); void bioDesenha(); string bioRotulo(Layer& l, int x, int z, const ObjDef& d, TileEnt* e); bool bioUsa(Layer& l, int x, int z, const ObjDef& d, TileEnt* e); void bioQuebrou(Layer& l, int x, int z, const ObjDef& d);
void velhaZera(); void velhaQuadro(float dt); void velhaDesenha(); string velhaRotulo(Layer& l, int x, int z, const ObjDef& d, TileEnt* e); bool velhaUsa(Layer& l, int x, int z, const ObjDef& d, TileEnt* e);
Col corBio(int b); /* cor media do chao do bioma, para os mapas */ Col corChao(const Layer& l, int x, int z, Col c);
void reserva(const Mina& m, const std::function<void(int, int, int)>& f); /* celulas que a mina vai ocupar: 2 trilho, 1 sala */ void planejaMinas(Layer* L[4], const WorldInfo& W, u32 seed, bool velha, V3 longe, vector<Mina>& out); void velhaAnima(Layer& l, int x, int z, const ObjDef& d, V3& p, float& yaw, float& s, Col& tint, float& em, float& lk, int& m); void cavarZera(); void cavarQuadro(float dt); void cavarCavou(Layer& l, int x, int z, int b, int metal); void cavarQuebrou(Layer& l, int x, int z, const ObjDef& d); void cavarAnima(Layer& l, int x, int z, const ObjDef& d, V3& p, float& s, float& em, float& lk); void objetosCavar(); string cavarConta(); void cavarLiga(bool s); void cavarMede(int n, int rico = 0); void velhaSobe(int d); void velhaMexe(const char* chave, int n); bool cavarForca(int tipo); /* minas_cavar.cpp */ void velhaMorreu(const Mob& b); void itensVelha(); const Mina* minaPerto(); void velhaTeste(float dx, float dz, int quadros); void velhaConta(); void velhaResolve(); bool velhaTela(int sc);
// feras (minas_fera.cpp: malha e ossos; minas_bicho.cpp: cadastro e jeito de cada uma)
enum MiV { MI_CARANGUEJO, MI_PEIXE, MI_TOUPEIRA, MI_LESMA, MI_SENTINELA, MI_MEDUSA, MI_MAO, MI_ATENTO, MI_REVOADA, MI_MERCADOR, MI_N }; // nao vai para o disco
MB feraMalha(const CLook& k); int feraOssos(const CLook& k, const AnimIn& a, V3 pos, float yaw, float sc, M4* o); float feraPassada(int v);
void feraCria(); bool feraPensa(Mob& m, float dt); int feraDoLugar(const Layer& l, int x, int z, int lv); void feraDesenha(); void feraQuadro(float dt); void feraZera(); void feraAcertou(Mob& m, float dano); void feraMorreu(Mob& m); void feraAtributos(Stats& s);
void genteObjetos(); void genteZera(); void genteQuadro(float dt); void genteDesenha(); void gentePainel(); bool genteTela(int sc); string genteRotulo(Layer& l, int x, int z, const ObjDef& d, TileEnt* e); bool genteUsa(Layer& l, int x, int z, const ObjDef& d, TileEnt* e); void genteCavou(Layer& l, int x, int z, int metal); void genteDia(); bool genteForca(int t); V3 genteOnde(); V3 genteSaida(); /* minas_gente.cpp: 1 perdido 2 toupeira 3 acampamento 4 rival */
void livroMonta(); void livroCavou(int metal); void livroQuebrou(const ObjDef& d); void livroQuadro(float dt); void livroPronto(); int livroProntos(); float livroLuz(); /* minas_livro.cpp */
float golpe(Layer& l, int x, int z); void golpeCavou(Layer& l, int x, int z, int metal); void golpeQuadro(float dt); void golpeDesenha(); void golpeZera(); void golpeLiga(bool v); void marreta(Layer& l, int x, int z, float pw, int tier); bool brilhoEm(int& x, int& z); /* minas_golpe.cpp */
bool robo(); void comandosProva(); /* minas_prova.cpp, so nos testes */
bool noCarro(); bool carroLeva(float dt); /* true: o heroi anda no trilho e nao com as pernas */
}
namespace art { namespace mn {
    MB coguLume(int pal, int v); MB coguMiudo(int pal, int v); MB geodoPilar(int pal, int v); MB geodoFlor(int pal, int v); MB brasaRocha(int v); MB chamine(); MB posteBrasa(); MB blocoGelo(int v); MB geloColuna(int v); MB ossoArco(int k); MB ossoCranio(); MB ossoVert(int v); MB ossoMao(); MB raizArco(int v); MB raizColuna(int v); MB raizSeiva(int v);
    MB favoPilar(int v); MB favoMuro(int v); MB ambarBloco(int v); MB melPoca(int v); MB lirio(int v); MB juncoLume(int v); MB arvPedra(int v); MB bichoPedra(int v); MB engrenagem(int v); MB cano(int v); MB caldeira(); MB automatoQ(int v); MB alavancaF(); MB concha(bool aberta); MB coralLume(int v); MB mastro(); MB bote(int v); MB pilhaPedra(int v); MB lanternaPedra(); MB estatuaOlha(int v); MB portalLua();
    MB casuloG(int v); MB fioSeda(int v); MB ovosSeda(int v); MB anaoEstatua(); MB anaoPilar(); MB anaoRunas(); MB colunaBasalto(int v); MB fumarola(); MB nuvemTufo(int v); MB tonel(); MB estante(int v); MB caixaoPe(int v); MB candelabro(); u32 palCogu(int p); u32 palGeodo(int p);
    MB trilho(int forma); MB vagonete(int carga); MB guindaste(); MB lampiaoMina(); MB entulho(int v); MB registro(int v); MB caixaFerr(int aberta); MB geodoInteiro(); MB fossilPedra(); MB coracaoVeio(); MB beliche(); MB barrilPolvora(int v); MB mesaCapataz(); MB ventoinha(); MB ventoinhaPas(); MB castelo(); MB casteloRoda(); MB gaiola(int boa); MB sacosMinerio(int v); MB placaMina();
} }
