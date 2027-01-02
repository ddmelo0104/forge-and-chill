#include "pele.h"
#include "mapa.h"
#include "gfx.h"
#include "shaders.h"
#include "raylib.h"
#include "external/glad.h"

namespace gfx {
Env env; Stats stats; float bright = .5f; int W = 640, H = 360, px = 3, winW = 1280, winH = 720, quality = 2; float ps = 3, pm = 3; float time = 0; V3 R(1, 0, 0), F(0, 0, 1), UP; float yaw = 0; V3 camTarget; float dofAmount = 0;

struct Prog { GLuint id = 0; std::unordered_map<string, GLint> loc; GLint u(const char* n) { auto it = loc.find(n); if (it != loc.end()) return it->second; GLint l = glGetUniformLocation(id, n); loc[n] = l; return l; } };
static Prog pProp, pPropS, pSkin, pSkinS, pTerr, pTerrS, pGrass, pSun, pLight, pBlob, pRes, pWater, pPart, pFx, pBloom, pFinal, pIcon;
static GLuint vaoPool, vboPool, vaoSkin, vaoEmpty, vboQuad, vaoPart, vboPart, vaoFx, vboFx, vboInst;
static GLuint fboG, tG0, tG1, tDepth, fboL, tLight, fboS, tSh, fboA, tA, fboB, tB, fboBl[3][2], tBl[3][2]; static int shSize = 0, bw[3], bh[3];
static GLuint texMat, texTile, texCard, texCell; static float ranks[176];
static vector<Vtx> pool; static size_t gpuPool = 0, gpuCap = 0; static vector<MeshInfo> meshes;
static vector<vector<Inst>> ibm; static vector<int> active;
struct SkinDraw { int mesh, n; float b[32 * 12]; V3 tint; float flash, fade, em, freeze; bool ghost; };
static vector<SkinDraw> skins; static vector<ChunkMesh*> chunks; static vector<Light> lights; static vector<PInst> parts; static vector<FVtx> fx; struct Blob { V3 p; float r, k; }; static vector<Blob> blobs;
static V3 pushP[16]; static float pushR[16]; static int nPush = 0; static V3 cutP; static float cutR = 0, cutT = 1; static float ur, vr, subx, suby, blx, bly, s0c; static M4 VP, LVP; static V3 Lr, Lu;

static GLuint sh(GLenum t, const string& src) {
    GLuint s = glCreateShader(t); const char* p = src.c_str(); glShaderSource(s, 1, &p, nullptr); glCompileShader(s); GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char b[4096]; glGetShaderInfoLog(s, sizeof b, nullptr, b); logf("SHADER ERRO:\n%s\n%s", b, src.substr(0, 200).c_str()); int ln = 1; string l; for (char ch : src) { if (ch == '\n') { fprintf(stderr, "%d: %s\n", ln++, l.c_str()); l.clear(); } else l += ch; } }
    return s;
}
static bool prog(Prog& p, const char* vs, const char* fs, const char* defs = "") {
    string c = GL_COMMON; size_t nl = c.find('\n') + 1; string head = c.substr(0, nl) + defs + c.substr(nl);
    GLuint a = sh(GL_VERTEX_SHADER, head + vs), b = sh(GL_FRAGMENT_SHADER, head + fs); p.id = glCreateProgram(); glAttachShader(p.id, a); glAttachShader(p.id, b); glLinkProgram(p.id); GLint ok; glGetProgramiv(p.id, GL_LINK_STATUS, &ok);
    if (!ok) { char l[4096]; glGetProgramInfoLog(p.id, sizeof l, nullptr, l); logf("LINK ERRO: %s", l); return false; }
    glDeleteShader(a); glDeleteShader(b); return true;
}
static GLuint tex2(GLenum ifmt, int w, int h, GLenum fm, GLenum ty, GLenum filt, const void* d = nullptr) {
    GLuint t; glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D, t); glTexImage2D(GL_TEXTURE_2D, 0, ifmt, w, h, 0, fm, ty, d);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filt); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); return t;
}
static GLuint fbo(std::initializer_list<GLuint> cols, GLuint depth) {
    GLuint f; glGenFramebuffers(1, &f); glBindFramebuffer(GL_FRAMEBUFFER, f); int i = 0; GLenum db[4]; for (GLuint c : cols) { glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, c, 0); db[i] = GL_COLOR_ATTACHMENT0 + i; i++; }
    if (depth) glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth, 0); if (i) glDrawBuffers(i, db); else { glDrawBuffer(GL_NONE); glReadBuffer(GL_NONE); }
    GLenum st = glCheckFramebufferStatus(GL_FRAMEBUFFER); if (st != GL_FRAMEBUFFER_COMPLETE) logf("FBO incompleto 0x%x", st); return f;
}
// fboAlb e fboBC sao so de cor (para ler a profundidade enquanto se pinta); nascem e morrem com os alvos, pois o numero de uma textura apagada volta a ser usado
static GLuint fboAlb = 0, fboBC = 0;
static void freeTargets() { GLuint t[] = { tG0, tG1, tDepth, tLight, tA, tB, tBl[0][0], tBl[0][1], tBl[1][0], tBl[1][1], tBl[2][0], tBl[2][1] }; glDeleteTextures(12, t); GLuint f[] = { fboG, fboL, fboA, fboB, fboAlb, fboBC, fboBl[0][0], fboBl[0][1], fboBl[1][0], fboBl[1][1], fboBl[2][0], fboBl[2][1] }; glDeleteFramebuffers(12, f); }
static bool haveTargets = false;
static void makeShadow(int s) { if (shSize == s) return; if (shSize) { glDeleteTextures(1, &tSh); glDeleteFramebuffers(1, &fboS); } shSize = s; tSh = tex2(GL_DEPTH_COMPONENT24, s, s, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL); fboS = fbo({}, tSh); }
void setWindow(int w, int h, int pixel, float menor) {
    winW = std::max(w, 64); winH = std::max(h, 64); px = std::max(1, pixel); ps = (float)px; pm = menor > 0 ? std::min(menor, ps) : ps; int nw = (int)std::ceil(winW / pm) + 2, nh = (int)std::ceil(winH / pm) + 2; nw += nw & 1; nh += nh & 1; if (haveTargets && nw == W && nh == H) return; if (haveTargets) freeTargets(); haveTargets = true; W = nw; H = nh;
    tG0 = tex2(GL_RGBA8, W, H, GL_RGBA, GL_UNSIGNED_BYTE, GL_NEAREST); tG1 = tex2(GL_RGBA8, W, H, GL_RGBA, GL_UNSIGNED_BYTE, GL_NEAREST); tDepth = tex2(GL_DEPTH_COMPONENT24, W, H, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, GL_NEAREST); fboG = fbo({ tG0, tG1 }, tDepth);
    tLight = tex2(GL_RGBA16F, W, H, GL_RGBA, GL_HALF_FLOAT, GL_NEAREST); fboL = fbo({ tLight }, 0); tA = tex2(GL_RGBA16F, W, H, GL_RGBA, GL_HALF_FLOAT, GL_NEAREST); fboA = fbo({ tA }, 0); tB = tex2(GL_RGBA16F, W, H, GL_RGBA, GL_HALF_FLOAT, GL_LINEAR); fboB = fbo({ tB }, tDepth); fboAlb = fbo({ tG0 }, 0); fboBC = fbo({ tB }, 0);
    int w2 = W, h2 = H; for (int i = 0; i < 3; i++) { w2 = std::max(2, w2 / 2); h2 = std::max(2, h2 / 2); bw[i] = w2; bh[i] = h2; for (int k = 0; k < 2; k++) { tBl[i][k] = tex2(GL_RGBA16F, w2, h2, GL_RGBA, GL_HALF_FLOAT, GL_LINEAR); fboBl[i][k] = fbo({ tBl[i][k] }, 0); } }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
static void poolAttribs() {
    glBindBuffer(GL_ARRAY_BUFFER, vboPool); GLsizei st = sizeof(Vtx); auto O = [](size_t o) { return (void*)o; };
    glEnableVertexAttribArray(0); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, st, O(0)); glEnableVertexAttribArray(1); glVertexAttribPointer(1, 3, GL_BYTE, GL_TRUE, st, O(12)); glEnableVertexAttribArray(2); glVertexAttribIPointer(2, 1, GL_UNSIGNED_BYTE, st, O(15));
    glEnableVertexAttribArray(3); glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_TRUE, st, O(16)); glEnableVertexAttribArray(4); glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, st, O(20)); glEnableVertexAttribArray(5); glVertexAttribPointer(5, 2, GL_BYTE, GL_FALSE, st, O(28)); glEnableVertexAttribArray(6); glVertexAttribIPointer(6, 2, GL_UNSIGNED_BYTE, st, O(30));
}
bool init() {
    const char* S = "#define SKIN\n"; const char* D = "#define SHADOWPASS\n"; const char* SD = "#define SKIN\n#define SHADOWPASS\n"; bool ok = true;
    ok &= prog(pProp, VS_PROP, FS_PROP); ok &= prog(pPropS, VS_PROP, FS_PROP, D); ok &= prog(pSkin, VS_PROP, FS_PROP, S); ok &= prog(pSkinS, VS_PROP, FS_PROP, SD); ok &= prog(pTerr, VS_TERR, FS_TERR); ok &= prog(pTerrS, VS_TERR, FS_TERR, D);
    ok &= prog(pGrass, VS_GRASS, FS_GRASS); ok &= prog(pSun, VS_FULL, FS_SUN); ok &= prog(pLight, VS_LIGHT, FS_LIGHT); ok &= prog(pBlob, VS_LIGHT, FS_BLOB); ok &= prog(pRes, VS_FULL, FS_RESOLVE); ok &= prog(pWater, VS_WATER, FS_WATER); ok &= prog(pPart, VS_PART, FS_PART); ok &= prog(pFx, VS_FX, FS_FX);
    ok &= prog(pBloom, VS_FULL, FS_BLOOM); ok &= prog(pFinal, VS_FULL, FS_FINAL); ok &= prog(pIcon, VS_ICON, FS_ICON);
    glGenBuffers(1, &vboPool); glGenBuffers(1, &vboInst); glGenBuffers(1, &vboQuad); glGenBuffers(1, &vboPart); glGenBuffers(1, &vboFx); glGenVertexArrays(1, &vaoPool); glGenVertexArrays(1, &vaoSkin); glGenVertexArrays(1, &vaoEmpty); glGenVertexArrays(1, &vaoPart); glGenVertexArrays(1, &vaoFx);
    glBindVertexArray(vaoPool); poolAttribs(); for (int i = 7; i <= 10; i++) { glEnableVertexAttribArray(i); glVertexAttribDivisor(i, 1); } glBindVertexArray(vaoSkin); poolAttribs();
    float q[8] = { 0,0, 1,0, 0,1, 1,1 }; glBindBuffer(GL_ARRAY_BUFFER, vboQuad); glBufferData(GL_ARRAY_BUFFER, sizeof q, q, GL_STATIC_DRAW);
    glBindVertexArray(vaoPart); glBindBuffer(GL_ARRAY_BUFFER, vboQuad); glEnableVertexAttribArray(0); glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, 0); glBindBuffer(GL_ARRAY_BUFFER, vboPart); GLsizei st = sizeof(PInst);
    glEnableVertexAttribArray(1); glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, st, (void*)0); glEnableVertexAttribArray(2); glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, st, (void*)16); glEnableVertexAttribArray(3); glVertexAttribIPointer(3, 4, GL_UNSIGNED_BYTE, st, (void*)20); glEnableVertexAttribArray(4); glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, st, (void*)24); for (int i = 1; i <= 4; i++) glVertexAttribDivisor(i, 1);
    glBindVertexArray(vaoFx); glBindBuffer(GL_ARRAY_BUFFER, vboFx); glEnableVertexAttribArray(0); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(FVtx), (void*)0); glEnableVertexAttribArray(1); glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(FVtx), (void*)12); glBindVertexArray(0);
    texCell = tex2(GL_RGBA8, 128, 128, GL_RGBA, GL_UNSIGNED_BYTE, GL_NEAREST); makeShadow(2048); for (float& r : ranks) r = 0; logf("GL: %s | %s", (const char*)glGetString(GL_RENDERER), (const char*)glGetString(GL_VERSION)); return ok;
}
int addMesh(const vector<Vtx>& v, bool shadow) { MeshInfo m; m.first = (u32)pool.size(); m.count = (u32)v.size(); m.shadow = shadow; MB t; t.v = v; t.bounds(m.mn, m.mx); if (m.mx.y - m.mn.y > 1.6f) { const V3 c = (m.mn + m.mx) * .5f, h = (m.mx - m.mn) * .5f; int q = 0; for (auto& a : v) if (a.y > m.mn.y + h.y * .6f) { const float x = (a.x - c.x) / std::max(.01f, h.x), z = (a.z - c.z) / std::max(.01f, h.z); if (std::fabs(x) > .82f && std::fabs(z) > .82f) q |= 1 << ((x > 0) + 2 * (z > 0)); } m.quadrado = q == 15; } pool.insert(pool.end(), v.begin(), v.end()); meshes.push_back(m); ibm.emplace_back(); return (int)meshes.size() - 1; }
int dynMesh(int id, const vector<Vtx>& v, int cap) { if (id < 0) { id = addMesh(vector<Vtx>(cap)); } MeshInfo& m = meshes[id]; const size_t n = std::min(v.size(), (size_t)cap); m.count = (u32)n; MB t; t.v = v; t.bounds(m.mn, m.mx); std::copy(v.begin(), v.begin() + n, pool.begin() + m.first); if (gpuPool > m.first) { glBindBuffer(GL_ARRAY_BUFFER, vboPool); glBufferSubData(GL_ARRAY_BUFFER, m.first * sizeof(Vtx), std::min((size_t)(gpuPool - m.first), n) * sizeof(Vtx), v.data()); } return id; }
const Vtx* malha(int id, u32& n) { n = 0; if (id < 0 || id >= (int)meshes.size()) return nullptr; n = meshes[id].count; return pool.data() + meshes[id].first; }
const MeshInfo& info(int id) { static MeshInfo z; return id >= 0 && id < (int)meshes.size() ? meshes[id] : z; } int meshCount() { return (int)meshes.size(); }
static void texArr(GLuint& t, int w, int h, int n, const vector<u8>& d) { if (!t) glGenTextures(1, &t); glBindTexture(GL_TEXTURE_2D_ARRAY, t); glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, w, h, n, 0, GL_RGBA, GL_UNSIGNED_BYTE, d.data()); glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST); glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT); glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT); }
void setMaterialTex(int s, int n, const vector<u8>& d) { texArr(texMat, s, s, n, d); } void setTileTex(int w, int h, int n, const vector<u8>& d) { texArr(texTile, w, h, n, d); }
void setCardTex(int s, const vector<u8>& d) { if (texCard) glDeleteTextures(1, &texCard); texCard = tex2(GL_RGBA8, s, s, GL_RGBA, GL_UNSIGNED_BYTE, GL_NEAREST, d.data()); }
void setCells(const vector<u8>& d) { glBindTexture(GL_TEXTURE_2D, texCell); glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 128, 128, GL_RGBA, GL_UNSIGNED_BYTE, d.data()); }
void setRanks(const vector<float>& r) { for (size_t i = 0; i < r.size() && i < 176; i++) ranks[i] = r[i]; }

void begin(V3 target, float y, float dt) {
    time += dt; if (time > 3600.f) time -= 3600.f; yaw = y; camTarget = target; R = V3(std::cos(y), 0, -std::sin(y)); F = V3(std::sin(y), 0, std::cos(y)); UP = V3(-F.x, 1, -F.z) * (16.f / 24.f);
    float u = 16 * dot(target, R), v = 12 * (dot(target, F) - target.y); ur = std::floor(u); vr = std::floor(v); subx = u - ur; suby = v - vr; blx = (W - winW / ps) / 2 + subx; bly = (H - winH / ps) / 2 + suby; s0c = dot(target, F) + target.y;
    M4 m = M4::id(); m.m[0] = 32.f / W * R.x; m.m[4] = 0; m.m[8] = 32.f / W * R.z; m.m[12] = -2.f * ur / W; m.m[1] = -24.f / H * F.x; m.m[5] = 24.f / H; m.m[9] = -24.f / H * F.z; m.m[13] = 2.f * vr / H; const float Z = 128; m.m[2] = -F.x / Z; m.m[6] = -1 / Z; m.m[10] = -F.z / Z; m.m[14] = s0c / Z; VP = m;
    for (int i : active) ibm[i].clear(); active.clear(); skins.clear(); chunks.clear(); lights.clear(); parts.clear(); fx.clear(); blobs.clear(); cutR = 0;
}
void instRaw(int mesh, const Inst& i) { if (mesh < 0 || mesh >= (int)ibm.size()) return; if (ibm[mesh].empty()) active.push_back(mesh); ibm[mesh].push_back(i); Inst& q = ibm[mesh].back(); const MeshInfo& k = meshes[mesh]; const float h = k.mx.y * q.sy, w = (k.mx.x - k.mn.x) * q.sxz; q.pad = h < 1.35f && w < 2.2f ? 255 : w < 5.6f ? (u8)clampf(h * 12.f, 1, 250) : 0; } // pad: 255 = baixo; senao .6 da altura em 1/20 (a abertura em volta do heroi trata o objeto inteiro); 0 = casa e arvore gigante, ponto a ponto
void inst(int mesh, V3 p, float yw, float s, Col t, float sy, float shake, float flash, float fade, float em) { Inst i; i.x = p.x; i.y = p.y; i.z = p.z; i.yaw = yw; i.sxz = s; i.sy = sy < 0 ? s : sy; i.shake = shake; i.flash = flash; i.r = t.r; i.g = t.g; i.b = t.b; i.fade = (u8)(clampf(fade) * 255); i.em = (u8)(clampf(em) * 255); i.glow = 0; i.freeze = 0; i.pad = 0; instRaw(mesh, i); }
void model(int mesh, const M4* b, int n, Col t, float flash, float fade, float em, float freeze, bool ghost) { if (mesh < 0) return; skins.emplace_back(); SkinDraw& d = skins.back(); d.mesh = mesh; d.n = std::min(n, 32); for (int i = 0; i < d.n; i++) for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) d.b[i * 12 + r * 4 + c] = b[i].m[c * 4 + r]; d.tint = toV3(t); d.flash = flash; d.fade = fade; d.em = em; d.freeze = freeze; d.ghost = ghost; }
void chunk(ChunkMesh* c) { if (c && c->ready) chunks.push_back(c); }
void uploadChunk(ChunkMesh& c, const vector<TVtx>& t, const vector<GrassInst>& g, const vector<WVtx>& w) {
    if (!c.vaoT) { glGenVertexArrays(1, &c.vaoT); glGenBuffers(1, &c.vboT); glGenVertexArrays(1, &c.vaoG); glGenBuffers(1, &c.vboG); glGenVertexArrays(1, &c.vaoW); glGenBuffers(1, &c.vboW); auto O = [](size_t o) { return (void*)o; }; GLsizei s = sizeof(TVtx);
        glBindVertexArray(c.vaoT); glBindBuffer(GL_ARRAY_BUFFER, c.vboT); for (int i = 0; i < 6; i++) glEnableVertexAttribArray(i); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, s, O(0)); glVertexAttribPointer(1, 3, GL_BYTE, GL_TRUE, s, O(12)); glVertexAttribIPointer(2, 1, GL_UNSIGNED_BYTE, s, O(15)); glVertexAttribIPointer(3, 4, GL_UNSIGNED_BYTE, s, O(16)); glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, s, O(20)); glVertexAttribIPointer(5, 2, GL_SHORT, s, O(28));
        glBindVertexArray(c.vaoG); glBindBuffer(GL_ARRAY_BUFFER, vboQuad); glEnableVertexAttribArray(0); glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, 0); s = sizeof(GrassInst); glBindBuffer(GL_ARRAY_BUFFER, c.vboG); for (int i = 1; i < 4; i++) { glEnableVertexAttribArray(i); glVertexAttribDivisor(i, 1); } glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, s, O(0)); glVertexAttribIPointer(2, 4, GL_UNSIGNED_BYTE, s, O(12)); glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_TRUE, s, O(16));
        glBindVertexArray(c.vaoW); s = sizeof(WVtx); glBindBuffer(GL_ARRAY_BUFFER, c.vboW); for (int i = 0; i < 3; i++) glEnableVertexAttribArray(i); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, s, O(0)); glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, s, O(12)); glVertexAttribIPointer(2, 4, GL_UNSIGNED_BYTE, s, O(20)); glBindVertexArray(0); }
    auto up = [](GLuint b, size_t n, const void* d) { glBindBuffer(GL_ARRAY_BUFFER, b); glBufferData(GL_ARRAY_BUFFER, std::max<size_t>(n, 4), n ? d : nullptr, GL_STATIC_DRAW); };
    up(c.vboT, t.size() * sizeof(TVtx), t.data()); up(c.vboG, g.size() * sizeof(GrassInst), g.data()); up(c.vboW, w.size() * sizeof(WVtx), w.data()); c.nT = (int)t.size(); c.nG = (int)g.size(); c.nW = (int)w.size(); c.ready = true;
}
void freeChunk(ChunkMesh& c) { if (c.vaoT) { GLuint a[] = { c.vaoT, c.vaoG, c.vaoW }, b[] = { c.vboT, c.vboG, c.vboW }; glDeleteVertexArrays(3, a); glDeleteBuffers(3, b); } c = ChunkMesh(); }
void light(V3 p, V3 c, float r, bool s) { if (r > .1f) lights.push_back({ p, c, r, s }); }
void part(const PInst& p) { if (parts.size() < 12000) parts.push_back(p); }
void part(V3 p, float s, Col c, PType t, bool add, bool lit, float rot) { PInst i; i.x = p.x; i.y = p.y; i.z = p.z; i.size = s; i.r = c.r; i.g = c.g; i.b = c.b; i.a = c.a; i.type = t; i.lit = lit; i.add = add ? 64 : 0; i.rot = (u8)((int)(rot / TAU * 256) & 255); i.sx = i.sy = 1; part(i); }
void fxTri(V3 a, V3 b, V3 c, V3 ca, V3 cb, V3 cc, float aa, float ab, float ac) { if (fx.size() > 60000) return; fx.push_back({ a.x,a.y,a.z,ca.x,ca.y,ca.z,aa }); fx.push_back({ b.x,b.y,b.z,cb.x,cb.y,cb.z,ab }); fx.push_back({ c.x,c.y,c.z,cc.x,cc.y,cc.z,ac }); }
void fxQuad(V3 a, V3 b, V3 c, V3 d, V3 ca, V3 cb, V3 cc, V3 cd, float al) { fxTri(a, b, c, ca, cb, cc, al, al, al); fxTri(a, c, d, ca, cc, cd, al, al, al); }
void shadowBlob(V3 p, float r, float k) { blobs.push_back({ p, r, k }); }
void setPusher(int, V3 p, float r) { if (nPush < 16) { pushP[nPush] = p; pushR[nPush++] = r; } } void clearPushers() { nPush = 0; }
void setCut(V3 p, float r, float terr) { cutP = p; cutR = r; cutT = terr; }
float covered(V3 p) { // caixa de cada objeto na tela contra o corpo do heroi (12 x 26 px)
    float X = 16 * dot(p, R), Y = 12 * (dot(p, F) - p.y), S = dot(p, F) + p.y, best = 0;
    for (int m : active) { const MeshInfo& I = meshes[m]; if (I.mx.y < .9f) continue; for (auto& i : ibm[m]) { float dx = i.x - p.x, dz = i.z - p.z; if (dx * dx + dz * dz > 144) continue; float top = i.y + I.mx.y * i.sy; if (top < p.y + .8f) continue; float c = std::cos(i.yaw), s = std::sin(i.yaw), hx = (I.mx.x - I.mn.x) * .5f * i.sxz, hz = (I.mx.z - I.mn.z) * .5f * i.sxz, ox = (I.mx.x + I.mn.x) * .5f * i.sxz, oz = (I.mx.z + I.mn.z) * .5f * i.sxz; V3 q(i.x + c * ox + s * oz, i.y, i.z - s * ox + c * oz), ax(c, 0, -s), az(s, 0, c); float eR = std::fabs(dot(ax, R)) * hx + std::fabs(dot(az, R)) * hz, eF = std::fabs(dot(ax, F)) * hx + std::fabs(dot(az, F)) * hz; if (dot(q, F) + eF * .6f + top <= S + 1.1f || dot(q, F) + eF * .5f < dot(p, F)) continue;
        const float cheio = I.quadrado ? 1.f : .86f; float x0 = 16 * (dot(q, R) - eR * cheio), x1 = 16 * (dot(q, R) + eR * cheio), y0 = 12 * (dot(q, F) - eF * .7f - top), y1 = 12 * (dot(q, F) + eF - i.y); float ox2 = std::min(x1, X + 6) - std::max(x0, X - 6), oy2 = std::min(y1, Y) - std::max(y0, Y - 26); if (ox2 <= 0 || oy2 <= 0) continue; best = std::max(best, ox2 / 12 * oy2 / 26); } }
    return best;
}
V2 toScreen(V3 p) { float x = 16 * dot(p, R) - ur + W / 2.f, y = 12 * (dot(p, F) - p.y) - vr + H / 2.f; return { (x - blx) * ps, (y - bly) * ps }; }
void unproject(float mx, float my, V3& o, V3& d) { float x = mx / ps + blx, y = my / ps + bly, rr = (x - W / 2.f + ur) / 16, q = (y - H / 2.f + vr) / 12, s = s0c + 40; o = R * rr + F * ((s + q) / 2) + V3(0, (s - q) / 2, 0); d = (F + V3(0, 1, 0)) * -0.5f; }
V3 snap(V3 p) { float a = 16 * dot(p, R), q = 12 * (dot(p, F) - p.y); return p + R * ((std::round(a) - a) / 16) + F * ((std::round(q) - q) / 12); }
bool visible(V3 p, float m) { float x = 16 * dot(p, R) - ur + W / 2.f, y = 12 * (dot(p, F) - p.y) - vr + H / 2.f; return x > -m * 16 && x < W + m * 16 && y > -m * 17 && y < H + m * 17; }

static void common(Prog& p, const M4& vp, V3 r, V3 up) { glUseProgram(p.id); glUniformMatrix4fv(p.u("uVP"), 1, GL_FALSE, vp.m); glUniform1f(p.u("uTime"), time); glUniform3f(p.u("uR"), r.x, r.y, r.z); glUniform3f(p.u("uF"), F.x, F.y, F.z); glUniform3f(p.u("uUp"), up.x, up.y, up.z); glUniform4f(p.u("uCam"), ur, vr, (float)W, (float)H); glUniform1f(p.u("uS0"), s0c); }
static void bind(Prog& p, const char* n, int unit, GLenum tgt, GLuint t) { glActiveTexture(GL_TEXTURE0 + unit); glBindTexture(tgt, t); glUniform1i(p.u(n), unit); }
static void windU(Prog& p) { V2 w = norm(V2(env.windX, env.windZ)); glUniform4f(p.u("uWind"), w.x, w.y, env.windAmp, 0); }
static void U3(Prog& p, const char* n, V3 v) { glUniform3f(p.u(n), v.x, v.y, v.z); }
static void drawInst(Prog& p, bool shadowPass) {
    glBindVertexArray(vaoPool); glBindBuffer(GL_ARRAY_BUFFER, vboInst); size_t off = 0; GLsizei st = sizeof(Inst);
    for (int m : active) { auto& a = ibm[m]; size_t o = off; off += a.size() * st; if (shadowPass && !meshes[m].shadow) continue; auto O = [&](size_t k) { return (void*)(o + k); };
        glVertexAttribPointer(7, 4, GL_FLOAT, GL_FALSE, st, O(0)); glVertexAttribPointer(8, 4, GL_FLOAT, GL_FALSE, st, O(16)); glVertexAttribPointer(9, 4, GL_UNSIGNED_BYTE, GL_TRUE, st, O(32)); glVertexAttribPointer(10, 4, GL_UNSIGNED_BYTE, GL_TRUE, st, O(36));
        glDrawArraysInstanced(GL_TRIANGLES, meshes[m].first, meshes[m].count, (GLsizei)a.size()); stats.draws++; stats.tris += meshes[m].count / 3 * (int)a.size(); }
    (void)p;
}
static void drawSkins(Prog& p, bool sp) { glBindVertexArray(vaoSkin); for (auto& d : skins) { if (sp && (d.ghost || d.fade < .4f)) continue; glUniform4fv(p.u("uB"), d.n * 3, d.b); glUniform4f(p.u("uTint"), d.tint.x, d.tint.y, d.tint.z, 1); glUniform4f(p.u("uMisc"), d.flash, d.em, d.freeze, d.fade); if (!sp) glUniform1f(p.u("uGhost"), d.ghost ? .62f : 0.f); glDrawArrays(GL_TRIANGLES, meshes[d.mesh].first, meshes[d.mesh].count); stats.draws++; stats.tris += meshes[d.mesh].count / 3; } }
static void full(GLuint f, int w, int h) { glBindFramebuffer(GL_FRAMEBUFFER, f); glViewport(0, 0, w, h); glBindVertexArray(vaoEmpty); glDrawArrays(GL_TRIANGLES, 0, 3); stats.draws++; }

void finish() { glFinish(); }
bool skip = false; void render() { if (skip) return;
    double t0 = nowSec(); stats = Stats(); stats.lights = (int)lights.size(); stats.parts = (int)parts.size(); makeShadow(quality >= 2 ? 2048 : quality == 1 ? 1536 : 1024);
    if (gpuPool < pool.size()) { glBindBuffer(GL_ARRAY_BUFFER, vboPool); if (pool.size() > gpuCap) { gpuCap = pool.size() * 3 / 2 + 100000; glBufferData(GL_ARRAY_BUFFER, gpuCap * sizeof(Vtx), nullptr, GL_STATIC_DRAW); gpuPool = 0; } glBufferSubData(GL_ARRAY_BUFFER, gpuPool * sizeof(Vtx), (pool.size() - gpuPool) * sizeof(Vtx), pool.data() + gpuPool); gpuPool = pool.size(); }
    size_t tot = 0; for (int m : active) tot += ibm[m].size(); stats.insts = (int)tot; static vector<Inst> flat; flat.clear(); flat.reserve(tot); for (int m : active) flat.insert(flat.end(), ibm[m].begin(), ibm[m].end()); glBindBuffer(GL_ARRAY_BUFFER, vboInst); glBufferData(GL_ARRAY_BUFFER, std::max<size_t>(flat.size() * sizeof(Inst), 64), flat.empty() ? nullptr : flat.data(), GL_STREAM_DRAW);
    glDisable(GL_CULL_FACE); glDisable(GL_SCISSOR_TEST); glDisable(GL_STENCIL_TEST); glDepthFunc(GL_LESS); glColorMask(1, 1, 1, 1); glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    float yq = std::floor(yaw / (PIF / 4) + .0001f); V2 b0(-std::sin(yq * PIF / 4), -std::cos(yq * PIF / 4)), b1(-std::sin((yq + 1) * PIF / 4), -std::cos((yq + 1) * PIF / 4)); float bt = yaw / (PIF / 4) - yq; if (bt < .002f) bt = 0;
    auto sq = [](V2 v) { float m = std::max(std::fabs(v.x), std::fabs(v.y)); return v * (1 / m); }; b0 = sq(b0); b1 = sq(b1);
    auto terrU = [&](Prog& p) { bind(p, "uCells", 0, GL_TEXTURE_2D, texCell); bind(p, "uTiles", 1, GL_TEXTURE_2D_ARRAY, texTile); glUniform2f(p.u("uBack0"), b0.x, b0.y); glUniform2f(p.u("uBack1"), b1.x, b1.y); glUniform1f(p.u("uBackT"), bt); };
    auto drawTerr = [&]() { for (auto* c : chunks) if (c->nT) { glBindVertexArray(c->vaoT); glDrawArrays(GL_TRIANGLES, 0, c->nT); stats.draws++; stats.tris += c->nT / 3; } };
    // --- sombras do sol/lua
    bool sun = env.shadow > .01f && dot(env.sunCol, V3(1, 1, 1)) > .02f;
    V3 L = norm(env.sunDir); Lr = norm(cross(V3(0, 1, 0), L)); Lu = cross(L, Lr); float rs = .5f * std::sqrt((W / 16.f) * (W / 16.f) + (H / 12.f) * (H / 12.f)) + 5; float tx = 2 * rs / shSize; float cx = std::floor(dot(camTarget, Lr) / tx) * tx, cy = std::floor(dot(camTarget, Lu) / tx) * tx, cz = dot(camTarget, L);
    M4 m = M4::id(); m.m[0] = Lr.x / rs; m.m[4] = Lr.y / rs; m.m[8] = Lr.z / rs; m.m[12] = -cx / rs; m.m[1] = Lu.x / rs; m.m[5] = Lu.y / rs; m.m[9] = Lu.z / rs; m.m[13] = -cy / rs; const float zr = 90; m.m[2] = -L.x / zr; m.m[6] = -L.y / zr; m.m[10] = -L.z / zr; m.m[14] = cz / zr; LVP = m;
    if (sun) {
        glBindFramebuffer(GL_FRAMEBUFFER, fboS); glViewport(0, 0, shSize, shSize); glClear(GL_DEPTH_BUFFER_BIT); glEnable(GL_DEPTH_TEST); glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(1.5f, 2.f);
        common(pTerrS, LVP, R, UP); terrU(pTerrS); drawTerr(); common(pPropS, LVP, Lr, Lu); windU(pPropS); bind(pPropS, "uMat", 1, GL_TEXTURE_2D_ARRAY, texMat); bind(pPropS, "uCards", 2, GL_TEXTURE_2D, texCard); drawInst(pPropS, true);
        common(pSkinS, LVP, Lr, Lu); windU(pSkinS); bind(pSkinS, "uMat", 1, GL_TEXTURE_2D_ARRAY, texMat); bind(pSkinS, "uCards", 2, GL_TEXTURE_2D, texCard); drawSkins(pSkinS, true); glDisable(GL_POLYGON_OFFSET_FILL);
    }
    // --- G-buffer
    glBindFramebuffer(GL_FRAMEBUFFER, fboG); glViewport(0, 0, W, H); glEnable(GL_DEPTH_TEST); glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    float ccx = 16 * dot(cutP, R) - ur + W / 2.f, ccy = H - (12 * (dot(cutP, F) - cutP.y - 1.15f) - vr + H / 2.f), ct = dot(cutP, F) + cutP.y; auto cutU = [&](Prog& p, float k = 1) { glUniform4f(p.u("uCut"), ccx, ccy, cutR * k > 3 ? cutR * k : 0, ct); glUniform1f(p.u("uCutY"), cutP.y); };
    common(pTerr, VP, R, UP); terrU(pTerr); cutU(pTerr, cutT); glUniform1fv(pTerr.u("uRank"), 176, ranks); glUniform3fv(pTerr.u("uMasm"), 1, masm2::tintaPele()); glUniform3fv(pTerr.u("uTinta"), 64, mapa::tintas()); glUniform1f(pTerr.u("uSnow"), env.snow); glUniform1f(pTerr.u("uWet"), env.wet); drawTerr();
    float pu[64]; for (int i = 0; i < nPush; i++) { pu[i * 4] = pushP[i].x; pu[i * 4 + 1] = pushP[i].y; pu[i * 4 + 2] = pushP[i].z; pu[i * 4 + 3] = pushR[i]; }
    common(pGrass, VP, R, UP); windU(pGrass); bind(pGrass, "uCards", 2, GL_TEXTURE_2D, texCard); glUniform1f(pGrass.u("uSnow"), env.snow); glUniform1i(pGrass.u("uNPush"), nPush); if (nPush) glUniform4fv(pGrass.u("uPush"), nPush, pu);
    for (auto* c : chunks) if (c->nG) { glBindVertexArray(c->vaoG); glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, c->nG); stats.draws++; stats.tris += c->nG * 2; }
    auto propU = [&](Prog& p) { windU(p); bind(p, "uMat", 1, GL_TEXTURE_2D_ARRAY, texMat); bind(p, "uCards", 2, GL_TEXTURE_2D, texCard); cutU(p); glUniform1f(p.u("uNight"), env.night); glUniform1f(p.u("uGhost"), 0); };
    common(pProp, VP, R, UP); propU(pProp); glUniform1f(pProp.u("uSnow"), env.snow); drawInst(pProp, false); common(pSkin, VP, R, UP); propU(pSkin); glUniform4f(pSkin.u("uCut"), 0, 0, 0, 0); glUniform1f(pSkin.u("uSnow"), 0); drawSkins(pSkin, false);
    glDisable(GL_DEPTH_TEST);
    // --- manchas de sombra (multiplica albedo)
    if (!blobs.empty()) { glEnable(GL_BLEND); glBlendFuncSeparate(GL_DST_COLOR, GL_ZERO, GL_ZERO, GL_ONE); glBindFramebuffer(GL_FRAMEBUFFER, fboAlb); glViewport(0, 0, W, H); common(pBlob, VP, R, UP); bind(pBlob, "uG1", 1, GL_TEXTURE_2D, tG1); bind(pBlob, "uDepth", 2, GL_TEXTURE_2D, tDepth); glBindVertexArray(vaoEmpty);
        for (auto& b : blobs) { float x = (16 * dot(b.p, R) - ur) / (W / 2.f), y = -(12 * (dot(b.p, F) - b.p.y) - vr) / (H / 2.f), dx = b.r * 32 / W, dy = b.r * 24 / H + 14.f / H; if (x + dx < -1 || x - dx > 1 || y + dy < -1 || y - dy > 1) continue; glUniform4f(pBlob.u("uRect"), x - dx, y - dy, x + dx, y + dy); glUniform4f(pBlob.u("uBl"), b.p.x, b.p.y, b.p.z, b.r); glUniform1f(pBlob.u("uBk"), b.k); glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); } glDisable(GL_BLEND); }
    // --- luz
    common(pSun, VP, R, UP); bind(pSun, "uCells", 0, GL_TEXTURE_2D, texCell); bind(pSun, "uG0", 1, GL_TEXTURE_2D, tG0); bind(pSun, "uG1", 2, GL_TEXTURE_2D, tG1); bind(pSun, "uDepth", 3, GL_TEXTURE_2D, tDepth); bind(pSun, "uShadow", 4, GL_TEXTURE_2D, tSh); glUniformMatrix4fv(pSun.u("uLVP"), 1, GL_FALSE, LVP.m); cutU(pSun); U3(pSun, "uSun", L); U3(pSun, "uSunCol", env.sunCol); U3(pSun, "uAmbS", env.ambSky); U3(pSun, "uAmbG", env.ambGround); glUniform1f(pSun.u("uShadowK"), sun ? env.shadow : 0); glUniform1f(pSun.u("uCloud"), env.cloud); glUniform2f(pSun.u("uCloudOff"), -env.windX * time * .012f, -env.windZ * time * .012f); full(fboL, W, H);
    if (!lights.empty()) { std::sort(lights.begin(), lights.end(), [&](const Light& a, const Light& b) { return distXZ(a.pos, camTarget) - a.rad < distXZ(b.pos, camTarget) - b.rad; }); size_t mx = quality >= 2 ? 110 : quality == 1 ? 64 : 36; if (lights.size() > mx) lights.resize(mx);
        glEnable(GL_BLEND); glBlendFunc(GL_ONE, GL_ONE); common(pLight, VP, R, UP); bind(pLight, "uCells", 0, GL_TEXTURE_2D, texCell); bind(pLight, "uG1", 2, GL_TEXTURE_2D, tG1); bind(pLight, "uDepth", 3, GL_TEXTURE_2D, tDepth); glBindVertexArray(vaoEmpty);
        for (auto& l : lights) { float x = (16 * dot(l.pos, R) - ur) / (W / 2.f), y = -(12 * (dot(l.pos, F) - l.pos.y) - vr) / (H / 2.f), dx = l.rad * 32 / W, dy = l.rad * 34 / H; if (x + dx < -1 || x - dx > 1 || y + dy < -1 || y - dy > 1) continue; glUniform4f(pLight.u("uRect"), std::max(-1.f, x - dx), std::max(-1.f, y - dy), std::min(1.f, x + dx), std::min(1.f, y + dy)); U3(pLight, "uLP", l.pos); U3(pLight, "uLC", l.col); glUniform1f(pLight.u("uLR"), l.rad); glUniform1i(pLight.u("uLS"), l.shadow && quality > 0); glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); stats.draws++; } glDisable(GL_BLEND); }
    // --- composicao + contornos
    common(pRes, VP, R, UP); bind(pRes, "uCells", 0, GL_TEXTURE_2D, texCell); glUniform1f(pRes.u("uPasso"), env.passo); bind(pRes, "uG0", 1, GL_TEXTURE_2D, tG0); bind(pRes, "uG1", 2, GL_TEXTURE_2D, tG1); bind(pRes, "uDepth", 3, GL_TEXTURE_2D, tDepth); bind(pRes, "uLight", 4, GL_TEXTURE_2D, tLight); U3(pRes, "uFogC", env.fogCol); glUniform1f(pRes.u("uFog"), env.fog); glUniform1f(pRes.u("uFogH"), env.fogH); glUniform2f(pRes.u("uWindV"), env.windX, env.windZ); U3(pRes, "uSunCol", env.sunCol); U3(pRes, "uAmbS", env.ambSky); full(fboA, W, H);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fboA); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fboB); glBlitFramebuffer(0, 0, W, H, 0, 0, W, H, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    // --- agua (usa fbo so de cor p/ poder ler a profundidade)
        bool anyW = false; for (auto* c : chunks) anyW |= c->nW > 0;
    if (anyW) { glBindFramebuffer(GL_FRAMEBUFFER, fboBC); glViewport(0, 0, W, H); common(pWater, VP, R, UP); bind(pWater, "uScene", 1, GL_TEXTURE_2D, tA); bind(pWater, "uDepth", 2, GL_TEXTURE_2D, tDepth); bind(pWater, "uLight", 3, GL_TEXTURE_2D, tLight); U3(pWater, "uSky", env.sky); U3(pWater, "uDeep", env.waterDeep); U3(pWater, "uSunCol", env.sunCol); U3(pWater, "uAmbS", env.ambSky); U3(pWater, "uSun", L); glUniform1f(pWater.u("uNight"), env.night); glUniform1f(pWater.u("uRain"), env.rain); glUniform2f(pWater.u("uWindV"), env.windX, env.windZ); extern vector<float> ripples; int nr = std::min<int>((int)ripples.size() / 4, 24); glUniform1i(pWater.u("uNRip"), nr); if (nr) glUniform4fv(pWater.u("uRip"), nr, ripples.data());
        for (auto* c : chunks) if (c->nW) { glBindVertexArray(c->vaoW); glDrawArrays(GL_TRIANGLES, 0, c->nW); stats.draws++; } }
    // --- particulas e efeitos
    glBindFramebuffer(GL_FRAMEBUFFER, fboB); glViewport(0, 0, W, H); glEnable(GL_DEPTH_TEST); glDepthMask(GL_FALSE); glEnable(GL_BLEND); glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    if (!fx.empty()) { glBindVertexArray(vaoFx); glBindBuffer(GL_ARRAY_BUFFER, vboFx); glBufferData(GL_ARRAY_BUFFER, fx.size() * sizeof(FVtx), fx.data(), GL_STREAM_DRAW); common(pFx, VP, R, UP); glDrawArrays(GL_TRIANGLES, 0, (GLsizei)fx.size()); stats.draws++; }
    if (!parts.empty()) { glBindVertexArray(vaoPart); glBindBuffer(GL_ARRAY_BUFFER, vboPart); glBufferData(GL_ARRAY_BUFFER, parts.size() * sizeof(PInst), parts.data(), GL_STREAM_DRAW); common(pPart, VP, R, UP); bind(pPart, "uLight", 1, GL_TEXTURE_2D, tLight); U3(pPart, "uAmbS", env.ambSky); U3(pPart, "uSunCol", env.sunCol); glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, (GLsizei)parts.size()); stats.draws++; }
    glDisable(GL_DEPTH_TEST); glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    // --- brilho
    if (env.bloom > 0) { common(pBloom, VP, R, UP); for (int i = 0; i < 3; i++) { bind(pBloom, "uT", 1, GL_TEXTURE_2D, i ? tBl[i - 1][0] : tB); glUniform1i(pBloom.u("uMode"), i ? 2 : 0); full(fboBl[i][0], bw[i], bh[i]); glUniform1i(pBloom.u("uMode"), 1); bind(pBloom, "uT", 1, GL_TEXTURE_2D, tBl[i][0]); glUniform2f(pBloom.u("uD"), 1, 0); full(fboBl[i][1], bw[i], bh[i]); bind(pBloom, "uT", 1, GL_TEXTURE_2D, tBl[i][1]); glUniform2f(pBloom.u("uD"), 0, 1); full(fboBl[i][0], bw[i], bh[i]); } }
    // --- tela final
    common(pFinal, VP, R, UP); glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, tB); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, ps == (float)px ? GL_NEAREST : GL_LINEAR); bind(pFinal, "uScene", 1, GL_TEXTURE_2D, tB); bind(pFinal, "uB1", 2, GL_TEXTURE_2D, tBl[0][0]); bind(pFinal, "uB2", 3, GL_TEXTURE_2D, tBl[1][0]); bind(pFinal, "uB3", 4, GL_TEXTURE_2D, tBl[2][0]);
    glUniform4f(pFinal.u("uBlit"), blx, H - winH / ps - bly, ps, ps == (float)px ? 0.f : 1.f); glUniform2f(pFinal.u("uWin"), (float)winW, (float)winH); glUniform1f(pFinal.u("uBloom"), env.bloom); glUniform1f(pFinal.u("uGam"), std::exp2((.5f - bright) * 1.5f)); glUniform1f(pFinal.u("uSat"), env.sat); glUniform1f(pFinal.u("uCon"), env.contrast); glUniform1f(pFinal.u("uExp"), env.exposure); glUniform1f(pFinal.u("uVig"), env.vignette); glUniform1f(pFinal.u("uHurt"), env.hurt); glUniform1f(pFinal.u("uFlash"), env.flash); glUniform1f(pFinal.u("uFade"), env.fade); glUniform1f(pFinal.u("uDesat"), env.desat); glUniform1f(pFinal.u("uDof"), dofAmount); glUniform1f(pFinal.u("uWarp"), env.warp); U3(pFinal, "uTL", env.tintLow); U3(pFinal, "uTH", env.tintHigh); U3(pFinal, "uFlashC", env.flashCol); full(0, winW, winH);
    glBindVertexArray(0); glUseProgram(0); for (int i = 5; i >= 0; i--) { glActiveTexture(GL_TEXTURE0 + i); glBindTexture(GL_TEXTURE_2D, 0); glBindTexture(GL_TEXTURE_2D_ARRAY, 0); } glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glBindBuffer(GL_ARRAY_BUFFER, 0); stats.cpuMs = (nowSec() - t0) * 1000;
}
vector<float> ripples;

void bakeIcon(int mesh, const M4& m, int size, vector<u8>& out, Col tint) {
    static GLuint f = 0, c0, c1, dd; static int fs = 0; if (fs != size) { if (f) { glDeleteFramebuffers(1, &f); GLuint t[] = { c0, c1, dd }; glDeleteTextures(3, t); } c0 = tex2(GL_RGBA8, size, size, GL_RGBA, GL_UNSIGNED_BYTE, GL_NEAREST); c1 = tex2(GL_RGBA8, size, size, GL_RGBA, GL_UNSIGNED_BYTE, GL_NEAREST); dd = tex2(GL_DEPTH_COMPONENT24, size, size, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, GL_NEAREST); f = fbo({ c0, c1 }, dd); fs = size; }
    if (gpuPool < pool.size()) { glBindBuffer(GL_ARRAY_BUFFER, vboPool); if (pool.size() > gpuCap) { gpuCap = pool.size() * 3 / 2 + 100000; glBufferData(GL_ARRAY_BUFFER, gpuCap * sizeof(Vtx), nullptr, GL_STATIC_DRAW); gpuPool = 0; } glBufferSubData(GL_ARRAY_BUFFER, gpuPool * sizeof(Vtx), (pool.size() - gpuPool) * sizeof(Vtx), pool.data() + gpuPool); gpuPool = pool.size(); }
    glBindFramebuffer(GL_FRAMEBUFFER, f); glViewport(0, 0, size, size); glDisable(GL_BLEND); glDisable(GL_CULL_FACE); glDisable(GL_SCISSOR_TEST); glEnable(GL_DEPTH_TEST); glDepthMask(GL_TRUE); glDepthFunc(GL_LESS); glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(pIcon.id); glUniformMatrix4fv(pIcon.u("uIM"), 1, GL_FALSE, m.m); bind(pIcon, "uMat", 1, GL_TEXTURE_2D_ARRAY, texMat); bind(pIcon, "uCards", 2, GL_TEXTURE_2D, texCard); glUniform4f(pIcon.u("uTint"), tint.r / 255.f, tint.g / 255.f, tint.b / 255.f, 1); glBindVertexArray(vaoSkin); glDrawArrays(GL_TRIANGLES, meshes[mesh].first, meshes[mesh].count); glDisable(GL_DEPTH_TEST);
    vector<u8> a(size * size * 4), b(size * size * 4); glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadBuffer(GL_COLOR_ATTACHMENT0); glReadPixels(0, 0, size, size, GL_RGBA, GL_UNSIGNED_BYTE, a.data()); glReadBuffer(GL_COLOR_ATTACHMENT1); glReadPixels(0, 0, size, size, GL_RGBA, GL_UNSIGNED_BYTE, b.data());
    glBindFramebuffer(GL_FRAMEBUFFER, 0); glViewport(0, 0, winW, winH); glBindVertexArray(0); glUseProgram(0); for (int i = 2; i >= 0; i--) { glActiveTexture(GL_TEXTURE0 + i); glBindTexture(GL_TEXTURE_2D, 0); glBindTexture(GL_TEXTURE_2D_ARRAY, 0); } glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    out.assign(size * size * 4, 0); auto at = [&](vector<u8>& v, int x, int y) -> u8* { return &v[((size - 1 - y) * size + x) * 4]; }; const int dx[] = { 1,-1,0,0 }, dy[] = { 0,0,1,-1 };
    for (int y = 0; y < size; y++) for (int x = 0; x < size; x++) { u8* p = at(a, x, y); u8* o = &out[(y * size + x) * 4]; bool sol = p[3] > 0; if (sol) { float k = 1; int z = at(b, x, y)[3]; for (int i = 0; i < 4; i++) { int X = x + dx[i], Y = y + dy[i]; if (X < 0 || Y < 0 || X >= size || Y >= size) continue; if (at(a, X, Y)[3] && at(b, X, Y)[3] - z > 9) k = .6f; } o[0] = (u8)(p[0] * k); o[1] = (u8)(p[1] * k); o[2] = (u8)(p[2] * k); o[3] = 255; }
        else { bool e = false; int rr = 0, gg = 0, bb = 0, n = 0; for (int i = 0; i < 4; i++) { int X = x + dx[i], Y = y + dy[i]; if (X < 0 || Y < 0 || X >= size || Y >= size) continue; u8* q = at(a, X, Y); if (q[3]) { e = true; rr += q[0]; gg += q[1]; bb += q[2]; n++; } } if (e) { o[0] = (u8)(rr / n * .20f); o[1] = (u8)(gg / n * .16f); o[2] = (u8)(bb / n * .24f + 8); o[3] = 255; } } }
}
void meshBounds(int mesh, const M4& m, V3& mn, V3& mx) { const MeshInfo& I = meshes[mesh]; mn = V3(1e9f, 1e9f, 1e9f); mx = V3(-1e9f, -1e9f, -1e9f); for (u32 i = 0; i < I.count; i++) { const Vtx& v = pool[I.first + i]; V3 p = m.pt(V3(v.x, v.y, v.z)); float e = v.flags & VF_CARD ? .06f : 0; mn = V3(std::min(mn.x, p.x - e), std::min(mn.y, p.y - e), std::min(mn.z, p.z)); mx = V3(std::max(mx.x, p.x + e), std::max(mx.y, p.y + e), std::max(mx.z, p.z)); } }
void bakeVerts(const vector<Vtx>& v, const M4& m, int size, vector<u8>& out, Col tint) { if (v.empty()) { out.assign(size * size * 4, 0); return; } size_t p0 = pool.size(); MeshInfo I; I.first = (u32)p0; I.count = (u32)v.size(); pool.insert(pool.end(), v.begin(), v.end()); meshes.push_back(I); bakeIcon((int)meshes.size() - 1, m, size, out, tint); meshes.pop_back(); pool.resize(p0); gpuPool = std::min(gpuPool, p0); }
bool shot(const string& file) { vector<u8> d(winW * winH * 4); glBindFramebuffer(GL_FRAMEBUFFER, 0); glPixelStorei(GL_PACK_ALIGNMENT, 1); glReadPixels(0, 0, winW, winH, GL_RGBA, GL_UNSIGNED_BYTE, d.data()); vector<u8> f(d.size()); for (int y = 0; y < winH; y++) memcpy(&f[y * winW * 4], &d[(winH - 1 - y) * winW * 4], winW * 4); for (size_t i = 3; i < f.size(); i += 4) f[i] = 255; Image im = { f.data(), winW, winH, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 }; return ExportImage(im, file.c_str()); }
} // namespace gfx
