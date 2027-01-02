// Cozinha livre: qualquer ingrediente vira comida. Cada um tem uma caracteristica; a soma delas com o tipo do prato da os efeitos, as estrelas e o nome
#pragma once
#include "data.h"
enum PratoT : u8 { PR_ENSOPADO = 0, PR_ASSADO, PR_SALADA, PR_ESPETO, PR_TORTA, PR_SOPA, PR_DOCE, PR_PAO, PR_BEBIDA, PR_COUNT }; // o numero vai para a gravacao: tipos novos so no fim
enum Efeito : u8 { EF_NADA = 0, EF_CURA, EF_REGEN, EF_VIDA, EF_FORCA, EF_RITMO, EF_PASSO, EF_CASCA, EF_MIRA, EF_GUME, EF_SORTE, EF_MINA, EF_LUZ, EF_MENTE, EF_FOLEGO, EF_FOGO, EF_GELO, EF_RAIO, EF_VENENO, EF_SANGUE, EF_ESPINHO, EF_NADO, EF_PESCA, EF_COLHE, EF_OURO, EF_SABER, EF_FUMACA, EF_ROLA, EF_GIGA, EF_MIUDO, EF_BOLHA, EF_ESTRELA, EF_ESTOURO, EF_IMA, EF_ECO, EF_SAGRADO, EF_SOMBRA, EF_FESTA, EF_DURA, EF_LIGA, EF_SUAVE, EF_COUNT };
enum Ruim : u8 { RU_NADA = 0, RU_PESO, RU_AZIA, RU_ENJOO, RU_MOLE, RU_TURVO, RU_CHEIRO, RU_SOLUCO, RU_COUNT };
enum Sabor : u8 { SB_SUAVE = 0, SB_DOCE, SB_SALGADO, SB_AZEDO, SB_AMARGO, SB_PICANTE, SB_ESTRANHO, SB_COUNT };
enum Classe : u8 { CL_FRUTA = 0, CL_LEGUME, CL_GRAO, CL_CARNE, CL_PEIXE, CL_COGU, CL_LEITE, CL_DOCE, CL_ERVA, CL_LIQUIDO, CL_BICHO, CL_MINERAL, CL_ASTRAL, CL_COUNT };
enum Combo : u8 { CB_CHOQUE = 0, CB_ECLIPSE, CB_ELASTICO, CB_MIDAS, CB_CACTO, CB_CONTRAVENENO, CB_FRENESI, CB_TARTARUGA, CB_DINAMITE, CB_GRANIZO, CB_CONSTELACAO, CB_DEJAVU, CB_NEBLINA, CB_ENGUIA, CB_BANQUETE, CB_ISCA, CB_AUREOLA, CB_FACA, CB_COUNT }; // bits de G.combos: novos so no fim
struct PratoDef { const char* nome; bool fem; float forca, dur, cura; int porcoes; u32 bem; const char* desc; };
struct EfDef { const char* nome; u32 cor; float base; const char* txt; const char* adj[3][2]; }; // adj: masculino, feminino
struct RuimDef { const char* nome, * txt; float base; };
struct ComboDef { u8 a, b; const char* nome, * desc, * de; u32 cor; };
struct Ingr { string nome; u8 g = 0, classe = CL_BICHO, sabor = SB_ESTRANHO, ef = EF_CURA, forca = 1; string traco; u8 ruim = 0; }; // g: 0 masculino, 1 feminino, 2 e 3 no plural
struct EfV { u8 ef; float v; };
struct Prato { string nome, desc; int estrelas = 1, combo = -1, porcoes = 1, cura = 0, valor = 1; vector<EfV> bons, ruins; float dur = 60; Col c, c2; float ef(int e) const { for (auto& q : bons) if (q.ef == e) return q.v; return 0; } float ru(int e) const { for (auto& q : ruins) if (q.ef == e) return q.v; return 0; } };
extern const PratoDef pratoDefs[PR_COUNT]; extern const EfDef efDefs[EF_COUNT]; extern const RuimDef ruimDefs[RU_COUNT]; extern const ComboDef comboDefs[CB_COUNT]; extern const char* saborNome[SB_COUNT], * classeNome[CL_COUNT];
vector<std::pair<string, Ingr>>& ingrNovos(); /* ingredientes das frentes: chave e jeito */ bool vaiNaPanela(int id); const Ingr& ingrDe(int id); string efTexto(const EfV& e); string ruimTexto(const EfV& e); string dicaIngr(int id);
Item fazPrato(int tipo, const vector<int>& ids); const Prato& pratoDe(const Item& it); void arrumaPrato(Item& it); bool mesmoPrato(const Item& a, const Item& b); // o primeiro ingrediente manda na figura e no nome; a ordem dos outros nao importa
MB pratoMalha(int tipo, int ing); int pratoMesh(const Item& it); // art_prato.cpp
