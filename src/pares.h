// Os 48 pares romanticos: quatro adultos por cidade, duas mulheres e dois homens.
#pragma once
#include "rosto.h"
struct ParDef { int town; const char *nome, *titulo; rosto::Galante g; };
const vector<ParDef>& pares(); // ordem fixa: cidade * 4 + (0 e 1 mulheres, 2 e 3 homens)
