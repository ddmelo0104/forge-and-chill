// Gerador do mundo: superficie, cavernas, cidades, interiores, masmorras e Abismo
#pragma once
#include "data.h"
#include <atomic>
enum TEnt { TE_NONE = 0, TE_CHEST, TE_SIGN, TE_HOUSE, TE_STAIRS, TE_SPAWN, TE_ALTAR, TE_SHRINE, TE_WAY, TE_CROP, TE_FURNACE, TE_NEST, TE_GATE, TE_LEVER, TE_BOARD, TE_EXIT, TE_BEE, TE_DIG };
// TE_CHEST a=nivel do saque b=regiao c=1 aberto | TE_HOUSE a=cidade(-1) b=estilo c=indice da casa d=camada interna s=papel | TE_STAIRS a=camada b=x c=z | TE_SPAWN a=criatura b=quantidade c=raio d=nivel extra t=recarga
// TE_ALTAR a=chefe s=item | TE_WAY a=indice s=nome | TE_CROP a=tipo b=fase c=molhado t=crescimento | TE_GATE a=1 chave 2 alavanca b=id | TE_NEST a=mascote
enum LayerId { LID_SURF = 0, LID_CAVE1, LID_CAVE2, LID_CAVE3, LID_DUNGEON = 10, LID_ARENA = 60, LID_INNER = 100, LID_ABYSS = 100000 };
struct House { int x = 0, z = 0, dx = 0, dz = 0, style = 0, layer = 0, inner = -1, town = -1; string role, name; }; // dx,dz = celula em frente a porta
struct Spot { int x, z; u8 kind; }; // 0 passeio 1 sentar 2 trabalho 3 feira 4 fogueira
struct Town { string name; int reg = 0, layer = 0, x = 0, z = 0, r = 28; vector<Spot> spots; bool seen = false; };
struct Poi { string key, name; int layer = 0, x = 0, z = 0, a = 0; bool seen = false, done = false; };
struct WorldInfo { u32 seed = 1; vector<Town> towns; vector<House> houses; vector<Poi> pois; V3 spawn; };
extern std::atomic<float> genProg; extern std::atomic<int> genStage;
enum TownId { TW_VILA = 0, TW_RAIZ, TW_LODO, TW_PORTO, TW_CARAVAN, TW_PICO, TW_CINZA, TW_VEU, TW_VIGILIA, TW_KARAK, TW_LUMI, TW_NINHAL, TW_COUNT }; // jornadas antigas tem so as dez primeiras: usar sempre W.towns.size() fora do gerador
enum { ST_LUMI = 14 }; // estilo das casas: 0..8 e 13 seguem a regiao; 14 e o da capital, Lumieira
inline bool subTown(int t) { return t == TW_KARAK; } // a unica cidade debaixo da terra
void genWorld(u32 seed, Layer* L[4], WorldInfo& w);
void genInterior(Layer& l, const string& role, int style, u32 seed);
void genDungeon(Layer& l, int k, u32 seed); // k: 0..7 covis regionais, 8 castelo oco, 9.. secretos
void genAbyss(Layer& l, int floor, u32 seed); void genArena(Layer& l, u32 seed);
int regionTier(int reg, int depth); // nivel de minerio medio
int regionLevel(int reg, int depth); // nivel dos monstros
struct OreW { int metal; float w; }; const vector<OreW>& oreTable(int reg, int depth);
int floorOf(int reg); int rockOf(int reg); const char* styleKey(int reg);
void genMapPng(Layer& l, const WorldInfo& w, const string& file, int step);
