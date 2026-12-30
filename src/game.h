// Estado do jogo e interfaces entre os modulos
#pragma once
#include "data.h"
#include "gen.h"
#include <memory>
#include <map>

enum GState { GS_TITLE = 0, GS_LOADING, GS_PLAY };
enum StKind : u8 { S_BURN = 0, S_POISON, S_BLEED, S_SLOW, S_FREEZE, S_STUN, S_CURSE, S_KINDS };
struct Status { float t[S_KINDS] = {}, v[S_KINDS] = {}; bool on(int k) const { return t[k] > 0; } };
enum Affix { AX_NONE = 0, AX_VELOZ, AX_BLINDADO, AX_ARDENTE, AX_GELIDO, AX_VAMPIRO, AX_EXPLOSIVO, AX_INVOCADOR, AX_GIGANTE, AX_TROVAO, AX_COUNT };

struct Mob {
    u32 id = 0; int def = 0; V3 p, push; float yaw = 0, hp = 10, mhp = 10, dmg = 5, arm = 0, size = 1, r = .35f; int lvl = 1; AnimIn an; u32 seed = 0; const MonDef& D() const { return mons[def]; }
    float flash = 0, shake = 0, dead = -1, fade = 1, air = 0, vy = 0, barT = 0, gy = 0; Status s; float sTick = 0;
    int st = 0; float stT = 0, atkCd = 1, atkT = -1, atkDur = .7f; bool hitDone = false; V3 home, goal; float goalT = 0, homeR = 9; bool awake = false; float lost = 0; int cnt = 0;
    int affix = 0; bool elite = false, ally = false, pet = false, boss = false, stock = false; float life = -1; u32 cell = 0xFFFFFFFF; vector<V3> path; float pathT = 0; float power = 0, owner = 0;
    int phase = 0, pat = -1, seq = 0; float patT = 0, inv = 0; string title; V3 arena; float prod = 0; bool noDrop = false; bool gone = false; V3 lp; float stuck = 0, affT = 3, conT = 0; // chefe e criacao
    V3 vel, pp; float pyaw = 0, pv = 0, sqv = 0, tatT = 0, arco = .5f; int tat = 0; bool andou = false; // embalo, molas do corpo e tatica (0 ataca, 1 rodeia, 2 recua)
};
enum PKind { PJ_ARROW = 0, PJ_BOLT, PJ_STONE, PJ_WEB, PJ_SEED, PJ_ORB, PJ_ICE, PJ_FIRE, PJ_STAR, PJ_AXE, PJ_DISC, PJ_SLASH, PJ_WIND, PJ_SHARD, PJ_BOMB, PJ_PAGE, PJ_BALL, PJ_METEOR, PJ_ABELHA, PJ_PASSARO };
struct Proj { int kind = 0; V3 p, v; float r = .28f, dmg = 1, life = 1, age = 0, knock = 1, home = 0, grav = 0, size = 1, expl = 0, yaw = 0, y1 = 0; bool mine = true, back = false, abil = false, noproc = false, wall = true; int elem = 0, pierce = 0, bounce = 0, nh = 0, mesh = -1; u32 src = 0, hit[12] = {}; Col c; float st = 0; };
struct Zone { int kind = 0; V3 p; float r = 1, t = 0, dur = 3, tick = 0, dps = 1; bool mine = true; int elem = 0; };
struct Loot { V3 p, v; Item it; int coin = 0; float t = 0; bool mag = false; };
struct Later { float t; std::function<void()> f; };
struct Regrow { int layer; u32 i; u16 obj; float when; };
struct Npc {
    float tenta = 0; bool semMalha = true; /* corpo montado so quando aparece na tela */
    int id = 0; string name, role, title; int town = -1, house = -1, style = 0; Look look; int mesh = -1; V3 p, goal; float yaw = 0; AnimIn an; int layer = 0, st = 0; float stT = 0, sayT = 0, talkT = 0; string say; vector<V3> path; bool inside = false, met = false, fem = false; int love = 0, talked = -1, gifted = -1, line = 0, spot = -1; u32 seed = 0; V3 home; bool special = false; float bye = -1; int perk = 0, age = 0, hin = -1; float barkT = 0; int pd = -1, peca = -1, par = -1; bool festa = false; /* par: indice em pares(); festa: convidado do casamento */ /* o que leva na mao (W_...), pelo oficio */
};
enum QKind { QK_KILL = 0, QK_BRING, QK_LETTER, QK_VISIT, QK_FISH, QK_BOSS, QK_FORGE }; // QK_FORGE: target = tipo + 1 (0 qualquer arma), layer = nivel do metal, x = traco, z = qualidade * 16 + nivel do traco
struct Quest { int kind = 0, id = 0, town = 0, target = 0, need = 1, have = 0, layer = 0, x = 0, z = 0, gold = 0, xp = 0, day = 0; string title, desc, who; Item reward; bool taken = false, ready = false; };
struct Stats { float mhp = 100, def = 0, dmg = 1, aspd = 1, crit = .05f, critD = .6f, abil = 1, cdr = 0, move = 1, luck = 0, mine = 1, regen = 0, light = 5.5f, range = 1, area = 1, dodge = 0, magnet = 1.6f, swim = 1, taken = 1; };
enum Skill { SK_MINA = 0, SK_FORJA, SK_LUTA, SK_COLETA, SK_PESCA, SK_COZINHA, SK_COUNT }; extern const char* skillName[SK_COUNT];
struct Player {
    string name = "Viajante"; Look look; V3 p, push, goal; float yaw = 0, hp = 100, shield = 0, vy = 0, air = 0, climb = 0, flash = 0, iframe = 0, dead = -1; AnimIn an; int layer = 0; bool swimming = false; Status s; float sTick = 0;
    vector<Item> inv, eq; int hot = 0; i64 coins = 0; float atkT = -1, atkDur = .5f; bool hitDone = false; int combo = 0; float comboT = 0; float abCd[2] = {}, abMax[2] = { 1,1 }; float rollT = -1, rollCd = 0, sqv = 0, pyaw = 0; V3 rollDir, pvel; bool esq = false; int hits5 = 0, seqHits = 0; float seqT = 0, fury = 0; int furyN = 0; bool nextCrit = false; float nextMul = 0; float dashT = 0; V3 dashV; bool dashHit = false; float spinT = 0;
    float bt[BF_COUNT] = {}; int bl[BF_COUNT] = {}; int skill[SK_COUNT] = {}; float sxp[SK_COUNT] = {}; int bonusHp = 0; float bonusAb = 0; Stats st; int tw[T_COUNT] = {}, ta[T_COUNT] = {}, tp[T_COUNT] = {}; vector<int> syn; int pet = -1; u32 petMob = 0; float timeCd = 0; V3 bed; int bedLayer = 0; float regenT = 0; int act = 0; float actT = 0; float drinkCd = 0; float warp = 0; int bombs = 0; int vagas = 40; int temMont = 0, mont = 0, montou = 0; float montT = 0; V3 montOff; /* montarias que tem (bits), a escolhida e se esta em cima dela */
    // pesca
    int fish = 0; V3 bob; float fishT = 0, fishPos = .5f, fishV = 0, fishGoal = .5f, zone = .2f, zoneV = 0, prog = .3f; int fishItem = 0;
};
enum Screen { SC_NONE = 0, SC_INV, SC_CRAFT, SC_CHEST, SC_FURNACE, SC_ANVIL, SC_REFORGE, SC_FUSE, SC_JEWEL, SC_SHOP, SC_DIALOG, SC_BOARD, SC_MAP, SC_JOURNAL, SC_PAUSE, SC_OPTIONS, SC_FORGE, SC_WAY, SC_DEATH, SC_READ, SC_BED, SC_NEW, SC_SAVES, SC_ENDING };
enum Weather { WX_CLEAR = 0, WX_CLOUDY, WX_RAIN, WX_STORM, WX_SNOW, WX_BLIZZARD, WX_FOG, WX_ASH, WX_SAND, WX_PETALS, WX_STARS, WX_COUNT };
enum Event { EV_NONE = 0, EV_BLOOD, EV_METEOR, EV_FOG, EV_FEST, EV_RAID };
struct Settings { int diff = 1; float music = .55f, sfx = .8f, amb = .6f; int zoom = 0, quality = 2; bool full = false, shake = true, vsync = true, numbers = true, hints = true; int uiScale = 0; float bright = .5f; };
int camBase(), camMin(), camMax(); // pixel da cena no zoom normal e limites do deslocamento de zoom
struct NpcSave { int id = 0, love = 0, talked = -1, gifted = -1, met = 0, perk = 0; };
struct Game {
    int state = GS_TITLE; u32 seed = 1; double play = 0; float t = 0, dt = 0; int day = 1; float hour = 8; WorldInfo W; std::unordered_map<int, std::unique_ptr<Layer>> layers; Layer* cur = nullptr; int slot = 0;
    vector<Mob> mobs; vector<Proj> projs; vector<Zone> zones; vector<Loot> loots; vector<Later> laters; vector<Regrow> regrow; vector<Npc> npcs; vector<Quest> board, quests; u32 nextId = 1;
    float camYaw = 0, camYawT = 0; V3 cam; float shake = 0, hitstop = 0, slowmo = 0; int weather = 0; float wxMix = 1, wxT = 60; int wxReg = -1; int event = 0; float evT = 0; bool evDone = false; int raidLeft = 0;
    float spawnT = 0, critT = 0; int embers = 0; int bosses = 0; int abyssMax = 0; u32 waySeen = 0; vector<u8> codex, bestiary; vector<int> kills; vector<u8> itemSeen; int story = 0; float storyT = 0; string toast; float toastT = 0; string banner, bannerSub; float bannerT = 0; Col bannerC;
    Screen scr = SC_NONE; int scrX = 0, scrZ = 0; int focusX = -1, focusZ = -1, focusNpc = -1; u32 focusMob = 0; string focusText; u32 bossMob = 0; float fade = 0; int nQuest = 1; vector<std::pair<int, int>> stockDay; Settings set; bool pause = false, quit = false; float trans = 0; std::function<void()> transF; int curRegion = -1; int forgeTier() const { int n = 0; for (int i = 0; i < 8; i++) n += embers >> i & 1; return std::min(10, 3 + n); } int emberCount() const { return forgeTier() - 3 + ((embers & 255) == 255 ? 1 : 0); }
    vector<string> log; int stats[16] = {}; int village = 0; bool won = false; int bossItem = 0; vector<NpcSave> npcSave; vector<int> questDone; string forecast; std::map<int, int> prodDay; bool cheat = false; float saveT = 0; V3 mouseW; RayHit pick; bool pickOk = false; int merchTown = -1; int recArena[4] = {}; /* melhor rodada em cada liga da arena */ int cena = 0, cenaTipo = 0; /* par em cena (id do morador): 1 passeio, 2 casamento; nao vai para o disco */
};
extern Game G; extern Player P;
constexpr int INV0 = 40, INVMAX = 100, HOT = 10; inline int invN() { return clampT(P.vagas, INV0, INVMAX); } // vagas da mochila: cresce de 20 em 20 (100 e o teto: indices dali em diante sao as pecas do corpo)

// ---------- sistemas (systems.cpp) ----------
Layer* getLayer(int id); void gotoLayer(int id, V3 pos, bool instant = false); void newGame(u32 seed); void setupAfterLoad(); void updateSystems(float dt); void setupEnv(float dt);
bool isNight(); bool inCave(); int curReg(); int curLevel(); void later(float t, std::function<void()> f); void toast(const string& s); void banner(const string& a, const string& b, Col c = hex(0xffe0a0));
void dropItem(V3 p, Item it, float spread = 1); void dropCoins(V3 p, int n); void give(Item it, bool quiet = false); void rollDrops(const vector<Drop>& d, V3 p, float luck, int tier, int reg); Item randomEquip(int tier, Rng& r, float good = 0, int type = -1); vector<Item> chestLoot(int tier, int reg, Rng& r, int rich = 1); void openChest(TileEnt& e);
void breakObj(Layer& l, int x, int z, bool player); bool hitObj(Layer& l, int x, int z, float pow, int tool, int tier, V3 from); bool mineCell(Layer& l, int x, int z, float pow, int tier, bool chain = true); void breakCell(Layer& l, int x, int z, bool player);
void explode(V3 p, float r, float dmg, int pow, bool mine); int comfortAt(Layer& l, int x, int z); void gainXp(int sk, float v); float xpNeed(int lv); void useItem(int slot); void addBuff(int b, float dur, int lv = 1); bool owned(const Layer& l, int x, int z);
bool interact(int x, int z); string interactLabel(Layer& l, int x, int z); void sleepBed(); void placeUpdate(); void updateFishing(float dt, bool click, bool hold); void startEvent(int e); const char* weatherName(int w); void addEmber(int k); void summonBoss(int def, V3 p); void onKill(Mob& m); void upgradeForgeModel(); void hatch(int kind); float smeltTime(int item); void giveStarter(); string timeStr(); void passaHoras(float ate); void discover(); int forgeMax(); void respawn(); void teleportTo(int layer, V3 p, const string& why);
// ---------- fisica ----------
bool solidAt(const Layer& l, float x, float z, float y, float r, bool fly = false, bool ghost = false); bool moveBody(Layer& l, V3& p, float r, float dx, float dz, float climb = 1.05f, bool fly = false, bool ghost = false, bool swim = true); float floorAt(const Layer& l, float x, float z); bool freeSpot(const Layer& l, int x, int z); bool sight(const Layer& l, V3 a, V3 b); bool findPath(const Layer& l, V3 a, V3 b, vector<V3>& out, int maxN = 900); bool nearFree(const Layer& l, V3 c, float r0, float r1, Rng& r, V3& out);
// ---------- jogador (player.cpp) ----------
void updatePlayer(float dt); void recalcStats(); Item& held(); void drawPlayer(); int humanMesh(const Look& l, const HRig& r = HRig()); Look playerLook(); void useAbility(int k); void playerSwing(); V3 fwd(float yaw); V3 aimPoint(); bool hasTrait(int t); int traitW(int t); int traitA(int t); bool synOn(int i); bool uiBusy(); int weaponElem(const Item& it); Col elemCol(int e); void quickHeal(); void cancelActions(); void esquivaPerfeita(); void imagem(V3 p, float yaw, Col c, float dur);
// ---------- combate (combat.cpp) ----------
struct Hit { float dmg = 1, knock = 1; int elem = 0; V3 from; bool abil = false, noproc = false, crit = false, mine = true; float stun = 0; int src = 0; };
Mob* mobById(u32 id); bool hostile(const Mob& m); float hurtMob(Mob& m, Hit h); void hurtPlayer(float raw, V3 from, int elem, Mob* src, bool proj = false); void healPlayer(float v, bool show = true); void updateCombat(float dt); Proj& shoot(int kind, V3 p, V3 v, float dmg, bool mine, int elem = 0); void addZone(int kind, V3 p, float r, float dur, float dps, bool mine, int elem); int meleeArc(V3 o, float yaw, float arc, float range, float dmg, float knock, bool abil, int elem = -1); void areaHit(V3 p, float r, float dmg, float knock, bool mine, int elem, bool abil = true, bool noproc = true); float weaponDmg(); void applyStatus(Status& s, int k, float dur, float v = 0); Mob* nearestFoe(V3 p, float r, u32 except = 0); void killMob(Mob& m); void drawProjs(); void drawZones(); bool critter(const Mob& m); void chainBolt(Mob& from, float dmg, int n); float elemMul(int atk, const MonDef& d); void statusFx(Status& s, V3 p, float r, float h, float dt);
// ---------- poderes dos metais (poder.cpp) ----------
Col cor7(float h); void metalFx(int metal, V3 p, float amt, float spread, int ctx = 0); void metalVeio(int metal, V3 topo, float dt); void metalQuebra(int metal, V3 p); void metalAura(const M4* ossos, float dt); void poderZera(); void poderTick(float dt); void poderDesenha(); void desenhaPassaro(const Proj& p); void desenhaPoca(const Zone& z, float k);
void poderAcerto(Mob& m, const Hit& h, float d, bool crit, float pc); void poderGolpe(V3 o, int el, float W); float poderMul(const Mob& m, const Hit& h); void poderMemoria(float d); float poderRitmo(bool ferramenta); float poderPasso(); float poderRolo(); void poderAbate(Mob& m); bool poderEvita(V3 from, Mob* src); float poderAmortece(float d, int elem); void poderFerido(float d, V3 from, Mob* src); bool poderRenasce(); void poderRolar(); void poderStats(Stats& s);
bool poderFunde(); float poderForca(Layer& l, int x, int z, float pw, bool veio, int metal); void poderBatida(Layer& l, int x, int z, int tier); void poderAchados(V3 p, int metal, int reg, int depth); void poderQuebra(Layer& l, int x, int z, float pw, int tier, int metal);
// ---------- criaturas (mobs.cpp) ----------
Mob& spawnMob(int def, V3 p, int lvl, bool elite = false); void updateMobs(float dt); void drawMobs(); void spawnAlly(V3 p, float dmg, float life); void spawnPet(); void updateBoss(Mob& m, float dt); string mobName(const Mob& m); extern const char* affixName[AX_COUNT]; string mobLabel(const Mob& m); void mobInteract(Mob& m); int levelAt(float x, float z); bool mobStep(Mob& m, V3 dir, float sp, float dt, float resp = 9); void mobProj(Mob& m, int code, V3 tgt, float mul = 1, float spread = 0, int n = 1); void bossMove(Mob& m, float dt); void refundSummon();
// ---------- gente (npc.cpp) ----------
struct ArenaInfo { bool on = false, grande = false; int liga = 0, rod = 0, st = 0, vivos = 0, pecas = 0; float t = 0; i64 moedas = 0; string nome; }; const ArenaInfo& arena(); const char* ligaNome(int k); void arenaMenu(int npc); void openTalk(int i, const string& text); void arenaTick(float dt); void arenaDesenha(); string arenaRotulo(const string& k); bool arenaUsa(const string& k); void arenaSai(bool ja = false); void arenaSaiu(); void arenaFecha(); bool arenaCaiu(V3& p, int& camada); V3 arenaPorta(int& camada); int arenaHumor(); void arenaTeste(int liga, int rod); vector<int> chefesVencidos(); Npc figurante(int k, int reg); void desenhaFigurante(Npc& n);
void initNpcs(); void guardaNpcs(); int amorEstado(const Npc& n); int amorPasseios(const Npc& n); int amorDias(const Npc& n); int conjuge(); string amorDica(const Npc& n); int amorCasa(); /* 0 nada 1 namoro 2 casamento 3 acabou */ void updateNpcs(float dt); void drawNpcs(); void talkTo(int i); namespace rosto { struct Jeito; } rosto::Jeito jeitoDe(const Npc& n); vector<Item> shopStock(const Npc& n, int day); void refreshBoard(int town); void questEvent(int kind, int target, int n = 1); void checkQuests(); bool encomendaServe(const Quest& q, const Item& it); vector<int> encomendaPecas(const Quest& q); int encomendaCapricho(const Quest& q, const Item& it); vector<string> encomendaPede(const Quest& q, bool curto = false); bool turnIn(Quest& q); struct DlgOpt { string text; std::function<void()> f; }; struct Dialog { string who, sub, text; vector<DlgOpt> opt; int npc = -1; float t = 0; Look look; bool hasLook = false; bool narra = false; int cora = 0, humor = 1; /* pares: narracao, vermelho no rosto (0 a 3) e humor do retrato */ }; extern Dialog dlg; void say(const string& who, const string& sub, const string& text, vector<DlgOpt> o = {}); void updateStory(); string storyText(); int hearts(const Npc& n); bool canBuy(const Npc& n); string npcRole(const Npc& n); void acceptQuest(const Quest& q); string storyHint(); V3 storyTarget(bool& ok, int& layer); int priceBuy(const Item& it, const Npc& n); int priceSell(const Item& it);
// ---------- efeitos (fx.cpp) ----------
namespace fx {
    struct Part { V3 p, v; float t = 0, life = 1, size = 2, grav = 0, drag = 0, rot = 0, vr = 0, floor = -99; Col c0, c1; u8 type = 0; bool add = false, lit = false, shrink = true; float wind = 0; };
    Part& add(V3 p, V3 v, float life, float size, Col a, Col b, u8 type = PT_SQ, bool addv = false);
    void burst(V3 p, int n, Col a, Col b, float spd, float size, float life, u8 type = PT_SQ, bool addv = false, float up = 1, float grav = 9); void dust(V3 p, int n, Col c = hex(0xb8a890)); void ring(V3 p, float r, Col c, float dur = .4f, float w = .12f); void elem(V3 p, int e, int n); void heal(V3 p, int n = 8); void smoke(V3 p, int n, float s = 1);
    void text(V3 p, const string& s, Col c, float size = 1); void slash(V3 p, float yaw, float arc, float r0, float r1, Col c, float dur, int dir = 1, float y = .7f, float tilt = 0); void bolt(V3 a, V3 b, Col c, float dur = .18f, float w = .10f, bool zig = true); void tele(int shape, V3 p, float yaw, float r, float w, float dur, Col c = hex(0xff4030), u32 follow = 0); void beam(V3 a, V3 b, float w, Col c, float dur); void pillar(V3 p, float r, float h, Col c, float dur); void flash(V3 p, Col c, float r, float dur);
    void shake(float a); void clear(); void update(float dt); void draw(); void drawTexts(); void ambient(float dt); extern int count; void ripple(float x, float z, float s); void chao(V3 p, V3 dir, int n, float f = 1);
}
void drawObjs(Layer& l, V3 c); void drawLoots(); int itemMeshId(const Item& it, float& scale);
// ---------- som (audio.cpp) ----------
namespace snd { void init(); void play(const char* n, V3 p, float vol = 1, float pitch = 1); void ui(const char* n, float vol = 1, float pitch = 1); void update(float dt); void close(); void mobSound(const Mob& m, int kind); void testRender(const string& dir); }
// ---------- montarias (montaria.cpp) ----------
bool montado(); bool montariaVoando(); bool montariaCalma(); bool montariaQuente(); bool montariaSecoNaAgua(); bool montariaLava(); int montariaDaCidade(int t); float montariaLarga(int i); void montariaTecla(bool troca); bool desmonta(bool queda); bool aprendeMontaria(int i); void montariaFerida(float d); float montariaChao(const Layer& l, int cx, int cz, int g, float ty); void montariaAnda(V3 mv, float want, float bonus, float dt); void montariaAtualiza(float dt); void montariaDesenha(); void montariaCamada(); void montariaMostra(int i, V3 p, float yaw, float t, float spd, int mesh);
// ---------- telas (ui.cpp) ----------
namespace ui { void init(); void open(Screen s, int x = 0, int z = 0); void close(); void frame(); bool wantsMouse(); void title(float dt); void loading(); void openShop(int npc); void openDialog(); extern int S; }
// ---------- salvar (save.cpp) ----------
bool saveGame(bool wait = false); bool saveFailed(); bool saveNow(); bool loadGame(int slot); struct SlotInfo { bool ok = false; string name; int day = 0, embers = 0; float play = 0; string place; Look look; }; SlotInfo slotInfo(int slot); void deleteSlot(int slot); void saveSettings(); void loadSettings(); bool saving();
