// Quem sao os pares romanticos: nome, oficio e aparencia. As falas ficam em pares_falas.inl.
#include "pares.h"
using namespace rosto;
struct Cor { u32 pele, cab, luz, iris, roupa, forro, trim, joia; };
static ParDef par(int town, const char* nome, const char* titulo, bool fem, Cor c, int cabelo, int traje, int barba, int olho, u32 ac) { ParDef d; d.town = town; d.nome = nome; d.titulo = titulo; Galante& g = d.g; g.fem = fem; g.anao = town == 9; g.pele = c.pele; g.cab = c.cab; g.luz = c.luz; g.iris = c.iris; g.roupa = c.roupa; g.forro = c.forro; g.trim = c.trim; g.joia = c.joia; g.cabelo = cabelo; g.traje = traje; g.barba = barba; g.olho = olho; g.cena = town; g.ac = ac; u32 s = 2166136261u; for (const char* p = nome; *p; p++) s = (s ^ (u8)*p) * 16777619u; g.seed = s % 100000 + 1; return d; }
const vector<ParDef>& pares() {
    static const vector<ParDef> v = {
        par(0, "Helena Lume", "Violinista da praça", true, { 0xf0c4a0,0x9a3c20,0xd87838,0x3e9a5a,0x2e5a4a,0xd8c8a8,0xd8b050,0xd08a2a }, CB_ONDAS, TJ_MUSICO, 0, 1, AC_SARDAS | AC_FLOR | AC_BRINCO),
        par(0, "Rosália Trigal", "Dona da vinha", true, { 0x8a5434,0x2a1814,0x6a3420,0x9a6420,0x7a1e34,0xd0b890,0xd8a83c,0xb83a5a }, CB_CACHOS, TJ_CORPETE, 0, 0, AC_ARGOLA),
        par(0, "Rafael Ferraz", "Cavaleiro que largou a guerra", false, { 0xd8a070,0x3a2418,0x7a4a28,0x4a7aa0,0x8a2a30,0xcabda4,0xd8b050,0xc03048 }, CB_MEDIO, TJ_ARMADURA, 1, 3, AC_CICATRIZ),
        par(0, "Benício Campestre", "Jardineiro e poeta", false, { 0xecc09a,0xb8843c,0xe0b868,0x5a9ac0,0x5a7a44,0xd8ccb0,0xc89848,0xd8607a }, CB_SOLTO, TJ_CORPETE, 0, 4, 0),
        par(1, "Sílvia Verdejo", "Caçadora do bosque", true, { 0xdcaa7c,0x5a3a20,0x9a6a34,0x5a9a4a,0x3e5a34,0xc8b48c,0xb89050,0x5ac070 }, CB_TRANCA, TJ_COURO, 0, 2, AC_PENAS),
        par(1, "Nara Orvalho", "Herbalista das raízes", true, { 0xb87848,0x1c1418,0x4a3848,0x6a4424,0x4a6a3a,0xd8c8a0,0xc8a050,0xe06a90 }, CB_FRANJA, TJ_FOLHAS, 0, 1, AC_FLORES),
        par(1, "Lúcio Corvino", "Contador de lendas", false, { 0xe4bc9c,0x181420,0x443c60,0x7a5aa8,0x34284a,0x7a2a3c,0xc8a860,0x9a5ad8 }, CB_LISO, TJ_MANTO, 0, 5, AC_BRINCO),
        par(1, "Elias Carvalhal", "Entalhador", false, { 0xa0643c,0x2e1c14,0x6a4426,0x8a5a2c,0xb8a888,0x6a4a2c,0xc89848,0xc0702c }, CB_CACHEADO, TJ_OFICINA, 1, 4, 0),
        par(2, "Morena Salgueiro", "Vidente do brejo", true, { 0x7a4a30,0x1e1416,0x5a3428,0x8ab04a,0x2a5a52,0x6a3a5a,0xd8a83c,0x40c0a0 }, CB_FINAS, TJ_MANTO, 0, 0, AC_TIARA),
        par(2, "Lívia Brejeira", "Barqueira", true, { 0xe8bc94,0x3a2a24,0x7a5a40,0x4a9a98,0x3a5a6a,0xd0c0a0,0xc89c50,0xc05a3a }, CB_CHANEL, TJ_COURO, 0, 1, AC_LENCO | AC_SARDAS),
        par(2, "Dante Juncal", "Médico das palafitas", false, { 0xdcb090,0x9a9aa6,0xd0d0dc,0x5a8a9a,0x2c3e44,0x4a6a64,0xc0b080,0x4ab0a0 }, CB_MEDIO, TJ_CASACO, 1, 4, 0),
        par(2, "Murilo Nenúfar", "Flautista das águas", false, { 0xc08a5c,0x4a2c1c,0x8a5a34,0x6a9a4a,0x5a3a5a,0xcabda4,0xd8a850,0xd89a3a }, CB_CACHEADO, TJ_MUSICO, 0, 1, AC_ARGOLA),
        par(3, "Capitã Valentina", "Capitã do Vento Rubro", true, { 0xdca47c,0x5a1c1c,0xa84030,0x4a7aa8,0x26304a,0x7a1e2c,0xd8b050,0xc8303c }, CB_ONDAS, TJ_CASACO, 0, 2, AC_TRICORNE | AC_ARGOLA | AC_PINTA),
        par(3, "Pérola Marinho", "Mergulhadora", true, { 0xb8764a,0xa87838,0xe0c080,0x3aa0b0,0x2a6a7a,0xd8ccb0,0xd8c8a0,0x50c0c8 }, CB_PIXIE, TJ_CORPETE, 0, 1, AC_CONCHAS | AC_COLAR),
        par(3, "Ulisses Tormenta", "Corsário aposentado", false, { 0xb07850,0x1e1818,0x5a4a48,0x9a7a2a,0x3a2430,0x6a2430,0xc8a04a,0xb83040 }, CB_BAIXO, TJ_CASACO, 3, 5, AC_ARGOLA),
        par(3, "Noé Farol", "Faroleiro", false, { 0xe4b48c,0x8a5a34,0xc08a50,0x5a8ab0,0x34485a,0xd8ccb8,0xc8a860,0x5a9ac0 }, CB_CURTO, TJ_PELES, 2, 4, 0),
        par(4, "Samira Dunas", "Perfumista", true, { 0xc08450,0x201418,0x5a3430,0x9a6a2a,0x7a2a4a,0xc89040,0xe0b040,0xd84a6a }, CB_ONDAS, TJ_AREIA, 0, 0, AC_VEU | AC_BRINCO | AC_TIARA),
        par(4, "Zahra Miragem", "Tapeceira e leitora de estrelas", true, { 0x8a5030,0x241614,0x7a4630,0x4a9a8a,0x2a4a7a,0xc07a30,0xe0b040,0x40a0d0 }, CB_CACHOS, TJ_MANTO, 0, 2, AC_TURBANTE | AC_ARGOLA),
        par(4, "Tariq Sol-Posto", "Guarda da caravana", false, { 0xa86a40,0x1c1414,0x4a3430,0x8a5a20,0x5a3a2a,0xc8a868,0xd8a83c,0xc0602a }, CB_SOLTO, TJ_COURO, 2, 3, AC_TURBANTE | AC_CICATRIZ),
        par(4, "Kadir Âmbar", "Domador de falcões", false, { 0xc89060,0x3a2018,0x8a5030,0xc08a2a,0x8a5a2a,0x4a2a24,0xd8b050,0xe09a2a }, CB_MEDIO, TJ_AREIA, 1, 0, AC_PENAS | AC_FAIXA),
        par(5, "Sigrid Neves", "Escaladora", true, { 0xf4d0b4,0xd0bc90,0xf4e8c8,0x5a9ac8,0x34587a,0xd8d4d0,0xc8c0a8,0x60b8e0 }, CB_COROA, TJ_PELES, 0, 0, AC_BRINCO),
        par(5, "Astrid Geada", "Escultora de gelo", true, { 0xecd0c4,0xc8ccd8,0xf0f4fc,0x7ac0d0,0x5a6a9a,0xe0dce0,0xb0c0d8,0x90e0f0 }, CB_PIXIE, TJ_MANTO, 0, 2, AC_TIARA | AC_BRINCO),
        par(5, "Leif Montanha", "Guia da serra", false, { 0xe8b890,0xb8863e,0xe8c070,0x4a8ab8,0x5a4a3a,0x8a7a64,0xc8a05a,0x4a90c0 }, CB_NORTE, TJ_PELES, 2, 3, 0),
        par(5, "Sören Cinza", "Relojoeiro e pianista", false, { 0xe8c4a8,0x5a5058,0x9a909c,0x6a8a9a,0x3c3a52,0xcabda4,0xc8a860,0x6a90c8 }, CB_TOPETE, TJ_MUSICO, 0, 4, AC_OCULOS),
        par(6, "Scarlet Fornalha", "Ferreira do vulcão", true, { 0xd89868,0x8a2418,0xe06028,0xc07a20,0x5a2c24,0xb8a080,0xd89a40,0xe0642a }, CB_RABO, TJ_OFICINA, 0, 2, AC_FULIGEM | AC_BRINCO),
        par(6, "Brisa Carvão", "Engenheira de caldeiras", true, { 0x9a5e3c,0x2a1a18,0x7a4028,0x5a9a6a,0x4a4a5a,0x7a4a2c,0xc89040,0x4ab0c0 }, CB_CACHOS, TJ_CASACO, 0, 1, AC_LENTES | AC_FULIGEM),
        par(6, "Vulcano Reis", "Mestre da fundição", false, { 0x7a4628,0x181014,0x4a2c28,0xd07a20,0x6a2c20,0xb89c70,0xd89a40,0xe08a2a }, CB_TOPETE, TJ_OFICINA, 2, 3, AC_ARGOLA),
        par(6, "Ígor Cinzel", "Gravador de runas", false, { 0xdcb494,0x3a3440,0x7a6a7a,0xd05030,0x3a2c3c,0x7a3424,0xc08a3c,0xf06a30 }, CB_LISO, TJ_MANTO, 3, 5, AC_RUNAS),
        par(7, "Estela Véu", "Cartógrafa das estrelas", true, { 0xe0b09a,0x2a2c5a,0x5a6ac0,0x7a9af0,0x2c2c6a,0x8a8ad0,0xe0c060,0x80a0ff }, CB_MEIO, TJ_MANTO, 0, 0, AC_ESTRELAS | AC_BRINCO),
        par(7, "Lila Prisma", "Ilusionista", true, { 0xeec4b0,0x9a6ac0,0xe0a0e0,0xc060c0,0x6a3a7a,0xe0c8d8,0xd8b868,0xf080c0 }, CB_CHANEL, TJ_NOBRE, 0, 2, AC_PINTA | AC_ARGOLA),
        par(7, "Orfeu Noturno", "Astrônomo", false, { 0x8a5a3e,0x1c1824,0x4a4468,0x9a80e0,0x34306a,0x6a5a9a,0xd8b050,0x9080f0 }, CB_DREADS, TJ_CASACO, 2, 4, AC_OCULOS),
        par(7, "Elian Cristal", "Alquimista da luz", false, { 0xe8c8b4,0xd0ccd8,0xffffff,0xe0b030,0x5a4a8a,0xe0d8e8,0xe0c060,0xc0a0ff }, CB_LISO, TJ_NOBRE, 0, 0, AC_TIARA),
        par(8, "Lenora Véu-Negro", "Guardiã das velas", true, { 0xf0d4c8,0x181218,0x4a3a50,0x8a6aa0,0x2a2030,0x5a2a40,0xa89878,0xa02040 }, CB_COQUE, TJ_GOTICO, 0, 0, AC_BRINCO | AC_PINTA | AC_TIARA),
        par(8, "Sor Catarina", "Cavaleira da vigília", true, { 0xd8a880,0x6a4a30,0xa87a4a,0x5a7aa0,0x4a3a6a,0xcabda4,0xc8b070,0x6a80d0 }, CB_CHANEL, TJ_ARMADURA, 0, 3, AC_CICATRIZ),
        par(8, "Adrian Sombreval", "Último conde de Vigília", false, { 0xecd0c4,0x282028,0x5a4a5a,0xb03040,0x2c2030,0x7a1828,0xc0a870,0xc02038 }, CB_BAIXO, TJ_GOTICO, 0, 5, AC_BRINCO),
        par(8, "Irmão Gael", "Exorcista", false, { 0xc89468,0x4a3424,0x8a6440,0x6a9a90,0x3c3840,0x6a5a4a,0xd0b878,0x80c0c0 }, CB_CURTO, TJ_CASACO, 1, 3, AC_CICATRIZ),
        par(9, "Hilde Rubra", "Mestra cervejeira", true, { 0xe4ac80,0x9a3418,0xd86a30,0x4a8a5a,0x6a2c2c,0xc8a878,0xd8a83c,0x50b060 }, CB_TRANCA, TJ_ANAO, 0, 1, AC_SARDAS | AC_BRINCO),
        par(9, "Thora Olho-d'Ouro", "Lapidadora", true, { 0x8a5434,0x281a18,0x6a4430,0xe0b030,0x2e4a5a,0xb89468,0xe0b040,0x40b0d8 }, CB_COROA, TJ_ANAO, 0, 2, AC_TIARA | AC_ARGOLA),
        par(9, "Dorin Barba-de-Cobre", "Campeão do salão", false, { 0xd89c70,0x9a4a1c,0xe08a3a,0x5a7a9a,0x5a2a34,0xcabda4,0xd8a83c,0xd04030 }, CB_NORTE, TJ_ARMADURA, 4, 3, AC_CICATRIZ),
        par(9, "Falk Sussurro", "Poeta de pedra", false, { 0xc08a64,0x2c2024,0x6a5a5c,0x6a9ac0,0x3a4a5a,0xa89878,0xc8b070,0x6ab0e0 }, CB_LISO, TJ_ANAO, 4, 4, AC_RUNAS),
        par(10, "Lady Beatriz", "Duelista da corte", true, { 0xf2ccac,0xc89a48,0xf4d890,0x4a80c8,0x2c3a7a,0xe0d4c0,0xe0b848,0xd03850 }, CB_RABO, TJ_NOBRE, 0, 3, AC_BRINCO | AC_PINTA),
        par(10, "Cassandra Vidal", "Cantora de ópera", true, { 0x7a4830,0x1c1214,0x5a2c28,0xb8782c,0x7a1a34,0xd8a83c,0xe8c050,0xe02848 }, CB_COQUE, TJ_GOTICO, 0, 0, AC_BRINCO | AC_FLOR),
        par(10, "Príncipe Augusto", "Herdeiro de Lumieira", false, { 0xe0b088,0x6a4424,0xb8803c,0x4a9a7a,0x8a2438,0xe0d4c0,0xe8c050,0x3080d0 }, CB_MEDIO, TJ_NOBRE, 0, 4, AC_COROA),
        par(10, "Leandro Nanquim", "Pintor", false, { 0xdcae88,0x2a2028,0x5a4858,0x5a80b0,0x34505a,0xe0d8c8,0xb89858,0x4070d0 }, CB_SOLTO, TJ_CORPETE, 1, 5, AC_NANQUIM),
        par(11, "Yasmin Seiva", "Guardiã das copas", true, { 0x9a6440,0x2c3a24,0x7a9a3c,0x9ad040,0x3e5a2c,0xa88a50,0xc8a850,0xb0e050 }, CB_ONDAS, TJ_FOLHAS, 0, 2, AC_FOLHAS | AC_COLAR),
        par(11, "Melissa Pólen", "Apicultora", true, { 0xf0c49c,0xb07428,0xf0b850,0xa86a20,0xa07028,0xe0d4b8,0xe0b040,0xf0b030 }, CB_CACHOS, TJ_CORPETE, 0, 1, AC_SARDAS | AC_FLORES),
        par(11, "Ravi Musgoso", "Domador de cervos", false, { 0x7a4a2e,0x2c1e18,0x5a4a30,0x70a848,0x44583a,0x7a6440,0xb89858,0x90c850 }, CB_DREADS, TJ_FOLHAS, 0, 4, AC_GALHADA | AC_PINTURA),
        par(11, "Elói Penumbra", "Músico dos vaga-lumes", false, { 0xe0b894,0x4a4030,0x8a8050,0xd0d060,0x3a4a44,0xcabda4,0xc8b060,0xc8e060 }, CB_LISO, TJ_MUSICO, 0, 4, AC_BRINCO | AC_FOLHAS),
    };
    return v;
}
#include "pares_falas.inl"
