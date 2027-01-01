// Mapa da 2.0: desenho novo do continente e sub-regioes
#include "frentes.h"
#include "mapa.h"
namespace mapa {
static const char* NOME[SUB_TOTAL] = { "", "Trigais Velhos","Prado das Papoulas","Bosque das Bétulas", "Cogumelal","Pinheiral Mudo","Clareiras dos Menires", "Juncal","Mangue Torto","Turfeira Afogada", "Dunas Brancas","Falésias do Farol","Coqueiral", "Cânion Partido","Salina","Campo das Ossadas", "Geleira Azul","Taiga Branca","Fontes Quentes", "Colunas de Basalto","Veias de Lava","Floresta Queimada", "Agulhas de Quartzo","Planície dos Espelhos","Mata Violeta", "Mar de Lápides","Bairros Vazios","Trigal Negro", "Raízes Altas","Vale das Samambaias","Dossel Fechado", "Ilhas dos Ninhos","Pilares Caídos","Jardins Suspensos", "Roseiral Antigo","Espinheiro","Lagos Rubros" };
int sub(const Layer&, int, int) { return SUB_NADA; } const char* subNome(int s) { return s > 0 && s < SUB_TOTAL ? NOME[s] : ""; }
}
Frente frenteMapa() { Frente f; f.nome = "mapa"; return f; }
