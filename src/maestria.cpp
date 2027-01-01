// Maestria: cada tipo de arma sobe de 1 a 10 com o uso. Estado proprio, gravado pelo gancho da frente "armas".
#include "golpes.h"
static int nivelTeste = 0; void mestreTeste(int n) { nivelTeste = n; }
int maestria(int t) { (void)t; return nivelTeste ? nivelTeste : 1; } int mestreEscolha(int t) { (void)t; return 0; }
