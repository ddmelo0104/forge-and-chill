// Estrutura do mundo: camadas de celulas, malhas por pedaco, consultas
#pragma once
#include "core.h"
#include "gfx.h"
#include "tex.h"
#include "item.h"

enum Region : u8 { R_VALE = 0, R_BOSQUE, R_BREJO, R_COSTA, R_ERMOS, R_GELO, R_CINZAS, R_CRISTAL, R_REINO, R_MAR, R_BREU, R_ABISMO, R_ANAO, R_MATA, R_CEU, R_RUBRO, R_COUNT }; // vai em 4 bits da celula: com estas duas o espaco acabou (16)
// tabelas por regiao (tamanho REGS): 0..8 as nove primeiras, 9 a Mata dos Gigantes, 10 as Ilhas Partidas, 11 o Jardim Carmesim. regSup: regiao de superficie equivalente (o mar, o breu e o abismo contam como o Reino Oco)
constexpr int REGS = 12; inline int regIx(int r) { return r >= R_MATA && r < R_COUNT ? 9 + r - R_MATA : clampT(r, 0, 8); } inline int regSup(int r) { return r >= R_MATA && r < R_COUNT ? r : clampT(r, 0, 8); } inline int regNext(int r) { return r == R_MATA ? (int)R_ERMOS : r == R_CEU ? (int)R_CINZAS : r == R_RUBRO ? r : clampT(r + 1, 0, 8); }
enum LayerKind : u8 { LK_SURFACE = 0, LK_CAVE, LK_INTERIOR, LK_DUNGEON, LK_ABYSS };
enum CellFlag : u8 { CF_SEEN = 1, CF_SAFE = 2, CF_ROAD = 4, CF_ROOF = 8, CF_MINE = 8, CF_CRACK = 4 }; // CF_CRACK: em parede de masmorra, rachada (passagem secreta) // 4 bits altos = regiao

constexpr int CH = 16;                 // lado do pedaco
constexpr int WORLD = 2688;            // lado da superficie e das cavernas nos mundos novos (jornadas antigas guardam 1536 ou 2304: fora do gerador, usar sempre l.w)
constexpr u16 O_REF = 0xFFFF;          // celula ocupada por objeto grande; data = dx | dz<<4 ate a origem

struct TileEnt { // objeto com estado (bau, placa, casa, canteiro...)
    int kind = 0, a = 0, b = 0, c = 0, d = 0; float t = 0; string s; vector<Item> items;
};

struct Layer {
    int id = 0, w = 0, h = 0, depth = 0; LayerKind kind = LK_SURFACE; string name; u8 region = 0; int level = 1; u32 seed = 0;
    vector<u8> gnd, lvl, blk, data, flag; vector<u16> obj; std::unordered_map<u32, TileEnt> ents; std::unordered_map<u32, float> dmg; std::set<u32> finos; /* pecas de corpo mais fino: abreCantos */ // dano parcial em blocos/objetos
    V3 spawn; int exitLayer = -1; V3 exitPos; float ambient = 0; int music = 0; bool persistent = true;
    void init(int W, int H) { w = W; h = H; size_t n = (size_t)W * H; gnd.assign(n, 0); lvl.assign(n, 1); blk.assign(n, 0); data.assign(n, 0); flag.assign(n, 0); obj.assign(n, 0); sw = (W + 127) / 128; sh = (H + 127) / 128; sdirty.assign((size_t)sw * sh, 1); cw = (W + CH - 1) / CH; chh = (H + CH - 1) / CH; mesh.clear(); mesh.resize((size_t)cw * chh); dirty.assign((size_t)cw * chh, 1); }
    bool in(int x, int z) const { return x >= 0 && z >= 0 && x < w && z < h; }
    u32 idx(int x, int z) const { return (u32)z * w + x; }
    int g(int x, int z) const { return in(x, z) ? gnd[idx(x, z)] : 0; } int L(int x, int z) const { return in(x, z) ? lvl[idx(x, z)] : 0; } int b(int x, int z) const { return in(x, z) ? blk[idx(x, z)] : B_BEDROCK; }
    int o(int x, int z) const { return in(x, z) ? obj[idx(x, z)] : 0; } int d(int x, int z) const { return in(x, z) ? data[idx(x, z)] : 0; } int reg(int x, int z) const { return in(x, z) ? flag[idx(x, z)] >> 4 : region; }
    void setReg(int x, int z, int r) { u8& f = flag[idx(x, z)]; f = (u8)((f & 15) | (r << 4)); }
    TileEnt* ent(int x, int z) { auto it = ents.find(idx(x, z)); return it == ents.end() ? nullptr : &it->second; }
    // malhas
    int cw = 0, chh = 0, sw = 0, sh = 0; vector<u8> sdirty; /* quadros 128x128 a salvar */ void mark(int x, int z) { if (in(x, z)) sdirty[(z >> 7) * sw + (x >> 7)] = 1; } vector<ChunkMesh> mesh; vector<u8> dirty; bool cellsDirty = true;
    void touch(int x, int z, int r = 4); // marca pedacos ao redor para refazer
    void freeMeshes();
};
inline bool isLiquid(int g) { return g >= G_BED && g <= G_LAVABED; } inline bool isDeep(int g) { return g == G_DEEPBED; } inline bool isWater(int g) { return g >= G_BED && g <= G_SWAMPBED; }
constexpr int NUVEM = 5, PONTE = 77; /* Ilhas Partidas: nivel das celulas de nuvem (G_VOID na superficie) e marca, em data, das tabuas suspensas sobre elas */ inline bool naturalBlock(int b) { return b > 0 && b < B_NATURAL_END; }
float blockH(int b, int data);
float groundY(const Layer& l, int x, int z);  // piso onde se anda (fundo d'agua inclusive)
float columnY(const Layer& l, int x, int z);  // topo incluindo bloco
float waterY(const Layer& l, int x, int z);   // superficie do liquido
int objHeight16(const Layer& l, int x, int z); inline bool nuvem(const Layer& l, int x, int z) { return l.kind == LK_SURFACE && l.in(x, z) && l.gnd[l.idx(x, z)] == G_VOID; } inline bool suspensa(const Layer& l, int x, int z) { return l.kind == LK_SURFACE && l.in(x, z) && l.gnd[l.idx(x, z)] == G_PLANKBRIDGE && l.data[l.idx(x, z)] == PONTE; }
extern Layer* L0;                 // camada atual
void buildChunk(Layer& l, int cx, int cz);
void drawLayer(Layer& l, V3 center, int maxBuild = 6);
struct RayHit { bool ok = false; int x = 0, z = 0; V3 p; int nx = 0, nz = 0; bool top = true; };
RayHit pickCell(Layer& l, float mx, float my); float visTopY(Layer& l, int x, int z); // topo visivel (paredes rebaixadas na frente do jogador)
const char* regionName(int r);
