// Desenho 2D da interface em pixels virtuais (tela / ui::S)
#pragma once
#include "game.h"
#include "rosto.h"
namespace ui {
    enum FontId { F_BODY = 0, F_SMALL, F_HEAD, F_TITLE };
    enum Style { P_IRON = 0, P_PARCH, P_INSET, P_TIP, P_BTN, P_BTNH, P_BTND, P_SLOT, P_SLOTH, P_SLOTS, P_PLATE, P_COUNT };
    enum Spr { SP_HEART = 0, SP_SHIELD, SP_COIN, SP_STAR, SP_SKULL, SP_SUN, SP_MOON, SP_CLOUD, SP_RAIN, SP_SNOW, SP_STORM, SP_FOG, SP_LEFT, SP_RIGHT, SP_UP, SP_DOWN, SP_CHECK, SP_X, SP_SWORD, SP_BOOT, SP_ROCK, SP_CLOVER, SP_PICK, SP_EYE, SP_ORB, SP_MEAT, SP_FLAME, SP_DROP, SP_FIST, SP_HOUSE, SP_HALO, SP_POISON, SP_SNAIL, SP_EXCL, SP_LOCK, SP_MOUSEL, SP_MOUSER, SP_HAMMER, SP_FLAG, SP_WAY, SP_PAW, SP_FISH, SP_HERB, SP_POT, SP_GEAR, SP_BOOK, SP_BAG, SP_MAP, SP_CHEST, SP_CROWN, SP_ARROW, SP_CROSS, SP_HAND, SP_COUNT };
    extern float VW, VH, MX, MY; extern bool click, down, rclick, rdown, released, shift, moved; extern int wheel; // mouse em pixels virtuais
    int textW(const string& s, int font = F_BODY); int lineH(int font = F_BODY); void text(float x, float y, const string& s, Col c, int font = F_BODY, int align = 0, bool shadow = true); // align 0 esq 1 centro 2 dir
    int wrapText(float x, float y, float w, const string& s, Col c, int font = F_BODY, bool draw = true, int maxLines = 99, bool shadow = true); // devolve altura
    string fit(const string& s, float w, int font = F_BODY); extern int wrapChars; size_t u8len(const string& s); string u8sub(const string& s, size_t n);
    void rect(float x, float y, float w, float h, Col c); void frameRect(float x, float y, float w, float h, Col c); void gradV(float x, float y, float w, float h, Col a, Col b); void gradH(float x, float y, float w, float h, Col a, Col b); void line(float x0, float y0, float x1, float y1, Col c, float th = 1); void clip(float x, float y, float w, float h); void unclip();
    void panel(float x, float y, float w, float h, int style = 0, Col tint = Col()); void sprite(int id, float x, float y, Col c = Col(), float k = 1); void sweep(float cx, float cy, float r, float k, Col c); // k 0..1
    void icon(const Item& it, float x, float y, float s, float alpha = 1); void iconId(int item, float x, float y, float s, float alpha = 1); void iconBig(const Item& it, float x, float y, int size, float alpha = 1); void bakeItem(const Item& it, int size, vector<u8>& px); void bar(float x, float y, float w, float h, float k, Col a, Col b, Col bg = Col(20, 14, 18));
    void cara(const Look& l, const rosto::Jeito& j, float x, float y, int quadro); void caraPede(const Look& l, const rosto::Jeito& j); // retrato 2D da conversa: quadro 0 a 2 boca, 3 piscando
    void par(int p, float x, float y, int quadro, int cora = 0, int humor = 1, int w = rosto::AMOR_L, Col c = Col(), bool calmo = false); void paraPintura(); /* espera os retratos em andamento, antes de fechar o jogo */ void parPede(int p, int cora = 0, int humor = 1); // pares romanticos: o mesmo, com o vermelho das bochechas (0 a 3)
    void montariaFig(int i, float x, float y, int size, bool dark = false); void portrait(const Look& l, const HRig& r, float x, float y, int size, bool bust = true); void figure(const Look& l, const HRig& r, const Item* weapon, float x, float y, int size, float yaw, float t); void creature(int def, float x, float y, int size, bool dark = false);
    struct Tex { u32 id = 0; int w = 0, h = 0; }; void texUpload(Tex& t, int w, int h, const vector<u8>& rgba); void cabecinha(const Look& l, Tex& t, int size, int modo); /* miniatura: modo 0 cabelo, 1 barba, 2 corpo inteiro */ void texDraw(const Tex& t, float sx, float sy, float sw, float sh, float x, float y, float w, float h, Col c = Col(), bool lin = false);
    void initDraw(); void beginFrame(); void endFrame(); int typed(); void digita(const string& s); bool backspace(); bool enter(); string keyName(int k);
    inline bool over(float x, float y, float w, float h) { return MX >= x && MY >= y && MX < x + w && MY < y + h; }
}
