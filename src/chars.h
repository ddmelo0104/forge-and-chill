// Personagens articulados: humanoides, criaturas, armas e poses
#pragma once
#include "art.h"
enum HBone { HB_PELVIS = 0, HB_TORSO, HB_HEAD, HB_ARML, HB_FOREL, HB_ARMR, HB_FORER, HB_LEGL, HB_SHINL, HB_LEGR, HB_SHINR, HB_CAPE, HB_CAPE2, HB_HAIR, HB_JAW, HB_HANDR, HB_HANDL, HB_PEL, HB_PER, HB_CAPE3, HB_N }; // PEL/PER = pes
enum HairS { HR_NONE, HR_SHORT, HR_MESSY, HR_LONG, HR_PONY, HR_BUN, HR_MOHAWK, HR_CURLY, HR_BRAIDS, HR_BOB, HR_LADO, HR_RASPADO, HR_TOPETE, HR_SAMURAI, HR_ONDAS, HR_TRANCA, HR_DREADS, HR_FIM };
enum HatS { HT_NONE, HT_HOOD, HT_STRAW, HT_WIZARD, HT_MINER, HT_CROWN, HT_CHEF, HT_BAND, HT_FUR, HT_PLATE, HT_HORNED, HT_SKULLMASK, HT_TURBAN, HT_FEATHER, HT_TRICORN, HT_CIRCLET, HT_PLAGUE, HT_KETTLE, HT_LEAF, HT_GREATHELM, HT_SHROOM, HT_BUNNY };
enum BodyS { BD_CLOTH, BD_LEATHER, BD_PLATE, BD_ROBE, BD_FUR, BD_APRON, BD_BONES, BD_ROCK, BD_BARK, BD_RAGS, BD_DRESS, BD_ICE, BD_CRYSTAL, BD_MAGMA, BD_COLETE, BD_CASACO };
struct Look {
    Col skin = hex(0xe8b48c), hair = hex(0x6a3e24), shirt = hex(0x8a4a3a), pants = hex(0x4a4a5a), boots = hex(0x4a3224), metal = hex(0x9aa2b0), trim = hex(0xe0b050), eye = hex(0x241a1c), cape = hex(0x7a2430);
    int hs = HR_SHORT, hat = HT_NONE, body = BD_CLOTH, beard = 0, helm = 0; bool hasCape = false, pack = false, pads = false, tusks = false, horns = false, ears = false; float eyeGlow = 0, bulk = 1, headS = 1; int mask = 0; u32 seed = 1;
    u8 forma = 0, olho = 0, sobr = 0, marca = 0; Col corM = hex(0x8a2a34); float alt = 1; // forma: 0 atletica, 1 ombros largos, 2 cintura marcada, 3 encorpada; olho e sobr = desenho do olhar; marca = cicatriz, sardas, pintura; alt = altura
    u8 pele = 0, peleE = 0, peleB = 0; Col metE{ 0,0,0,0 }, metB{ 0,0,0,0 }; float luz = 0, luzE = 0, luzB = 0; // so no heroi, fora da gravacao: pele animada, cor e brilho do peito, do elmo e das botas
};
// proporcoes por raca/porte
struct HRig { float hip = .53f, leg = .225f, torso = .40f, shW = .205f, arm = .195f, fore = .185f, head = .240f, s = 1; };
const float QUADRIL_X = .097f, PULSO = .058f; // distancia de cada perna ao meio; do pulso ate o meio da mao fechada
inline float capaPasso(const HRig& q) { return (q.torso + q.leg * 2) * .285f; } // comprimento de cada dobra da capa
M4 actorBase(V3 pos); // inclinacao de camera: rosto visivel de cima
MB humanoidMesh(const Look& l, const HRig& r = HRig());
// Pose: eixos do personagem (+z frente, +y cima, +x lado ESQUERDO). Bracos e pernas por angulo (x negativo = para a frente, y = para dentro, z = para fora) ou por ALVO:
// a mao vai ate o ponto e o cotovelo dobra sozinho; o pe fica no chao e o joelho dobra sozinho. k = quanto vale o alvo (0 angulo, 1 alvo).
struct HPose {
    V3 root; float yaw = 0, pitch = 0, roll = 0; V3 bacia, torso, head, armL{ .02f,0,.09f }, armR{ .02f,0,.09f }, legL, legR; float foreL = -.22f, foreR = -.22f, shinL = 0, shinR = 0, cape = .1f, cape2 = .04f, cape3 = .03f, capeL = 0, jaw = 0, squash = 1, incF = 0, incL = 0;
    V3 mR, mL, cR{ -.45f,-.75f,-.55f }, cL{ .45f,-.75f,-.55f }; float kR = 0, kL = 0; // alvo das maos a partir do ombro, em tamanhos de braco; c = para onde aponta o cotovelo
    V3 aY{ 0,1,0 }, aX{ 0,0,1 }, bY{ 0,1,0 }, bX{ 1,0,0 }; float kA = 0, kB = 0; // peca da mao direita (a) e da esquerda (b): direcao do cabo e do fio
    V3 seg; float kS = 0; bool segE = false; // a outra mao agarra este ponto da peca (segE: a peca esta na esquerda)
    V3 fL, fR; float kF = 1, gL = 0, gR = 0, oL = .10f, oR = .10f; // pes: x para fora, y acima do chao, z para a frente; g = ponta para baixo, o = ponta para fora
};
void humanoidBones(const HRig& r, const HPose& p, V3 pos, float yaw, float scale, M4* out);
enum WType : u8 { W_ESPADA = 0, W_ESPADAO, W_ADAGA, W_MACHADO, W_MARTELO, W_LANCA, W_FOICE, W_KATANA, W_MANGUAL, W_ARCO, W_BESTA, W_CAJADO, W_GRIMORIO, W_CHAKRAM, W_MANOPLA, W_CHICOTE, W_GEMEAS, W_ALABARDA, W_FLORETE, W_ESCUDO, W_PICARETA = 20, W_MACHADINHA, W_VARA, W_ENXADA, W_MARRETA, W_TOCHA, W_PA = 40, W_VASSOURA, W_LAMPIAO, W_CANECA, W_BORDAO, W_ALAUDE, W_BACAMARTE = 50, W_LIRA, W_ANCORA, W_LEQUE, W_CUTELO, W_ESTANDARTE, W_FIM }; /* o numero vai para a gravacao: tipos novos so depois de W_ESTANDARTE. 40 a 45: so para a mao dos moradores, nunca viram item; 30 a 35 sao armaduras */
inline bool maoEsqT(int t) { return t == W_ARCO || t == W_BESTA || t == W_BACAMARTE || t == W_LIRA || t == W_ESCUDO; } inline bool parT(int t) { return t == W_MANOPLA || t == W_GEMEAS; } // na mao esquerda / uma peca em cada mao
bool duasMaos(int t); // a pose segura o cabo com as duas maos
/* poses de golpe da 2.0 (akind 14 em diante: so o heroi usa; criaturas e moradores ficam nas de 0 a 13) */ enum { G_SOBE = 14, G_GIRA, G_RACHA, G_CEIFA, G_FUNDO, G_VARRE, G_REVES, G_SACA, G_GANCHO, G_PALMA, G_RAJADA, G_XIS, G_INVESTE, G_BORDA, G_ABRE, G_ORBE, G_FOLHAS, G_LACO, G_FINCA, G_TRIPLO, G_COICE, G_ACORDE, G_SALTO, G_POSES }; float golpeHora(int ak); float golpeArma(int ak); /* quando acerta e quando esta todo armado, de 0 a 1 */
struct WLook; void armaEnfeita(MB& m, const WLook& w); /* enfeite.cpp */
struct WLook { int type = 0; Col m1 = hex(0xb8c0d0), h1 = hex(0xf0f4ff), m2 = hex(0xd0a048), gem = hex(0xff5040); bool hasGem = false; float glow = 0; Col glowC; int fancy = 0; int k1 = 0; int p1 = 0, p2 = 0; int tema = 0; int faixa = 0, qual = 2, mais = 0, desp = 0; }; /* faixa 0 simples, 1 trabalhada, 2 grandiosa; qual = qualidade; mais = aprimoramento; desp = forma desperta */ // fancy 0..4; k1 1 = cristalino; p1/p2 = pele animada (camada) da lamina e das guarnicoes; tema = enfeite das armas de chefe
MB weaponMesh(const WLook& w); // punho na origem, lamina para +y
void temaCores(WLook& w); void temaEnfeita(MB& m, const WLook& w); // armas de chefe (art_chefe.cpp)
struct AnimIn { float tensa = 0; float t = 0, walk = 0, spd = 0, atk = -1, hurt = 0, roll = -1, cast = 0, swim = 0, air = 0, sit = 0, dead = 0, block = 0, aimPitch = 0, phase = 0; int akind = 0, combo = 0, wtype = -1; bool rideLantern = false; float work = -1; int emote = 0; float spawn = 1; bool two = false;
    float vf = 1, vl = 0, lean = 0, acc = 0, sq = 0, prep = 0, vy = 0, guarda = 0, monta = 0, larga = .4f; int jeito = 0; float chao = 0, estica = 0, olha = 0;
    float bainha = 0, usa = -1, usaL = 0, capF = 0, capL = 0; int usaT = 0, carga = 0, rolaL = 0; }; // bainha: 0 na mao, 1 guardada nas costas; usa = gesto de usar (0 a 1) do tipo usaT; carga: 1 coisa pequena na mao, 2 carrega com os dois bracos; capF/capL = balanco da capa; rolaL = lado do ombro que rola // vf/vl = para onde anda em relacao ao rosto; lean/acc = inclinacao na curva e na arrancada; sq = mola do corpo; prep = encolhe antes do salto; vy = subindo 1, caindo -1; guarda = postura de luta; monta = sentado na sela, larga = quanto as pernas abrem
HPose humanoidPose(const AnimIn& a); // pose completa a partir do estado
M4 coldre(int t, const M4* b, bool par = false); bool guardaT(int t); // lugar da peca guardada (costas ou cintura); quais se guardam
enum Usa { US_BEBE = 1, US_COME, US_JOGA, US_PEGA, US_ERGUE, US_ABRE, US_PLANTA, US_POE }; // gestos de usar
enum Jeito { J_NORMAL, J_MORTO, J_OSSO, J_PEDRA, J_GOBLIN, J_MANTO, J_PLACA, J_COGU, J_VELHO, J_CRIANCA }; // jeito de andar de cada corpo
void pisada(float u, float d, float& z, float& y); void dobra(float L, float h, float z, float y, float s, float& a, float& b); HPose misturaPose(const HPose& a, const HPose& b, float t); float passadaHum(float spd); float ritmoHum(int jeito, float spd); inline int lado(int combo) { return combo & 1 ? 1 : -1; } // golpe de lado: 1 sai da direita para a esquerda (o primeiro de cada sequencia) // radianos do ciclo por casa andada

// ---------- criaturas ----------
enum Rig : u8 { RG_HUM = 0, RG_SLIME, RG_QUAD, RG_FLY, RG_SPIDER, RG_GHOST, RG_WORM, RG_EYE, RG_PLANT, RG_MIMIC, RG_JELLY, RG_DRAGON, RG_ELEM, RG_FROG, RG_HEN };
struct CLook { int rig = RG_HUM; Col a = hex(0x7a7a7a), b = hex(0xb0b0b0), c = hex(0xffd040), d = hex(0xe8dcc0); float glow = 0; int var = 0; Look hum; HRig hr; int wtype = -1; WLook w; float size = 1; u32 seed = 1; };
float passada(const CLook& c, float spd); float pernaQuad(int var); void corpoQuad(int var, float& R, float& L, float& s); int jeitoDe(const CLook& c); // radianos do ciclo por casa andada, no tamanho 1
MB creatureMesh(const CLook& c); int creatureBones(const CLook& c, const AnimIn& a, V3 pos, float yaw, float scale, M4* out);
enum QuadV { QV_WOLF, QV_BOAR, QV_DEER, QV_BEAR, QV_BUNNY, QV_FOX, QV_CAT, QV_DOG, QV_HYENA, QV_SHEEP, QV_COW, QV_PIG, QV_RAT, QV_LIZARD, QV_GOAT, QV_HORSE, QV_BADGER }; enum FlyV { FV_BAT, FV_CROW, FV_MOTH, FV_IMP, FV_BEE, FV_OWL, FV_VULT, FV_DRAKE, FV_BUTTER, FV_GARG, FV_RAINHA, FV_HARPIA, FV_LIBEL }; enum SpiV { SV_SPIDER, SV_SCORP, SV_CRAB, SV_BEETLE, SV_CRYSTAL }; enum GhoV { GV_WRAITH, GV_WISP, GV_LANTERN, GV_BANSHEE, GV_ASTRAL }; enum WorV { WV_SAND, WV_SNAKE, WV_LEECH, WV_BONE, WV_ROOT, WV_EEL };
