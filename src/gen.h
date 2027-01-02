// Gerador do mundo: superficie, cavernas, cidades, interiores, masmorras e Abismo
#pragma once
#include "data.h"
#include <atomic>
enum TEnt { TE_NONE = 0, TE_CHEST, TE_SIGN, TE_HOUSE, TE_STAIRS, TE_SPAWN, TE_ALTAR, TE_SHRINE, TE_WAY, TE_CROP, TE_FURNACE, TE_NEST, TE_GATE, TE_LEVER, TE_BOARD, TE_EXIT, TE_BEE, TE_DIG, TE_SALA, TE_PREMIO, TE_RUNA, TE_PACTO, TE_LIVRO, TE_VENTO };
// TE_CHEST a=nivel do saque b=regiao c=1 aberto | TE_HOUSE a=cidade(-1) b=estilo c=indice da casa d=camada interna s=papel | TE_STAIRS a=camada b=x c=z | TE_SPAWN a=criatura b=quantidade c=raio d=nivel extra t=recarga
// TE_SALA a=tipo da sala b,c=meia largura e altura d=estado t=relogio s=dados | TE_PREMIO a=lugar d=pronto items=premio | TE_RUNA a=numero b=sala c=acesa d=velas | TE_PACTO a=oferta c=usado | TE_LIVRO c=lido | TE_VENTO a,b=celula da outra boca
// TE_ALTAR a=chefe s=item | TE_WAY a=indice s=nome | TE_CROP a=tipo b=fase c=molhado t=crescimento | TE_GATE a=1 chave 2 alavanca b=id | TE_NEST a=mascote
enum LayerId { LID_SURF = 0, LID_CAVE1, LID_CAVE2, LID_CAVE3, LID_DUNGEON = 10, LID_ARENA = 60, LID_INNER = 100, LID_MASM = 50000 /* masmorras fixas */, LID_SURGE = 60000 /* as que brotam */, LID_ABYSS = 100000 };
inline bool ehMasm(int id) { return id >= LID_MASM && id < LID_ABYSS; }
// ---------- masmorras feitas na hora ----------
enum MmTipo { MM_CRIPTA = 0, MM_MINA, MM_TEMPLO, MM_COVIL, MM_ADEGA, MM_OFICINA, MM_JARDIM, MM_FORTE, MM_TIPOS }; // vao para o disco como numero: so acrescentar no fim
enum MmForma { FM_SALAS = 0, FM_GRUTA, FM_LABIRINTO, FM_CRUZ, FM_ILHAS, FM_PROVACAO, FM_ANEL, FM_TORRE, FM_FENDA, FM_CACADA, FM_COFRE, FM_FORMAS };
enum MmMod { MO_ESCURA = 0, MO_INFESTADA, MO_NOBRE, MO_TESOURO, MO_INSTAVEL, MO_ASSOMBRADA, MO_MINERAL, MO_BENTA, MO_RELOGIO, MO_FURIA, MO_ALAGADA, MO_MODS }; // bits de Masm::mods
enum MmSala { SL_LUTA = 0, SL_INICIO, SL_GUARDA, SL_TESOURO, SL_EMBOSCADA, SL_ENIGMA, SL_COZINHA, SL_FORJA, SL_SANTUARIO, SL_LIVROS, SL_NINHO, SL_ARMADILHA, SL_FONTE, SL_PACTO, SL_VEIO, SL_HORTA, SL_SALAS };
struct Masm { int id = 0, layer = 0, x = 0, z = 0; u32 seed = 1; int reg = 0, tipo = 0, forma = 0, grau = 0, mods = 0, nivel = 0 /* 0: decide na primeira visita */; bool fixa = false, limpa = false, entrou = false, vista = false; float morre = 0, relogio = 0; string nome; }; // grau 0 esquecida 1 rara 2 epica 3 lendaria
struct House { int x = 0, z = 0, dx = 0, dz = 0, style = 0, layer = 0, inner = -1, town = -1; string role, name; }; // dx,dz = celula em frente a porta
struct Spot { int x, z; u8 kind; }; // 0 passeio 1 sentar 2 trabalho 3 feira 4 fogueira
struct Town { string name; int reg = 0, layer = 0, x = 0, z = 0, r = 28; vector<Spot> spots; bool seen = false; };
struct Poi { string key, name; int layer = 0, x = 0, z = 0, a = 0; bool seen = false, done = false; };
struct WorldInfo { u32 seed = 1; vector<Town> towns; vector<House> houses; vector<Poi> pois; V3 spawn; vector<Masm> masm; };
extern std::atomic<float> genProg; extern std::atomic<int> genStage;
enum TownId { TW_VILA = 0, TW_RAIZ, TW_LODO, TW_PORTO, TW_CARAVAN, TW_PICO, TW_CINZA, TW_VEU, TW_VIGILIA, TW_KARAK, TW_LUMI, TW_NINHAL, TW_CEU, TW_RUBRO, TW_COUNT }; // jornadas antigas tem so as dez primeiras: usar sempre W.towns.size() fora do gerador
enum { ST_LUMI = 14, ST_CEU = 16 }; // estilo das casas e das roupas: e o numero da regiao, menos 14 (a capital, Lumieira, desde a 1.2) e 16 (as Ilhas Partidas, que sao a regiao 14)
inline int regSt(int r) { return r == R_CEU ? (int)ST_CEU : r; } inline int stReg(int st) { return st == ST_LUMI ? (int)R_VALE : st == ST_CEU ? (int)R_CEU : st; }
inline bool subTown(int t) { return t == TW_KARAK; } // a unica cidade debaixo da terra
void genWorld(u32 seed, Layer* L[4], WorldInfo& w);
void genInterior(Layer& l, const string& role, int style, u32 seed);
void genDungeon(Layer& l, int k, u32 seed); // k: 0..7 covis regionais, 8 castelo oco, 9.. secretos
void genRuinas(Layer& l, WorldInfo& w, u32 seed, bool antiga, V3 longe); void genMasm(Layer& l, const Masm& q); int masmTam(const Masm& q); string nomeMasm(int tipo, int reg, u32 seed); Masm novaMasm(u32 seed, int reg, int grau, int nivel); vector<string> mmBando(int tipo, int reg, u32 seed);
void genAbyss(Layer& l, int floor, u32 seed); void genArena(Layer& l, u32 seed);
int regionTier(int reg, int depth); // nivel de minerio medio
int regionLevel(int reg, int depth); // nivel dos monstros
struct OreW { int metal; float w; }; const vector<OreW>& oreTable(int reg, int depth);
int floorOf(int reg); int rockOf(int reg); const char* styleKey(int reg);
void genMapPng(Layer& l, const WorldInfo& w, const string& file, int step);
