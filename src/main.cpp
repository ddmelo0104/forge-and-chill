// Forge & Chill: janela, laco principal, menu com cena viva, carga em segundo plano
#include "raylib.h"
#include "rlgl.h"
#include "game.h"
#include "avisos.h"
#include "input.h"
#include "uikit.h"
#include "objs.h"
#include "frentes.h"
#include "mapa.h"
#include <thread>
#include <atomic>
#ifdef _WIN32
extern "C" { __declspec(dllexport) unsigned long NvOptimusEnablement = 1; __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1; }
#endif
#ifndef SEM_TESTE
int devMain(int argc, char** argv); void devLoad(const string& f); bool devInput(); void devShot(); bool devWants(); extern bool devScript; bool devKeep(); extern bool devReal;
#endif
static std::thread worker; static std::atomic<int> wState{ 0 }; static int wKind = 0, wSlot = 0; static string nName; static Look nLook; static int nDiff = 1; static u32 nSeed = 1; static std::unique_ptr<Layer> nL[4]; static WorldInfo nW; static bool wOk = false; static Layer titleL; static V3 titleC; static float titleT = 0; static float loadT = 0;
// ---------- cena do menu ----------
void demoScene(Layer& T) {
    T.init(96, 96); T.kind = LK_SURFACE; Rng g(5); for (int z = 0; z < 96; z++) for (int x = 0; x < 96; x++) { u32 i = T.idx(x, z); T.gnd[i] = G_GRASS; T.lvl[i] = 2; T.flag[i] = CF_SEEN; float h = fbm(x * .045f, z * .045f, 3, 4); if (h > .56f) T.lvl[i] = 3; if (h > .66f) T.lvl[i] = 4; if (h > .74f) { T.blk[i] = B_ROCK; T.data[i] = h > .80f; } float r = std::fabs(z - 62 + std::sin(x * .11f) * 5 + std::sin(x * .23f) * 2); if (r < 3.2f) { T.gnd[i] = r < 1.6f ? G_DEEPBED : G_BED; T.lvl[i] = 2; T.blk[i] = 0; T.data[i] = 1; } else if (r < 4.2f && T.lvl[i] == 2) T.gnd[i] = G_SAND; float p = std::fabs(x - 48 + std::sin(z * .13f) * 3); if (p < 1.3f && !isLiquid(T.gnd[i]) && !T.blk[i]) { T.gnd[i] = G_PATH; } if (std::abs(x - 48) < 8 && std::abs(z - 44) < 6) { T.lvl[i] = 2; T.blk[i] = 0; T.gnd[i] = (std::abs(x - 48) < 6 && std::abs(z - 44) < 4) ? G_COBBLE : G_GRASS; } }
    for (int x = 46; x <= 50; x++) for (int z = 50; z < 75; z++) if (isLiquid(T.g(x, z)) && x > 46 && x < 50) { T.gnd[T.idx(x, z)] = G_PLANKBRIDGE; T.lvl[T.idx(x, z)] = 2; T.data[T.idx(x, z)] = 0; } for (int z = 38; z < 50; z++) for (int x = 38; x < 60; x++) { T.lvl[T.idx(x, z)] = 2; T.blk[T.idx(x, z)] = 0; }
    auto P = [&](int x, int z, const char* k, int r = 0) { int id = objId(k); if (id > 0) placeObj(T, x, z, id, r); }; P(42, 40, "casa_vale_ferreiro"); P(48, 39, "casa_vale_taverna"); P(55, 40, "casa_vale_m2"); P(41, 47, "casa_vale_p2"); P(48, 45, "fonte"); P(57, 47, "moinho"); P(52, 45, "poste"); P(44, 45, "poste", 2); P(46, 42, "bigorna"); P(45, 42, "barril"); P(51, 48, "barraca"); P(54, 44, "mural"); P(53, 47, "banco", 3); P(45, 48, "carroca"); P(50, 42, "vaso_flor"); P(43, 43, "braseiro"); P(55, 44, "marco"); P(46, 53, "poste", 2); P(50, 58, "poste"); P(56, 53, "fogueira"); P(55, 55, "banco"); P(58, 54, "tronco");
    for (int k = 0; k < 900; k++) { int x = g.i(2, 93), z = g.i(2, 93); u32 i = T.idx(x, z); if (T.obj[i] || T.blk[i] || !grassy(T.gnd[i]) || (std::abs(x - 48) < 12 && std::abs(z - 44) < 9) || (std::abs(x - 56) < 4 && std::abs(z - 54) < 3)) continue; float d = fbm(x * .09f, z * .09f, 11, 3); bool near = false; for (int j = -1; j <= 1; j++) for (int q = -1; q <= 1; q++) if (T.o(x + q, z + j)) near = true; if (near) continue; if (d > .5f) P(x, z, g.chance(.55f) ? "arv_outono" : g.chance(.5f) ? "arv_dourada" : "arv_verde"); else if (g.chance(.12f)) P(x, z, g.chance(.5f) ? "moita_baga" : "moita"); else if (g.chance(.08f)) P(x, z, "pedra"); } std::fill(T.dirty.begin(), T.dirty.end(), 1); T.cellsDirty = true;
}
static void clearWorld() { for (auto& l : G.layers) l.second->freeMeshes(); Settings s = G.set; G = Game(); G.set = s; P = Player(); frentes::zera(); fx::clear(); ui::esqueceAvisos(); ui::esqueceLojas(); estradaZera(); masmZera(); tesouroZera(); vagaZera(); corridaZera(); livre::zera(); L0 = nullptr; }
static void enterTitle() {
    clearWorld(); G.state = GS_TITLE; if (!titleL.w) { demoScene(titleL); titleL.id = -5; titleL.persistent = false; } G.cur = &titleL; L0 = &titleL; titleL.cellsDirty = true; G.hour = 18.9f; G.weather = WX_CLEAR; P.p = V3(48.5f, 2, 70); P.layer = 0; G.fade = 1; titleT = 0; G.W.towns.clear(); static const struct { float x, z, y; int st; const char* r; } C[] = { { 46.2f,43.2f,.4f,1,"ferreiro" },{ 51.6f,46.6f,-.8f,0,"taverna" },{ 52.6f,49.7f,2.9f,0,"casa" },{ 44.9f,46.8f,1.2f,0,"loja" },{ 56.6f,55.6f,2.4f,0,"casa" },{ 54.3f,53.4f,1.0f,0,"igreja" },{ 48.6f,52.5f,0,2,"casa" } }; int k = 0; for (auto& c : C) { Npc n; n.id = 8000 + k; n.role = c.r; n.layer = titleL.id; n.p = V3(c.x, 2, c.z); n.yaw = c.y; Look l; l.seed = k + 3; static const u32 sh[] = { 0xc8b89a,0x4a7a5a,0x7a4a3a,0x8a6a3a,0x4a5a7a,0xe0d8c0,0x9a4632 }; l.shirt = hex(sh[k % 7]); l.body = k == 0 ? BD_APRON : k == 1 ? BD_DRESS : k == 5 ? BD_ROBE : BD_CLOTH; l.hs = k == 0 ? HR_BRAIDS : 1 + (k * 3) % 9; static const u32 hc[] = { 0xb84a24,0xc8742c,0x3a2a24,0x8a8a94,0x6a3e24,0xd8d4d0,0x4a2a1c }; l.hair = hex(hc[k % 7]); l.hasCape = k == 6; n.look = l; n.mesh = humanMesh(l); n.an.phase = k * 1.7f; n.st = c.st; G.npcs.push_back(n); k++; }
}
static void titleFrame(float dt) {
    if (criacao::aberta()) { criacao::quadro(dt); return; }
    titleT += dt; G.dt = dt; G.t += dt; G.fade = std::max(0.f, G.fade - dt * .7f); G.hour = 18.75f + .35f * std::sin(titleT * .02f); setupEnv(dt); V3 c(49.5f + std::sin(titleT * .045f) * 5, 2, 47.5f + std::sin(titleT * .031f + 1) * 3.2f); titleC = c; G.cam = c; gfx::clearPushers(); gfx::begin(c, std::sin(titleT * .02f) * .22f, dt); for (auto& n : G.npcs) { n.an.t += dt; n.an.phase += 0; if (n.st == 1) n.an.work = std::fmod(G.t * 1.15f, 1.f); if (n.st == 2) { float z = 52 + std::fmod(titleT * .75f, 15.f); if (z > 66.5f) z = 66.5f; n.p = V3(48.6f, floorAt(titleL, 48.6f, z), z); n.an.spd = 1; n.an.walk += dt * 7; } }
    fx::update(dt); fx::ambient(dt); drawLayer(titleL, c, 60); drawObjs(titleL, c); drawNpcs(); fx::draw(); gfx::render();
}
// ---------- carga ----------
void startNew(int slot, const string& n, const Look& l, int diff, u32 seed) { if (worker.joinable()) worker.join(); wKind = 0; wSlot = slot; nName = n; nLook = l; nDiff = diff; nSeed = seed; G.state = GS_LOADING; loadT = 0; genProg = 0; genStage = 0; wState = 1; for (auto& q : nL) q = std::make_unique<Layer>(); nW = WorldInfo(); worker = std::thread([] { Layer* L[4] = { nL[0].get(), nL[1].get(), nL[2].get(), nL[3].get() }; genWorld(nSeed, L, nW); wOk = true; wState = 2; }); }
void startLoad(int slot) { if (worker.joinable()) worker.join(); clearWorld(); wKind = 1; wSlot = slot; G.state = GS_LOADING; loadT = 0; genProg = 0; genStage = 6; wState = 1; worker = std::thread([] { wOk = loadGame(wSlot); wState = 2; }); }
static void finishLoad() {
    worker.join(); wState = 0; if (wKind == 0) { clearWorld(); G.seed = nSeed; G.slot = wSlot; G.set.diff = nDiff; G.W = std::move(nW); for (int i = 0; i < 4; i++) { nL[i]->id = i; G.layers[i] = std::move(nL[i]); } P.name = nName; P.look = nLook; P.p = G.W.spawn; P.layer = 0; G.day = 1; G.hour = 8.2f; giveStarter(); G.state = GS_PLAY; setupAfterLoad(); if (comecoPula) P.inv[0] = makeEquip(W_ESPADA, metalId("cobre"), metalId("estanho"), -1, 1, 11); else comecoInicia(); P.hp = P.st.mhp; copiaApaga(wSlot); banner("Vila Brasa", "A Grande Forja apagou. Alguém precisa reacendê-la.", hex(0xffc080)); saveGame(); }
    else if (!wOk) { enterTitle(); toast("Não foi possível abrir esta jornada"); return; } else { G.state = GS_PLAY; if (P.layer == LID_ARENA) P.p = arenaPorta(P.layer); Layer* l = getLayer(P.layer); if (l && l->kind == LK_ABYSS) P.p = l->spawn; V3 p = P.p; float hp = P.hp; setupAfterLoad(); P.p = p; if (!freeSpot(*G.cur, ifloor(p.x), ifloor(p.z)) && !isLiquid(G.cur->g(ifloor(p.x), ifloor(p.z)))) { Rng r(5); V3 o = p; if (cabeEm(*G.cur, o, .27f)) P.p = o; else for (float R : { 4.f, 12.f, 40.f }) if (nearFree(*G.cur, p, .5f, R, r, o)) { P.p = o; break; } } P.p.y = floorAt(*G.cur, P.p.x, P.p.z); P.hp = clampf(hp, 1, P.st.mhp); G.camYaw = G.camYawT; toast("Bem-vindo de volta, " + P.name); } G.cam = P.p; gfx::env = Env();
}
static void saveTrouble() { banner("Não consegui salvar", "Libere espaço no disco e tente de novo. Fechar a janela sai sem salvar", hex(0xff8060)); snd::ui("deny"); }
bool saveNow() { ui::close(); arenaFecha(); saveGame(true); if (!saveFailed()) return true; saveTrouble(); return false; }
void quitToTitle() { if (saveNow()) enterTitle(); }
// ---------- jogo ----------
int camBase() { return std::max(2, (int)std::lround(gfx::winH / 360.f)); } int camMin() { return std::min(0, std::max(1, (int)std::ceil(gfx::winW / 1100.f)) - camBase()); } int camMax() { return 3; }
static void playFrame(float rdt) {
    if (criacao::aberta()) { criacao::quadro(rdt); return; } /* diante do espelho o mundo espera */
    if (In.zoom && !uiBusy()) { int z = clampT(G.set.zoom, camMin(), camMax()), w = In.zoom == 9 ? (z >= camMax() ? camMin() : z + 1) : clampT(z + In.zoom, camMin(), camMax()); if (w != z) { G.set.zoom = w; snd::ui("tick", .5f, w > z ? 1.15f : .85f); saveSettings(); } else snd::ui("deny", .4f); }
    float dt = rdt; if (G.hitstop > 0) { G.hitstop -= rdt; dt *= .06f; } if (G.slowmo > 0) { G.slowmo -= rdt; dt *= .4f; } G.t += dt; G.play += rdt; bool paused = G.scr != SC_NONE; if (G.transF) { G.trans -= rdt; G.fade = std::max(G.fade, clampf(1 - G.trans / .30f)); if (G.trans <= 0) { auto f = std::move(G.transF); G.transF = nullptr; f(); G.fade = 1; } } else G.fade = std::max(0.f, G.fade - rdt * 2.4f);
    if (!uiBusy() && P.dead < 0) { if (In.rotL) G.camYawT -= PIF / 4; if (In.rotR) G.camYawT += PIF / 4; if (In.rotL || In.rotR) snd::ui("tick", .35f, .8f); } G.camYaw = damp(G.camYaw, G.camYawT, 11, rdt); if (std::fabs(G.camYaw - G.camYawT) < .002f) G.camYaw = G.camYawT; { V3 t = P.p; Mob* b = G.bossMob ? mobById(G.bossMob) : nullptr; if (b && b->awake && b->dead < 0) { V3 d = b->p - P.p; d.y = 0; float L = len(d); if (L > .1f) t += d * (std::min(L * .28f, 3.f) / L); } else if (!In.pad && !paused) { V2 o((In.mouse.x - gfx::winW * .5f) / gfx::winH, (In.mouse.y - gfx::winH * .5f) / gfx::winH); t += (gfx::R * o.x + gfx::F * o.y) * 1.1f; } if (G.cur->kind == LK_INTERIOR) { V3 rc(G.cur->w * .5f, 0, G.cur->h * .5f), v = P.p - rc; float vw = gfx::winW / (gfx::px * 16.f), vh = gfx::winH / (gfx::px * 16.f * .72f); float kx = clampf((G.cur->w - vw * .72f) / std::max(1.f, vw * .5f), .12f, 1), kz = clampf((G.cur->h - vh * .72f) / std::max(1.f, vh * .5f), .12f, 1), k = std::max(kx, kz); t = rc + V3(v.x * k, 0, v.z * k); if (G.fade > .95f) G.cam = V3(t.x, P.p.y, t.z); } const V3 puxa = mapa::olhar() + masmOlhar(); t += puxa; G.cam.x = damp(G.cam.x, t.x, 7, rdt); G.cam.z = damp(G.cam.z, t.z, 7, rdt); G.cam.y = damp(G.cam.y, P.p.y, 5, rdt); if (distXZ(G.cam, P.p) > (G.cur->kind == LK_INTERIOR ? 40 : 14 + len(puxa))) G.cam = P.p; }
    V3 c = G.cam; if (G.shake > 0) { if (G.set.shake) { float k = std::min(1.f, G.shake) * .32f; c += gfx::R * (std::sin(G.t * 71 + 1) * k) + gfx::F * (std::sin(G.t * 83) * k); } G.shake = std::max(0.f, G.shake - rdt * (1.4f + G.shake * 2.5f)); }
    int px = camBase() + clampT(G.set.zoom, camMin(), camMax()) + (G.cur->kind == LK_INTERIOR || G.cena ? 1 : 0); { float mn = (float)px; const float pa = mapa::recuo(px, mn); if (px != gfx::px || mn != gfx::pm) gfx::setWindow(gfx::winW, gfx::winH, px, mn); gfx::ps = pa; } /* a camera se afasta na chegada a um marco gigante */ gfx::quality = G.set.quality; G.dt = rdt; setupEnv(rdt); gfx::clearPushers(); gfx::begin(c, G.camYaw, rdt); gfx::setPusher(0, P.p, .55f);  G.pick = pickCell(*G.cur, In.mouse.x, In.mouse.y); G.pickOk = G.pick.ok; { V3 o, d; gfx::unproject(In.mouse.x, In.mouse.y, o, d); if (std::fabs(d.y) > .01f) G.mouseW = o + d * ((P.p.y + .45f - o.y) / d.y); }
    livre::tick(rdt); G.dt = dt; if (!paused) { updateSystems(dt); if (!G.cur) return; updatePlayer(dt); updateMobs(dt); arenaTick(dt); estradaTick(dt); masmTick(dt); if (!G.cur) return; tesouroTick(dt); vagaTick(dt); corridaTick(dt); frentes::quadro(dt); if (!G.cur) return; updateCombat(dt); feitosTick(dt); poderTick(dt); armaTick(dt); updateNpcs(dt); updateStory(); comecoPasso(dt); portalDoFim(); fx::update(dt); } else { G.dt = rdt; P.an.t += rdt; if (G.scr == SC_FURNACE) updateSystems(rdt); avisos::parado(rdt); if (G.scr == SC_DIALOG || G.scr == SC_SHOP) updateNpcs(rdt); updateStory(); fx::update(rdt); } G.dt = rdt;
    c = G.cam; drawLayer(*G.cur, G.cam, G.fade > .9f ? 400 : 5); drawObjs(*G.cur, G.cam); drawLoots(); drawMobs(); drawNpcs(); arenaDesenha(); estradaDesenha(); masmDesenha(); tesouroDesenha(); vagaDesenha(); corridaDesenha(); frentes::desenha(); drawPlayer(); drawZones(); poderDesenha(); armaDesenha(); drawProjs(); fx::ambient(rdt); fx::draw(); gfx::render();
}
static void cursor() { using namespace ui; bool aim = G.state == GS_PLAY && !wantsMouse() && !In.pad; if (In.pad && G.state == GS_PLAY && G.scr == SC_NONE && !criacao::aberta()) return; if (cur.ok()) return; if (aim) { Item& h = held(); bool bld = h.ok() && !h.type; sprite(bld ? SP_HAND : SP_CROSS, MX - 5, MY - 5, Col(255, 246, 226)); } else sprite(SP_ARROW, MX - 1, MY - 1, Col(255, 240, 214)); }
static void applyWindow(bool first) { static bool full = false, vs = true; if (G.set.full != full && !(first && !G.set.full)) { ToggleBorderlessWindowed(); full = G.set.full; } if (G.set.vsync != vs) { vs = G.set.vsync; if (vs) SetWindowState(FLAG_VSYNC_HINT); else ClearWindowState(FLAG_VSYNC_HINT); SetTargetFPS(vs ? 0 : 165); } }
int main(int argc, char** argv) {
    installCrashHandler(); string script; int W = 0, H = 0; bool test = false;
#ifndef SEM_TESTE
    for (int i = 1; i < argc; i++) { string a = argv[i]; if (a == "--dev") return devMain(argc, argv); if (a == "--som" && i + 1 < argc) { snd::testRender(argv[++i]); return 0; } if (a == "--roteiro" && i + 1 < argc) { script = argv[++i]; test = true; } if (a == "--w" && i + 1 < argc) W = atoi(argv[++i]); if (a == "--h" && i + 1 < argc) H = atoi(argv[++i]); }
#endif
    grng = Rng((u32)(nowSec() * 1000) ^ 0x51ED27); if (test) grng = Rng(7); importOld(); loadSettings(); SetTraceLogLevel(LOG_WARNING); SetConfigFlags(FLAG_WINDOW_RESIZABLE | (test ? 0 : FLAG_VSYNC_HINT)); InitWindow(W ? W : 1280, H ? H : 720, JOGO); if (!IsWindowReady()) { showFatal(JOGO, "Não foi possível abrir a janela. Atualize o driver de vídeo (é preciso OpenGL 3.3)."); return 1; } SetExitKey(KEY_NULL); SetWindowMinSize(800, 450); if (!W && !test) { int m = GetCurrentMonitor(), mw = GetMonitorWidth(m), mh = GetMonitorHeight(m); if (mw >= 1900 && mh >= 1000) { SetWindowSize(1600, 900); SetWindowPosition((mw - 1600) / 2, (mh - 900) / 2); } else if (mw > 0 && mh > 0 && (mh < 820 || mw < 1320)) { int hh = clampT(mh - 110, 450, 720), ww = std::min(hh * 16 / 9, mw - 24); SetWindowSize(ww, hh); SetWindowPosition((mw - ww) / 2, std::max(32, (mh - hh) / 2 - 12)); } } HideCursor();
    double t0 = nowSec(); if (!gfx::init()) { showFatal(JOGO, "A placa de vídeo não aceitou o jogo. É preciso OpenGL 3.3 ou mais novo."); return 1; } gfx::setWindow(GetScreenWidth(), GetScreenHeight(), 3); buildTextures(); initData(); ui::init(); snd::init(); logf("pronto em %.2fs", nowSec() - t0); 
#ifndef _WIN32
    { Image ic = { 0 }; vector<u8> px; Item it = makeEquip(W_MARTELO, metalId("ferro"), metalId("ouro"), 0, 2, 3); float sc = 1; int m = itemMeshId(it, sc); gfx::bakeIcon(m, M4::RX(.35f) * M4::RZ(-.7f) * M4::RY(-.5f) * M4::S(1.0f), 64, px); if (px.size() == 64 * 64 * 4) { ic.data = px.data(); ic.width = ic.height = 64; ic.mipmaps = 1; ic.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8; SetWindowIcon(ic); } }
#endif
    enterTitle(); if (!test) applyWindow(true);
#ifndef SEM_TESTE
    if (test) { devLoad(script); if (W) SetWindowSize(W, H); }
#endif
#ifdef SEM_TESTE
    while (!G.quit) {
#else
    while (!G.quit || devKeep()) {
#endif
        if (WindowShouldClose()) { if (G.state == GS_PLAY) { ui::close(); /* o que esta no cursor, na bigorna ou na fusao volta para a mochila */ saveGame(true); } break; } if (IsWindowMinimized() && !test) { BeginDrawing(); EndDrawing(); WaitTime(.05); continue; } float dt = clampf(GetFrameTime(), .0005f, .05f); if (test) dt = 1 / 60.f; if (GetScreenWidth() != gfx::winW || GetScreenHeight() != gfx::winH) gfx::setWindow(GetScreenWidth(), GetScreenHeight(), gfx::px); int tp = std::max(2, (int)std::lround(gfx::winH / 270.f)); if (G.state != GS_PLAY && (gfx::px != tp || gfx::pm != tp)) gfx::setWindow(gfx::winW, gfx::winH, tp);
        double fT0 = nowSec(); gfx::bright = G.set.bright; readInput(); if (G.state == GS_LOADING && wState == 2) finishLoad();
#ifndef SEM_TESTE
        if (test && wState == 0) { if (!devInput()) break; } if (test) gfx::skip = !devWants();
#endif
        ui::beginFrame(); if (G.state == GS_PLAY && ui::wantsMouse()) In.lmb = In.lmbP = In.rmb = In.rmbP = false; if (G.state == GS_PLAY && G.scr != SC_NONE) In.wheel = 0; if (!test) applyWindow(false); if (IsKeyPressed(KEY_F11)) { G.set.full = !G.set.full; saveSettings(); }
        if (G.state == GS_PLAY) playFrame(dt); else if (G.state == GS_TITLE) titleFrame(dt); else { loadT += dt; G.dt = dt; gfx::env.fade = 1; } snd::update(dt); double fT1 = nowSec();
        BeginDrawing(); if (G.state == GS_LOADING) ClearBackground(Color{ 12, 7, 12, 255 }); if (G.state == GS_PLAY) { ui::frame(); avisos::olha(dt); } else if (G.state == GS_TITLE) { ui::title(dt); if (G.toastT > 0) { G.toastT -= dt; ui::textMid(ui::VW / 2, ui::VH - 20, G.toast, ui::cR); } } else ui::loading(); if (G.state != GS_LOADING) cursor(); ui::endFrame(); rlDrawRenderBatchActive(); double fT2 = nowSec();
#ifndef SEM_TESTE
        if (test) devShot();
#endif
        if (IsKeyPressed(KEY_F12)) { int fn = 1; while (fileExists(dataDir() + fmt("foto_%03d.png", fn))) fn++; string f = dataDir() + fmt("foto_%03d.png", fn); if (gfx::shot(f) && G.state == GS_PLAY) toast("Foto salva junto das suas jornadas"); } if (test) gfx::finish(); EndDrawing();
#ifndef SEM_TESTE
        if (test && devReal && nowSec() - fT0 < 1 / 60.) WaitTime(1 / 60. - (nowSec() - fT0)); // ritmo real, para gravar o som
#endif
        if (!test && nowSec() - fT0 < .0033) WaitTime(.0033 - (nowSec() - fT0)); { static int fn = 0; double e = nowSec(); fn++; if (test && G.state == GS_PLAY && (e - fT0 > .25 || fn % 200 == 0)) logf("  quadro %d: jogo %.0f ui %.0f troca %.0f ms", fn, (fT1 - fT0) * 1000, (fT2 - fT1) * 1000, (e - fT2) * 1000); }
    }
    if (worker.joinable()) worker.join(); while (saving()) WaitTime(.02); saveSettings(); ui::paraPintura(); snd::close(); CloseWindow(); return 0;
}
