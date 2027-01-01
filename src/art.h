// Modelos 3D procedurais
#pragma once
#include "core.h"
#include "mesh.h"
#include "gfx.h"
#include "tex.h"

namespace art {
    // entradas de masmorra e ruinas (art_ruina.cpp); k = regIx da regiao
    MB portaMasm(int k, bool ossos); int portaPedras(); V3 portaPedra(int i); u32 pedraBrilho(int k); MB pedestalM(); MB runaM(); MB runaPedra(); MB pactoM(); MB atrilM(); MB ruinaArco(int k, bool inteiro); MB ruinaCabeca(int k); MB ruinaMao(int k); MB ruinaObelisco(int k); MB ruinaParede(int k, int v); MB ruinaTumba(int k, bool aberta); MB ruinaAltar(int k); MB ruinaColunata(int k, int v);
    // natureza
    enum TreeKind { T_AUTUMN, T_GOLD, T_GREEN, T_DARK, T_BIRCH, T_PINE, T_PINESNOW, T_WILLOW, T_DEAD, T_PALM, T_CHAR, T_CRYSTAL, T_GOTHIC, T_CHERRY, T_SHROOM, T_GIANT, T_ROOT, T_WIND, T_PLUME, T_CRIMSON };
    MB tree(TreeKind k, u32 seed); MB rockMesh(u32 seed, float size, Col c, Col top, float topAmt); MB bush(u32 seed, Col lo, Col hi, int berries, Col berry); MB cactus(u32 seed); MB crystalCluster(u32 seed, Col c, float size, int n, float glow = .55f); MB stump(u32 seed); MB fallenLog(u32 seed, bool moss);
    MB ribs(u32 seed); MB giantSkull(u32 seed); MB stalagmite(u32 seed, Col c); MB roots(u32 seed); MB glowShroom(u32 seed, Col c); MB icicles(u32 seed); MB oreChunk(u32 seed, Col c, Col hi, int kind); MB herb(int kind, u32 seed); MB rootArch(u32 seed); MB coral(u32 seed, Col c); MB beehive(); MB nestEgg(); MB webBig(u32 seed);
    // Ilhas Partidas e Jardim Carmesim (art_ceu.cpp)
    void rosa(MB& m, V3 p, float r, float yaw, float tilt, Col c, float em); MB arvRoseira(u32 seed); MB roseira(u32 seed, bool flor); MB sarcal(u32 seed); MB arcoRosa(u32 seed); MB fonteRubra(); MB estatuaVeu(u32 seed); MB lampiaoCandeia(); MB caixaoFlor(u32 seed); MB rosaViva(int fase);
    MB denteLeao(u32 seed, bool cheio); MB ilhota(u32 seed); MB pedraFlutua(u32 seed); MB correnteVento(); MB sinoVento(u32 seed); MB ninhoGrande(u32 seed); MB lampiaoVento(); MB cataVento();
    // construcoes
    struct HouseStyle { u32 wall = 0xd8c8a4, beam = 0x5a3c28, roof = 0x7e4030, stone = 0x8a8078; int wallTex = MT_PLASTER, roofTex = MT_SHINGLE, kind = 0; float pitch = 1.0f; bool snow = false, timber = true, stilts = false; u32 glow = 0xffc868; };
    MB house(const HouseStyle& s, int w, int d, bool two, bool frontGable, u32 seed, int sign = 0);
    MB tower(const HouseStyle& s, float r, float h, u32 seed); MB windmillBody(); MB windmillSails(); MB lighthouse(); MB tentMesh(Col a, Col b, float s); MB ruinWall(u32 seed, Col c, int len); MB church(); MB castleGate(); MB observatory(); MB treeHouse(u32 seed); MB dwarfHall(u32 seed); MB greatForge(int stage); MB shipwreck(); MB giantRibcage();
    MB wallTower(int k); MB cityGate(int k, bool lado); MB castle(); MB cathedral(); MB clockTower(); MB guildHall(); MB library(); MB manor(const HouseStyle& s, int w, int d, u32 seed); MB trunkHouse(u32 seed); MB shroomHouse(u32 seed); MB sailShip(int k); MB gazebo(); MB bigFountain(); MB motherTree(); MB bigTree(int k, u32 seed); MB arcoFlores(); MB streetProp(int k, u32 seed); // art_cidade.cpp (k das muralhas: 0 capital 1 Cinzaforte 2 Vigilia)
    // objetos
    MB prop(const string& key, u32 seed = 1);
    int upload(MB& m, bool shadow = true, float ao0 = 0, float ao1 = 0, float k = .7f);
}
