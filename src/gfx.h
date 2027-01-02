// Renderizador 3D pixel art: baixa resolucao, luz adiada, contornos, agua com reflexo
#pragma once
#include "core.h"
#include "mesh.h"

#pragma pack(push, 1)
struct TVtx { float x, y, z; i8 nx, ny, nz; u8 kind; u8 mat, mat2, dark, var; float u, v; i16 cx, cz; };
struct GrassInst { float x, y, z; u8 idx, w, h, phase; u8 r, g, b, mode; };          // mode: 1 = mistura c/ cor do chao, 2 = emissivo
struct WVtx { float x, y, z; float fx, fz; u8 kind, side, shore, pad; };              // agua; fx,fz = correnteza
struct Inst { float x, y, z, yaw; float sxz, sy, shake, flash; u8 r, g, b, fade; u8 em, glow, freeze, pad; };
struct PInst { float x, y, z, size; u8 r, g, b, a; u8 type, lit, add, rot; float sx, sy; };
struct FVtx { float x, y, z, r, g, b, a; };
#pragma pack(pop)

enum TKind : u8 { TK_TOP = 0, TK_SIDE = 1, TK_WTOP = 2, TK_WSIDE = 3 };
enum PType : u8 { PT_SQ = 0, PT_GLOW = 1, PT_RING = 2, PT_LEAF = 3, PT_STAR = 4, PT_PUFF = 5, PT_STREAK = 6, PT_CARD = 7, PT_HEART = 8, PT_PETAL = 9, PT_FLAKE = 10, PT_RUNE = 11, PT_FEATHER = 12, PT_BUBBLE = 13, PT_FOLHA = 14, PT_BEE = 15 }; // PT_RUNE | n << 4 = runa n (0..15)

struct ChunkMesh {
    u32 vaoT = 0, vboT = 0, vaoG = 0, vboG = 0, vaoW = 0, vboW = 0; int nT = 0, nG = 0, nW = 0; bool ready = false;
    V3 mn, mx;
};
struct Light { V3 pos, col; float rad; bool shadow; };

struct Env {
    V3 sunDir = norm(V3(-0.55f, 0.75f, 0.45f)), sunCol{ 1.1f, 1.0f, 0.85f }, ambSky{ .42f, .48f, .6f }, ambGround{ .3f, .28f, .26f };
    float shadow = 1, cloud = 0.5f; V3 fogCol{ .5f, .55f, .6f }; float fog = 0, fogH = 1.0f;
    float windX = 1, windZ = 0.35f, windAmp = 1; float night = 0, wet = 0, snow = 0, rain = 0;
    V3 sky{ .55f, .7f, .85f }, waterDeep{ .08f, .2f, .28f }; V3 tintLow{ .96f, .97f, 1.06f }, tintHigh{ 1.04f, 1.0f, .94f };
    float sat = 1, contrast = 1.05f, exposure = 1, vignette = .35f, bloom = .8f; float warp = 0, hurt = 0, flash = 0; V3 flashCol{ 1,1,1 }; float fade = 0; float cave = 0; float desat = 0; float passo = 1; // passo: quanto a profundidade precisa saltar para virar contorno (cenas ampliadas usam mais)
};

namespace gfx {
    struct MeshInfo { u32 first = 0, count = 0; V3 mn, mx; bool shadow = true, quadrado = false; /* quadrado: enche os cantos da caixa (casa, muro), ao contrario de copa de arvore */ };
    struct Stats { int draws, tris, insts, lights, parts; double cpuMs; };
    extern Env env; extern Stats stats;
    extern int W, H, px, winW, winH; extern float bright; extern int quality; // 0 baixo, 1 medio, 2 alto
    extern float time; extern V3 R, F, UP; extern float yaw; extern V3 camTarget; extern float dofAmount;

    bool init(); void setWindow(int w, int h, int pixel, float menor = 0); extern float ps, pm; /* ps: pontos de tela por ponto do desenho agora (a camera pode se afastar aos poucos ate pm, a escala em que o quadro foi feito) */
    int addMesh(const vector<Vtx>& v, bool shadow = true); const MeshInfo& info(int id); const Vtx* malha(int id, u32& n); int meshCount(); int dynMesh(int id, const vector<Vtx>& v, int cap); // modelo que muda de forma sem crescer a memoria: id -1 reserva cap vertices
    void setMaterialTex(int size, int layers, const vector<u8>& rgba);   // detalhes p/ props
    void setTileTex(int w, int h, int layers, const vector<u8>& rgba);   // chao/paredes
    void setCardTex(int size, const vector<u8>& rgba);                   // folhas/gramas
    void setCells(const vector<u8>& rgba128);                            // 128x128 toroidal
    void setRanks(const vector<float>& r);

    void begin(V3 target, float yawAng, float dt);
    void inst(int mesh, V3 p, float yaw = 0, float s = 1, Col tint = Col(), float sy = -1, float shake = 0, float flash = 0, float fade = 1, float em = 0);
    void instRaw(int mesh, const Inst& i);
    void model(int mesh, const M4* bones, int n, Col tint = Col(), float flash = 0, float fade = 1, float em = 0, float freeze = 0, bool ghost = false);
    void chunk(ChunkMesh* c); void uploadChunk(ChunkMesh& c, const vector<TVtx>& t, const vector<GrassInst>& g, const vector<WVtx>& w); void freeChunk(ChunkMesh& c);
    void light(V3 p, V3 col, float rad, bool shadow = true);
    void part(const PInst& p); void part(V3 p, float sizePx, Col c, PType t = PT_SQ, bool add = false, bool lit = false, float rot = 0);
    void fxTri(V3 a, V3 b, V3 c, V3 ca, V3 cb, V3 cc, float aa = 0, float ab = 0, float ac = 0); // alpha 0 = aditivo
    void fxQuad(V3 a, V3 b, V3 c, V3 d, V3 ca, V3 cb, V3 cc, V3 cd, float al = 0);
    void shadowBlob(V3 p, float r, float k = .5f);
    void setPusher(int i, V3 p, float r); void clearPushers();
    void setCut(V3 p, float radiusPx, float terr = 1); // terr: quanto do recorte vale para o terreno (0 = nada)
    float covered(V3 p);                               // 0..1: quanto os objetos ja desenhados neste quadro escondem quem esta em p
    extern bool skip; void finish(); void render(); // desenha tudo na janela (framebuffer 0)

    V2 toScreen(V3 p); void unproject(float mx, float my, V3& origin, V3& dir); V3 snap(V3 p); // dir aponta p/ longe da camera
    bool visible(V3 p, float margin); void bakeIcon(int mesh, const M4& m, int size, vector<u8>& out, Col tint = Col()); // RGBA
    void bakeVerts(const vector<Vtx>& v, const M4& m, int size, vector<u8>& out, Col tint = Col()); void meshBounds(int mesh, const M4& m, V3& mn, V3& mx);
    bool shot(const string& file); // captura da janela
}
