// Dados do jogo: metais, gemas, tracos, itens, receitas, monstros
#pragma once
#include "chars.h"
#include "objs.h"
#include "item.h"
enum Trait : u8 { T_NONE = 0, T_COND, T_LEVE, T_ROBUSTO, T_AMBAR, T_ESPORO, T_SAGRADO, T_FORTUNA, T_VENENO, T_MARE, T_PERFURA, T_RAIO, T_GELO, T_PRECISO, T_FOGO, T_ESTILHACO, T_SOLAR, T_LUNAR, T_SANGUE, T_SOMBRA, T_ECO, T_ESTRELA, T_GRAV, T_RUNA, T_COLOSSO, T_VENTO, T_DRACO, T_TEMPO, T_CAOS, T_HARMONIA, T_ABISSAL, T_PRIMORDIAL,
    T_FURIA, T_FLUXO, T_VIGOR, T_AGIL, T_MALDICAO, T_IMPECAVEL, T_CARRASCO, T_PRISMA,
    T_APARAR, T_VARRER, T_COSTAS, T_HEMORRAGIA, T_ATORDOAR, T_ALCANCE, T_CEIFAR, T_SAQUE, T_ESMAGAR, T_MULTI, T_EXPLOSIVO, T_ARCANO, T_INVOCAR, T_RICOCHETE, T_COMBO, T_PUXAO,
    T_FAISCA, T_RAIZ, T_SABER, T_IMA, T_MERCURIO, T_AFETO, T_MIRAGEM, T_CRISTAL, T_FURTO, T_SERENO, T_FLORA, T_BOLHA, T_NEON, T_EGIDE, T_FATUO, T_ENXAME, T_AURORA, T_METEORO, T_TROVAO, T_MAGMA, T_RADIO, T_FEIXE, T_FENDA, T_NOVA, T_JUIZO, T_FENIX, T_GAIA, T_SINGULAR, T_ETERNO,
    T_GEMEO, T_SENTINELA, T_ESGRIMA, T_BALUARTE, T_COICE, T_REFRAO, T_NAUFRAGIO, T_CICLONE, T_GULA, T_COMANDO,
    T_CH_GELEIA, T_CH_CARVALHO, T_CH_SAPO, T_CH_CAPITAO, T_CH_LEVIATA, T_CH_JARL, T_CH_IGNAROTH, T_CH_VESPER, T_CH_REI, T_CH_COELHO, T_CH_DAMA, T_CH_SINEIRO, T_CH_FERREIRO, T_CH_VYRKHAN, T_CH_DEVORADOR, T_CH_RAINHA,
    T_PESO, T_PAVIO, T_REVIDE, T_ASCENSO, T_NIMBO, T_TRINDADE, T_ARSENAL, T_TREMOR, T_ROSA, T_SEDE, T_ECLIPSE, T_QUASAR, T_PLANETAS, T_CH_GRIFO, T_CH_CONDE, T_COUNT }; // o numero vai para a gravacao: tracos novos so no fim
enum Elem : u8 { EL_NONE = 0, EL_FIRE, EL_ICE, EL_BOLT, EL_POISON, EL_HOLY, EL_SHADOW, EL_ASTRAL, EL_WATER, EL_WIND, EL_EARTH, EL_BLOOD, EL_COUNT };
struct TraitDef { const char* name; u32 col; u8 elem; const char* w; float w0, w1; const char* a; float a0, a1; const char* p; float p0, p1; }; // arma, armadura, ferramenta: texto com %d + valor base e por nivel
extern const TraitDef traitDefs[T_COUNT];
inline float tvW(int t, int lv) { return lv > 0 ? traitDefs[t].w0 + traitDefs[t].w1 * (lv - 1) : 0.f; }
inline float tvA(int t, int lv) { return lv > 0 ? traitDefs[t].a0 + traitDefs[t].a1 * (lv - 1) : 0.f; }
inline float tvP(int t, int lv) { return lv > 0 && traitDefs[t].p ? traitDefs[t].p0 + traitDefs[t].p1 * (lv - 1) : 0.f; }
// efeito que o metal solta (veio, arma na mao, armadura), pele animada no shader e forma do veio
enum FxKind : u8 { FX_NADA = 0, FX_FAISCA, FX_CHAMA, FX_NEVE, FX_BOLHA, FX_PETALA, FX_ESTRELA, FX_RAIO, FX_FUMACA, FX_GOTA, FX_ARCO, FX_SOM, FX_OURO, FX_ORBITA, FX_IMPLODE, FX_AURORA, FX_FOLHA, FX_FATUO, FX_ABELHA, FX_CORACAO, FX_RUNA, FX_LUZ, FX_ESPORO, FX_RADIO, FX_VENTO, FX_TEMPO, FX_KINDS };
enum Pele : u8 { PL_NADA = 0, PL_ARCO, PL_NEBULA, PL_MAGMA, PL_AURORA, PL_PULSO, PL_VAZIO, PL_PEROLA, PL_VEIOS, PL_LUZ, PL_BANDAS, PL_SEIVA, PL_CIRCUITO, PL_FANTASMA, PL_MERCURIO, PL_RUNAS, PL_KINDS }; constexpr int LAY_PELE = 200; // camada de textura >= 200 = pele animada
enum Forma : u8 { FM_COMUM = 0, FM_CUBOS, FM_DEGRAUS, FM_AGULHAS, FM_BOLHAS, FM_PETALAS, FM_METEORO, FM_FAVO, FM_ESTRELA, FM_ANEIS, FM_CHAMAS, FM_LAMINAS, FM_GALHOS, FM_KINDS };
struct Metal { const char* key, * name; int tier; u32 c, h; u8 trait; bool cryst; u32 glow; float dmg, spd, def; const char* lore; u8 t2 = 0, fx = 0, pele = 0, forma = 0; };
constexpr int METALS = 80, M_PRIMORDIAL = 30; extern const Metal metals[METALS]; int metalId(const string& key); const vector<int>& metalOrder(); // o indice vai para a gravacao: metais novos so no fim; metalOrder = por nivel, para as listas
inline int peleLay(const Metal& m) { return m.pele ? LAY_PELE + m.pele : 0; }
struct Gem { const char* key, * name; u32 c; u8 trait; const char* lore; }; constexpr int GEMS = 8; extern const Gem gems[GEMS];
// tipos de equipamento: 0..19 e 50..55 armas, 20..25 ferramentas, 30..35 armaduras e acessorios
enum EqType { E_ELMO = 30, E_PEITO, E_BOTAS, E_ANEL, E_AMULETO, E_LANTERNA, E_COUNT };
struct WeaponDef { const char* name; bool fem; float dmg, rate, range, arc; u8 akind; bool two, ranged; float cd; const char* abil, * abilDesc; u8 trait; int n1, n2, wood; const char* desc; };
const WeaponDef& wdef(int type); inline bool isWeaponT(int t) { return (t >= 0 && t < W_PICARETA) || (t >= W_BACAMARTE && t < W_FIM); } constexpr int ARMAS = 26; extern const int armasTipos[ARMAS]; int armaPos(int t); inline bool isToolT(int t) { return t >= 20 && t < 26; } inline bool isArmorT(int t) { return t >= 30 && t < E_COUNT; } inline bool seguraT(int t) { return isWeaponT(t) || isToolT(t); }
struct Prefix { const char* m, * f; float dmg, spd, crit, critd, abil, def; int hp; float luck, move; int w; }; constexpr int PREFIXES = 20; extern const Prefix prefixes[PREFIXES]; // [0] = nenhum
extern const char* qualityName[6]; extern const float qualityMul[6]; extern const u32 qualityCol[6];
struct Synergy { u8 a, b; const char* name, * desc; }; constexpr int SYNS = 32; extern const Synergy syns[SYNS];

enum IKind : u8 { IK_NONE = 0, IK_MAT, IK_ORE, IK_INGOT, IK_GEM, IK_FOOD, IK_POTION, IK_SEED, IK_OBJ, IK_BLOCK, IK_FLOOR, IK_EQUIP, IK_FISH, IK_BOMB, IK_SUMMON, IK_KEY, IK_EMBER, IK_MONTARIA, IK_MOCHILA };
enum IconK : u8 { IC_NONE = 0, IC_INGOT, IC_ORE, IC_GEM, IC_RAWGEM, IC_LOG, IC_BOTTLE, IC_APPLE, IC_BERRY, IC_BREAD, IC_BOWL, IC_MEAT, IC_FISH, IC_SHROOM, IC_EGG, IC_CHEESE, IC_PIE, IC_BONE, IC_FEATHER, IC_CLOTH, IC_GEL, IC_COIN, IC_BOOK, IC_SCROLL, IC_KEY, IC_SEED, IC_BOMB, IC_ORB, IC_EMBER, IC_STONE, IC_FIBER, IC_SHELL, IC_PEARL, IC_HEART, IC_FANG, IC_EYE, IC_ROPE, IC_DUST, IC_SKULL, IC_CARROT, IC_CAKE, IC_SKEWER, IC_JAR, IC_ACORN, IC_COCONUT, IC_WHEAT, IC_CORAL, IC_CRAB, IC_THORN, IC_PUMPKIN, IC_ICE, IC_SCALE, IC_OBJ, IC_BLOCK, IC_FLOOR, IC_EQUIP, IC_BELL, IC_CROWN, IC_SPARK, IC_BUQUE, IC_ALIANCA, IC_BOMBOM, IC_PERFUME, IC_MONTARIA, IC_MOCHILA };
enum Buff : u8 { BF_NONE = 0, BF_FORCA, BF_PRESSA, BF_PEDRA, BF_REGEN, BF_SORTE, BF_MINERA, BF_LUZ, BF_ARCANO, BF_FARTO, BF_CALOR, BF_NADADOR, BF_FURIA, BF_ACONCHEGO, BF_BENCAO, BF_VENENO, BF_FOGO, BF_GELO, BF_LENTO, BF_COUNT };
extern const char* buffName[BF_COUNT]; extern const u32 buffCol[BF_COUNT]; extern const char* buffDesc[BF_COUNT];
struct ItemDef { string key, name, desc; u8 kind = 0, icon = 0; int stack = 999, value = 1, tier = 1; Col c, c2; int ref = 0; int heal = 0; u8 buff = 0; float dur = 0; int buffLv = 1; int mesh = 0; u8 pele = 0; float luz = 0; };
extern vector<ItemDef> items; int itemId(const string& key); const ItemDef& itemDef(int id); void initItems(); MB itemMesh(const ItemDef& d);
inline Item mk(int id, int n = 1) { Item i; i.id = (u16)id; i.n = n; return i; } inline Item mk(const string& k, int n = 1) { return mk(itemId(k), n); }
// equipamento modular
Item makeEquip(int type, int m1, int m2, int gem, int quality, u32 seed); void computeEquip(Item& it); string equipName(const Item& it); string itemName(const Item& it); Col itemCol(const Item& it); int itemRarity(const Item& it); int itemValue(const Item& it); int equipTier(const Item& it);
bool ingrediente(int id); bool stackable(const Item& a, const Item& b); bool addItem(vector<Item>& v, Item& it, int slots); /* no que nao couber, "it" fica com a sobra */ inline bool addItem(vector<Item>& v, Item&& it, int slots) { return addItem(v, it, slots); } int countItem(const vector<Item>& v, int id); bool takeItem(vector<Item>& v, int id, int n);
struct FuseResult { Item it; vector<int> newSyn; int cost = 0; int ess = 0; }; FuseResult fuseItems(const Item& base, const Item& cat); bool canFuse(const Item& a, const Item& b, string* why = nullptr); vector<string> nomesDaPeca(const Item& it, u32 seed, int n); // nomes.cpp: nomes de RPG pelo tipo e pelo metal da base
int traitLv(const Item& it, int t); void addTrait(Item& it, int t, int lv); vector<int> itemSyns(const Item& it); string traitText(int t, int lv, int slot); // slot 0 arma 1 armadura 2 ferramenta
WLook equipLook(const Item& it); int equipMesh(const Item& it, bool desperta = false); // malha em cache
struct Unique { const char* key, * name; u8 type; u8 m1, m2, gem; vector<TraitLv> tr; float pow; const char* lore; int tier; int tema = 0; }; extern vector<Unique> uniques; Item makeUnique(int i, float scale = 1);
struct Chefao { const char* mon, * mat, * nome; u8 icon; u32 c, c2; int val; const char* desc; }; const vector<Chefao>& chefoes(); // quem solta o que; a posicao + 1 e o tema das armas
int temaDe(const Item& it); int temaDoMat(int id); int temaDoMonstro(int def); vector<int> armasDoTema(int tema); Item forjaChefe(int u, int m1, int m2, int gem, int quality, u32 seed);
struct Recipe { string out; int n; vector<std::pair<string, int>> in; u8 st; int tier; const char* cat; }; extern vector<Recipe> recipes; void initRecipes();
float tierPow(float t);
// monstros
enum AI : u8 { AI_HOP = 0, AI_WALK, AI_FLY, AI_RANGED, AI_CHARGE, AI_BURROW, AI_TURRET, AI_BOMB, AI_CASTER, AI_MIMIC, AI_GHOST, AI_CRITTER, AI_BOSS };
enum MFlag : u32 { MF_UNDEAD = 1, MF_SHADOW = 2, MF_NIGHT = 4, MF_CAVE = 8, MF_SURF = 16, MF_WATER = 32, MF_PASSIVE = 64, MF_ARMOR = 128, MF_SPLIT = 256, MF_BIG = 512, MF_BOSS = 1024, MF_PHASE = 2048, MF_LIVESTOCK = 4096, MF_ELITEONLY = 8192, MF_COWARD = 16384 };
struct MonDef { string key, name; CLook look; u8 ai = 0; float hp = 10, dmg = 5, spd = 2, size = 1, r = .35f; int lvl = 1; u32 fl = 0; u8 elem = 0, proj = 0; vector<u8> regs; vector<Drop> drops; int gold = 2; int mesh = 0, wmesh = 0; float atkT = .7f, range = 1.2f; const char* snd = "slime"; const char* lore = ""; float w = 1; float vis = 1; /* so o desenho: bichos miudos saem maiores, com mais pixels */ };
extern vector<MonDef> mons; int monId(const string& key); void initMons(); void initData();
struct Montaria { const char* key, * nome, * mon, * poder, * onde; int town, preco; float vel, tam; u32 fl; int r1, r2; u32 a, b, c; float gl; u32 manta, fio; }; const vector<Montaria>& montarias();
MB montariaFigura(int i, float yaw);
struct Fish { const char* key; int reg; float rare; bool night, cave; }; extern const vector<Fish> fishes;
struct Crop { const char* seed, * out; const char* obj; float days; int n0, n1; }; extern const vector<Crop> crops;
