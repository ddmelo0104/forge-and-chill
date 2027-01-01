// Item: material simples ou equipamento modular
#pragma once
#include "core.h"
struct TraitLv { u8 id = 0, lv = 1; };
struct Item {
    u16 id = 0; int n = 0;            // definicao + quantidade
    u8 type = 0, m1 = 0, m2 = 0, core = 0; // equipamento: tipo (arma/armadura), metais (indice+1), gema (indice+1)
    u8 quality = 1, prefix = 0; u16 plus = 0, fus = 0; u8 type2 = 0, uniq = 0; // type2 = habilidade herdada por fusao (tipo+1)
    float pow = 0, spd = 1, def = 0; vector<TraitLv> tr; string name; u32 seed = 0; bool fav = false;
    u8 ex[4] = {}; /* da 2.0: 0 conjunto (+1) 1 de onde veio (+1) 2 e 3 livres */
    u8 prato = 0, ni = 0; u16 ing[6] = {}; // comida da cozinha livre: tipo do prato (+1) e ingredientes, o primeiro manda na figura
    bool ok() const { return id > 0 && n > 0; }
};
