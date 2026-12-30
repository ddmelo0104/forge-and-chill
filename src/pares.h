// Os 48 pares romanticos: quatro adultos por cidade, duas mulheres e dois homens.
#pragma once
#include "rosto.h"
struct ParDef { int town; const char *nome, *titulo; rosto::Galante g; };
struct Falas { const char *oi, *p[2], *m[2], *q[2], *fl, *enc[3], *sim, *noivo, *voto, *cas[2], *pres, *am[3], *mimo; int nMimo; }; // a ordem esta explicada em pares_falas.inl
extern const Falas falasPares[48];
const vector<ParDef>& pares(); // ordem fixa: cidade * 4 + (0 e 1 mulheres, 2 e 3 homens)
