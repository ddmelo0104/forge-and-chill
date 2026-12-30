// Retrato 2D pintado por codigo, usado so na hora da conversa. Os modelos do jogo nao mudam.
#pragma once
#include "chars.h"
namespace rosto {
constexpr int LADO = 112, AMOR_L = 160, AMOR_A = 176; // pixels de arte: retrato comum (quadrado) e retrato dos pares romanticos
struct Jeito { bool fem = false, anao = false; int idade = 0; u32 seed = 1; int fundo = 0, boca = 0, olho = 0, humor = 0; }; // idade 0 adulto 1 crianca 2 idoso; boca 0 fechada 1 meio 2 aberta; olho 0 aberto 1 fechado; humor 0 calmo 1 sorriso 2 serio
void pinta(const Look& l, const Jeito& j, vector<u8>& rgba);
// ---------- pares romanticos ----------
enum Cabelo { CB_ONDAS = 0, CB_FRANJA, CB_TRANCA, CB_COQUE, CB_RABO, CB_CACHOS, CB_CHANEL, CB_PIXIE, CB_COROA, CB_MEIO, CB_FINAS, CB_MEDIO, CB_LISO, CB_TOPETE, CB_SOLTO, CB_CACHEADO, CB_BAIXO, CB_CURTO, CB_NORTE, CB_DREADS };
enum Traje { TJ_NOBRE = 0, TJ_CORPETE, TJ_ARMADURA, TJ_MANTO, TJ_CASACO, TJ_PELES, TJ_COURO, TJ_AREIA, TJ_OFICINA, TJ_FOLHAS, TJ_GOTICO, TJ_MUSICO, TJ_ANAO };
enum Acess : u32 { AC_BRINCO = 1, AC_ARGOLA = 2, AC_COLAR = 4, AC_FITA = 8, AC_TIARA = 16, AC_FLOR = 32, AC_FLORES = 64, AC_OCULOS = 128, AC_CICATRIZ = 256, AC_SARDAS = 512, AC_PINTA = 1024, AC_RUNAS = 2048, AC_FAIXA = 4096, AC_VEU = 8192, AC_LENTES = 16384, AC_PENAS = 32768, AC_ESTRELAS = 65536, AC_FOLHAS = 1 << 17, AC_TRICORNE = 1 << 18, AC_TURBANTE = 1 << 19, AC_LENCO = 1 << 20, AC_COROA = 1 << 21, AC_FULIGEM = 1 << 22, AC_NANQUIM = 1 << 23, AC_CONCHAS = 1 << 24, AC_GALHADA = 1 << 25, AC_PINTURA = 1 << 26 };
struct Galante { bool fem = true, anao = false; u32 pele = 0xe8b48c, cab = 0x5a3420, luz = 0x8a5a30, iris = 0x7a4a28, roupa = 0x7a2438, forro = 0xcabda4, trim = 0xd8b050, joia = 0xc03048; int cabelo = 0, traje = 0, barba = 0, olho = 0, cena = 0; u32 ac = 0, seed = 1; };
struct Clima { int boca = 0, olho = 0, humor = 1; float cora = 0; }; // cora: quanto as bochechas ficam vermelhas
void pintaPar(const Galante& g, const Clima& c, vector<u8>& rgba);
}
