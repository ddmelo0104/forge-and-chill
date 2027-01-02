// Feitos: metas longas em ate tres degraus, com premio no diario, e o renome que elas rendem (titulo, precos melhores e trofeus para a casa)
#include "avisos.h"
#include "game.h"
#include <algorithm>
#include <cmath>
namespace {
int chefesDif() { int n = 0; for (int i = 1; i < (int)mons.size() && i < (int)G.kills.size(); i++) n += (mons[i].fl & MF_BOSS) && G.kills[i]; return n; }
int especies() { int n = 0; for (int i = 1; i < (int)mons.size() && i < (int)G.kills.size(); i++) n += !(mons[i].fl & MF_LIVESTOCK) && G.kills[i] > 0; return n; }
int amizades() { int n = 0; for (auto& p : G.npcs) n += hearts(p) >= 5; return n; }
int cidades() { int n = 0; for (auto& t : G.W.towns) n += t.seen; return n; }
int metaisVistos() { int n = 0; for (int i = 0; i < METALS; i++) { const int a = itemId(metals[i].key), b = itemId(string("min_") + metals[i].key); n += (a > 0 && a < (int)G.itemSeen.size() && G.itemSeen[a]) || (b > 0 && b < (int)G.itemSeen.size() && G.itemSeen[b]); } return n; }
int bits(int v) { int n = 0; for (int i = 0; i < 31; i++) n += v >> i & 1; return n; }
int namoro() { if (conjuge() >= 0) return 2; for (auto& n : G.npcs) if (amorEstado(n) > 0) return 1; return 0; }
int matou(const char* k) { const int i = monId(k); return i > 0 && i < (int)G.kills.size() ? G.kills[i] : 0; }
template<int I> int st() { return G.stats[I]; }
template<int I> int ct() { return G.conta[I]; }
int prontos = 0;
const int MOEDAS[3] = { 60, 500, 3000 }, PONTOS[3] = { 1, 2, 4 };
const int RENOME[8] = { 0, 6, 16, 32, 56, 90, 130, 180 };
const char* TITULO[8] = { "Alma de passagem", "Rosto conhecido", "Mão firme", "Nome de taverna", "Orgulho da guilda", "Canção de bardo", "Brasa viva", "Lenda acordada" };
}
// a ordem e o endereco do progresso no disco: feitos novos so no fim
const vector<Feito>& feitos() {
    static const vector<Feito> F = {
        { 0, "Primeira fagulha", "Forjar %d peças na bigorna", "Forjar a primeira peça na bigorna", { 1,25,120 }, st<10>, "ferro", { "po_forja","essencia","estrela" }, { 3,6,3 } },
        { 0, "Duas em uma", "Fundir %d pares de peças", "Fundir duas peças numa só", { 1,12,50 }, st<15>, "fragmento", { "fragmento","essencia","nucleo" }, { 3,8,6 } },
        { 0, "Martelo teimoso", "Reforjar %d vezes", 0, { 5,40,200 }, st<14>, "po_forja", { "po_forja","po_forja","estrela" }, { 5,20,3 } },
        { 0, "Alquimia de metais", "Descobrir %d sinergias entre traços", 0, { 3,12,SYNS }, [] { return (int)std::count(G.codex.begin(), G.codex.end(), 1); }, "essencia", { "essencia","nucleo","estrela" }, { 2,2,5 } },
        { 0, "Livro de metais", "Conhecer %d metais", 0, { 12,32,METALS }, metaisVistos, "ouro", { "quartzo","gema_bruta","gema_bruta" }, { 10,4,20 } },
        { 0, "Sob medida", "Entregar %d encomendas de forja", "Entregar uma encomenda de forja", { 1,10,40 }, ct<1>, "carta", { "po_forja","essencia","coracao" }, { 4,8,2 } },
        { 0, "Tem nome e tem dono", "Batizar %d peças", "Dar nome a uma peça", { 1,5,15 }, ct<3>, "pergaminho", { "pergaminho","fragmento","essencia" }, { 2,6,10 } },
        { 0, "Dez dedos, cem coisas", "Criar %d itens na bancada", 0, { 20,150,600 }, st<11>, "madeira", { "madeira","cerne","lenho_astral" }, { 40,20,15 } },
        { 1, "Faxina", "Vencer %d criaturas", 0, { 50,600,3000 }, st<0>, "presa", { "pocao_vida","pocao_vida2","coracao" }, { 5,6,3 } },
        { 1, "Caçada maior", "Vencer %d chefes diferentes", "Vencer o primeiro chefe", { 1,6,14 }, chefesDif, "coroa_gel", { "coracao","estrela","coracao" }, { 1,2,4 } },
        { 1, "Bestiário de bolso", "Vencer %d espécies diferentes", 0, { 15,50,100 }, especies, "olho", { "pocao_vida","nucleo","nucleo" }, { 4,2,8 } },
        { 1, "Cria da areia", "Vencer %d rodadas na arena", 0, { 5,40,150 }, ct<2>, "couro", { "pocao_vida2","fragmento","estrela" }, { 3,10,4 } },
        { 1, "Por um fio", "Fazer %d esquivas perfeitas", 0, { 5,60,300 }, ct<0>, "pena", { "pena","essencia","coracao" }, { 6,5,2 } },
        { 1, "Lendas na parede", "Ter nas mãos %d peças lendárias", "Ter nas mãos uma peça lendária", { 1,8,25 }, [] { return (int)std::count(G.unicos.begin(), G.unicos.end(), 1); }, "estrela", { "essencia","estrela","estrela" }, { 4,2,6 } },
        { 1, "Sem fundo", "Descer ao andar %d do Abismo", 0, { 5,25,60 }, [] { return G.abyssMax; }, "olho_vazio", { "pergaminho","nucleo","estrela" }, { 3,5,6 } },
        { 1, "O trono vazio", "Vencer o Rei Oco", 0, { 1,0,0 }, [] { return (int)(G.won || matou("rei_oco") > 0); }, "chave_oca", { "estrela","","" }, { 5,0,0 } },
        { 1, "Nunca mais uma cenoura", "Sobreviver a um coelho muito específico", 0, { 1,0,0 }, [] { return matou("coelho_sang"); }, "cenoura_ouro", { "coracao","","" }, { 2,0,0 } },
        { 2, "Sola gasta", "Andar %d passos", 0, { 2000,20000,100000 }, ct<4>, "couro", { "couro","pergaminho","estrela" }, { 6,6,2 } },
        { 2, "Gente de todo lado", "Pisar em %d cidades", 0, { 3,7,11 }, cidades, "carta", { "pergaminho","mapa_tesouro","mapa_tesouro" }, { 2,1,4 } },
        { 2, "Mapa rabiscado", "Descobrir %d lugares", 0, { 10,45,120 }, st<3>, "mapa_tesouro", { "mapa_tesouro","mapa_tesouro","estrela" }, { 1,2,3 } },
        { 2, "Cofre curioso", "Abrir %d baús", 0, { 10,80,300 }, st<2>, "chave_ferro", { "chave_ferro","mapa_tesouro","chave_ferro" }, { 3,2,10 } },
        { 2, "Estábulo cheio", "Ter %d montarias", "Ter uma montaria", { 1,5,12 }, [] { return bits(P.temMont); }, "cenoura", { "cenoura","couro","estrela" }, { 10,20,3 } },
        { 2, "Mãos calejadas", "Quebrar %d veios", 0, { 50,500,2500 }, st<1>, "min_cobre", { "bomba","bomba2","gema_bruta" }, { 8,8,20 } },
        { 2, "Paciência", "Pescar %d peixes", 0, { 5,50,200 }, st<8>, "isca", { "isca","perola","perola" }, { 15,3,12 } },
        { 2, "Dedo verde", "Fazer %d colheitas", 0, { 20,200,1000 }, st<6>, "trigo", { "semente_abobora","semente_uva","semente_estrela" }, { 6,10,6 } },
        { 3, "Quatro paredes", "Colocar %d blocos e móveis", 0, { 40,300,1200 }, st<5>, "obj:cadeira", { "madeira","tecido","cerne" }, { 60,20,40 } },
        { 3, "Vizinhança", "Completar %d amizades", "Completar uma amizade", { 1,5,15 }, amizades, "bombons", { "bombons","ramalhete","coracao" }, { 3,3,3 } },
        { 3, "Mão aberta", "Dar %d presentes", 0, { 5,40,150 }, st<13>, "ramalhete", { "bombons","perola","estrela" }, { 2,4,3 } },
        { 3, "Duas xícaras na mesa", "Começar um namoro e, um dia, casar", 0, { 1,2,0 }, namoro, "alianca", { "perfume","coracao","" }, { 2,2,0 } },
        { 3, "Palavra dada", "Cumprir %d contratos do mural", 0, { 3,30,120 }, st<12>, "carta", { "pocao_vida","essencia","estrela" }, { 4,8,3 } },
        { 3, "Bolso fundo", "Ganhar %d moedas", 0, { 1000,25000,250000 }, st<4>, "perola", { "perola","perola","estrela" }, { 1,6,6 } },
        { 3, "Costas largas", "Carregar uma mochila de %d vagas", 0, { 60,80,100 }, [] { return invN(); }, "mochila2", { "corda","couro","tecido" }, { 6,20,30 } },
        { 3, "Quem sabe, sabe", "Somar %d níveis nos ofícios", 0, { 10,40,100 }, [] { int n = 0; for (int s : P.skill) n += s; return n; }, "pergaminho", { "essencia","coracao","coracao" }, { 2,1,3 } },
        { 3, "De sol a sol", "Viver %d dias por aqui", 0, { 7,40,150 }, [] { return G.day; }, "pao", { "pao","banquete","banquete" }, { 10,2,8 } },
        { 3, "Chão conhecido", "Cair %d vezes, e levantar", "Cair uma vez, e levantar", { 1,10,50 }, st<9>, "osso", { "pocao_vida","pocao_vida2","coracao" }, { 2,3,1 } },
        { 2, "Anjo da estrada", "Socorrer %d caravanas", "Socorrer uma caravana na estrada", { 1,8,30 }, ct<5>, "corda", { "corda","mapa_tesouro","estrela" }, { 6,2,4 } },
        { 1, "Nada pessoal", "Vencer %d duelos de estrada", "Vencer um duelo na estrada", { 1,6,20 }, ct<6>, "couro", { "pocao_forca","fragmento","coracao" }, { 3,8,2 } },
        { 2, "X marca o lugar", "Desenterrar %d tesouros", "Desenterrar um tesouro com um mapa", { 1,10,40 }, ct<7>, "mapa_tesouro", { "mapa_tesouro","gema_bruta","estrela" }, { 2,6,5 } },
        { 2, "Boa companhia", "Seguir %d enxames de vaga-lumes até o fim", "Seguir um enxame de vaga-lumes até o fim", { 1,4,12 }, ct<8>, "po_astral", { "po_astral","essencia","estrela" }, { 4,10,2 } },
        { 2, "Volta olímpica", "Ganhar ouro na corrida de %d cidades", "Ganhar ouro na corrida de uma cidade", { 1,5,11 }, [] { return corridaOuros(); }, "monta_cavalo", { "pocao_pressa","essencia","estrela" }, { 4,10,3 } },
        { 2, "Carona no vento", "Voar %d vezes pelas bocas de vento", "Voar por uma boca de vento", { 1,30,150 }, [] { return G.novas[0]; }, "pluma_vento", { "pluma_vento","min_ventalita","min_nimbita" }, { 5,10,12 } },
        { 1, "Buquê de batalha", "Colher %d rosas que nascem da luta", "Colher uma rosa nascida da luta", { 1,40,200 }, [] { return G.novas[1]; }, "petala_rubra", { "petala_rubra","min_rosalia","min_vampirita" }, { 6,10,12 } },
        { 1, "Convidado de honra", "Vencer Vharok e Valdoren", "Vencer o grifo ou o conde", { 1,2,0 }, [] { return (int)(matou("grifo") > 0) + (int)(matou("conde_rosas") > 0); }, "convite_rubro", { "essencia","coracao","" }, { 8,3,0 } },
    };
    return F;
}
int feitoDegraus(int i) { const Feito& f = feitos()[i]; int n = 0; while (n < 3 && f.meta[n] > 0) n++; return n; }
int feitoNivel(int i) { const Feito& f = feitos()[i]; const int v = f.val(), m = feitoDegraus(i); int n = 0; while (n < m && v >= f.meta[n]) n++; return std::max(n, G.feito[i] >> 4); } // o que ja foi avisado nao volta atras
int feitoPego(int i) { return G.feito[i] & 15; }
int feitoMoedas(int i, int k) { return feitoDegraus(i) == 1 ? 1500 : MOEDAS[clampT(k, 0, 2)]; }
int feitosProntos() { return prontos; }
bool feitoVale(int i) { return i < 40 || (int)G.W.towns.size() > 12 || G.feito[i]; }
static void conta() { prontos = 0; for (int i = 0; i < (int)feitos().size(); i++) prontos += feitoNivel(i) > feitoPego(i); }
int renome() { int p = 0; for (int i = 0; i < (int)feitos().size(); i++) for (int k = 0; k < feitoPego(i); k++) p += feitoDegraus(i) == 1 ? 4 : PONTOS[clampT(k, 0, 2)]; return p; }
int renomeMeta(int n) { return RENOME[clampT(n, 0, 7)]; }
int renomeNivel() { const int p = renome(); int n = 0; while (n < 7 && p >= RENOME[n + 1]) n++; return n; }
const char* renomeNome(int n) { return TITULO[clampT(n, 0, 7)]; }
bool feitoPega(int i) {
    const int k = feitoPego(i); if (k >= feitoNivel(i)) return false; const Feito& f = feitos()[i]; const int antes = renomeNivel(); G.feito[i]++; P.coins += feitoMoedas(i, k); if (f.pk[k] && f.pk[k][0]) give(mk(f.pk[k], f.pn[k])); conta(); snd::ui("coin");
    if (const int n = renomeNivel(); n > antes) { static const char* tr[8] = { "","","obj:trofeu_bronze","","obj:trofeu_prata","","obj:trofeu_ouro","" }; string s = fmt("Seu nome corre na frente: preços %d%% melhores", n * 2); if (tr[n][0]) { give(mk(tr[n])); s += ", e um troféu para a casa"; } if (n == 7) for (size_t u = 0; u < uniques.size(); u++) if (string(uniques[u].key) == "selo_lenda") { give(makeUnique((int)u)); s += ", e o selo que só uma lenda usa"; } banner(renomeNome(n), s, hex(0xffd070)); snd::ui("shrine"); }
    return true;
}
void feitosTick(float dt) {
    static float t = 0; static V3 ult; static int cam = -1; if (!G.cur || (t -= dt) > 0) return; t = 1; const float d = distXZ(P.p, ult); if (cam == G.cur->id && d < 25) G.conta[4] += (int)std::lround(d); cam = G.cur->id; ult = P.p;
    if (G.unicos.size() < uniques.size()) G.unicos.resize(uniques.size(), 0); auto marca = [](const Item& it) { if (it.ok() && it.type && it.uniq && it.uniq <= G.unicos.size()) G.unicos[it.uniq - 1] = 1; }; for (auto& it : P.inv) marca(it); for (auto& it : P.eq) marca(it);
    int novos = 0, qual = -1; for (int i = 0; i < (int)feitos().size(); i++) { const int n = feitoNivel(i); int& g = G.feito[i]; if (n > g >> 4) { novos++; qual = i; g = (g & 15) | n << 4; } } conta();
    if (novos) { avisos::noticia(novos > 1 ? fmt("%d feitos novos, com prêmio esperando no diário", novos) : string("Feito: ") + feitos()[qual].nome + ". O prêmio está no diário"); snd::ui("shrine", .7f); }
}
string falaRenome() { // o povo comenta quem ja tem nome
    const int n = renomeNivel(); if (n < 2 || !grng.chance(.05f + n * .015f)) return ""; const string t = renomeNome(n); static const char* f[] = { "Ora, se não é %s. Falaram de você hoje, na fila do pão.", "%s, em carne, osso e fuligem! Entre, entre.", "Minha sobrinha brinca de ser você. Já quebrou dois vasos.", "Disseram que você tinha três metros de altura. Fiquei com o vaso alto à toa.", "%s... Soa bem. Combina com o cheiro de carvão." };
    const char* s = f[grng.i(0, 4)]; return string(s).find("%s") != string::npos ? fmt(s, t.c_str()) : string(s);
}
