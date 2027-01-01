// Registro de objetos do mundo (arvores, pedras, moveis, casas, minerios de superficie...)
#pragma once
#include "world.h"
struct Drop { string item; int a = 1, b = 1; float p = 1; };
enum Tool : u8 { TL_ANY = 0, TL_AXE, TL_PICK, TL_HAND, TL_NONE }; // NONE = indestrutivel
enum Inter : u8 { IN_NONE = 0, IN_CHEST, IN_SIGN, IN_WORKBENCH, IN_FURNACE, IN_ANVIL, IN_REFORGE, IN_FUSE, IN_COOK, IN_ALCHEMY, IN_JEWEL, IN_BED, IN_BOARD, IN_WAYSTONE, IN_STAIRS, IN_DOOR, IN_SHRINE, IN_PICK, IN_PLANTER, IN_FORGE, IN_PORTAL, IN_LEVER, IN_WELL, IN_BOSS, IN_SIT, IN_BOOK, IN_BELL, IN_HOUSE, IN_FOUNTAIN, IN_NEST, IN_TOTEM, IN_MASM /* pedestal, runa, pacto e atril: masmorras.cpp */, IN_SAQUE, IN_ARMAS, IN_MASM2, IN_MINAS, IN_MAPA, IN_VIDA /* frentes da 2.0, na ordem de frentes.cpp */ };
enum Flame : u8 { FL_NONE = 0, FL_TORCH, FL_FIRE, FL_BLUE, FL_SMOKE, FL_STEAM, FL_SPARK, FL_MAGIC, FL_LAVA, FL_FLIES, FL_GREEN };
struct ObjDef {
    string key, name; vector<int> mesh; float s0 = 1, s1 = 1; bool rnd = false; // rnd = natural (giro/posicao/escala por hash)
    int hp = 3; u8 tool = TL_ANY; int tier = 0; vector<Drop> drops; float r = .35f; bool small = false, solid = false, place = false; int h16 = 0;
    V3 lc; float lr = 0; V3 lo{ 0, 1, 0 }; u8 flame = 0, inter = 0; int fw = 1, fd = 1; int comfort = 0; int regrow = 0; string turn; int xp = 1; string snd = "wood"; int param = 0; bool shake = true; float yoff = 0; int vao = 0; bool penteada = false; /* arvore que o vento deitou: todas para o mesmo lado */ bool firme = false; /* barra mesmo com r = 0 (arco, coreto, costelas) */ float alc = 4; /* alcance visual: folga para nao sumir na borda da tela */ // vao = largura da passagem aberta no meio (portoes)
};
const int MANCHA_N = 16; /* celulas por unidade */ struct Mancha { int x0 = 0, z0 = 0, w = 0, h = 0; vector<u8> m; bool at(int x, int z) const { x -= x0; z -= z0; return x >= 0 && z >= 0 && x < w && z < h && m[z * w + x]; } }; Mancha manchaDe(const Vtx* v, u32 n, float y0, float y1);
struct Corpo { int x0 = 0, z0 = 0, w = 0, h = 0; float alto = 0; vector<float> d; float dist(float x, float z) const; }; /* o que barra, no espaco do modelo; dist = ate a borda */ bool temCorpo(const ObjDef& d); const Corpo* corpoDe(const ObjDef& d, int malha); extern int g_colossos; /* muda quando um colosso nasce ou some */
extern vector<ObjDef> objs; int objId(const string& key); // 0 se nao existe
void initObjs();
const ObjDef& objDef(int id);
bool objSmall(int o);
V3 objPos(const Layer& l, int x, int z, const ObjDef& d);  // centro visual
float objYaw(const Layer& l, int x, int z, const ObjDef& d); float objScale(const Layer& l, int x, int z, const ObjDef& d);
bool objOrigin(const Layer& l, int& x, int& z);     // resolve celulas de referencia; false se vazio
void placeObj(Layer& l, int x, int z, int id, int rot = 0); void removeObj(Layer& l, int x, int z); bool canPlace(const Layer& l, int x, int z, int id, bool strict = true);
inline void placeObj(Layer& l, int x, int z, const char* k, int rot = 0) { placeObj(l, x, z, objId(k), rot); }
