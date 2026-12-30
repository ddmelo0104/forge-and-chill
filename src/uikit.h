// Pecas de interface compartilhadas entre as telas
#pragma once
#include "uidraw.h"
#include "input.h"
#include <unordered_map>
namespace ui {
    extern const Col cT, cD, cG, cE, cR, cV, cB, cI, cI2; extern Item cur; extern float age; // creme, apagado, ouro, brasa, vermelho, verde, azul, tinta, tinta clara
    void textMid(float x, float yc, const string& s, Col c, int f = F_BODY, int al = 1, bool sh = true); bool button(float x, float y, float w, float h, const string& s, bool en = true, int spr = -1, int f = F_BODY, bool on = false);
    bool slot(float x, float y, const Item& it, bool sel = false, bool dim = false, bool frame = true); int gridInv(float x, float y, std::function<bool(const Item&)> ok = nullptr, int sel = -1, int sel2 = -1, int lin = 3); // indice, +1000 botao direito, +2000 shift
    void tip(const Item& it, int price = -1, const string& note = ""); void tip(const string& s); void drawTip(); int countAll(int id); bool takeAll(int id, int n); void header(float x, float y, float w, const string& a, const string& b = "", int spr = -1);
    void frameWin(float w, float h, float& x, float& y, const string& title, int style = P_IRON); bool closeX(float x, float y); void coins(float x, float y, i64 n, Col c = Col(240, 224, 200), int align = 0); void sortItems(vector<Item>& v, int from); bool needRow(float x, float y, float w, int id, int need, bool parch = false);
    void drawHud(); void drawMap(bool full); void minimap(float x, float y, float s); void journal(); void diarioEm(int aba, int par = -1); bool options(float x, float y, float w, float h); void pauseMenu(); void menuLivre(); void livreAba(int aba); int buffIcone(int b); int climaIcone(int w); void ending(); void mapReset(); bool toggle(float x, float y, float w, const string& s, bool& v); bool slider(float x, float y, float w, const string& s, float& v); bool choice(float x, float y, float w, const string& s, int& v, const vector<string>& o);
    void tipCor(const vector<std::pair<string, Col>>& L); void tipZera(); const std::unordered_map<int, int>& estoque(); /* o que ha na mochila e nos baus por perto */ void cozinha(); void cozinhaAbre(); extern bool cozAntiga; int efeitoFig(int e); void dicaPanela(int id, vector<std::pair<string, Col>>& L); void estrelas(float x, float y, int n, float k = 1); string pratoTempo(float s); // ui_cozinha.cpp
    bool cutTravel(int town); extern string tipLine; int catOf(int type); string timeText(double s); void prompt(float x, float y, const string& key, const string& s, float a = 1); void scrollbar(float x, float y, float h, float view, float total, float& off);
}
int villageCost(int lv, vector<std::pair<int, int>>& mats, string& name, string& desc); bool villageUp(); vector<Item> dismantle(const Item& it);
void startNew(int slot, const string& name, const Look& look, int diff, u32 seed); void startLoad(int slot); void quitToTitle(); // main.cpp
