// Nomes de RPG para as pecas: saem do tipo da arma base e do metal dela. A fusao oferece varios e o jogador escolhe.
// Marca de genero antes de cada palavra: m, f, p (feminino plural).
#include "data.h"
#include <cstring>

struct NTipo { int t; const char* subs, * fins; };
static const NTipo nTipos[] = {
    { 0, "fLâmina|mGume|fEspada|mFio|fGuardiã|mCorte", "ffenda|mgume|mlume|mfio" },
    { 1, "mEspadão|mTalho|fSentença|mCarrasco|fRuína|mColosso", "mtalho|fruína|mbrado|fqueda" },
    { 2, "fPresa|mEspinho|fFarpa|mFerrão|fAdaga|mBeijo", "fpresa|ffarpa|mespinho|mdente" },
    { 3, "mMachado|mTalho|fFenda|mLenhador|mCarrasco|fPartilha", "mtalho|fracha|ffenda|mcorte" },
    { 4, "mMartelo|mMalho|fQueda|mVeredito|mPunho|fBigorna", "mbaque|mmalho|fqueda|mbrado" },
    { 5, "fLança|fHaste|mRisco|fAgulha|mEspeto|fSentinela", "fhaste|ffarpa|mrisco|fponta" },
    { 6, "fFoice|fCeifa|fColheita|mCrescente|mCeifador|fDespedida", "fceifa|fcurva|flua|mfim" },
    { 7, "fKatana|mFio|fPétala|mSopro|mSilêncio|fBrisa", "mfio|mcorte|msopro|flâmina" },
    { 8, "mMangual|mGiro|fEstrela|mBadalo|fCorrente|mCometa", "mgiro|mbrado|mbadalo|festrela" },
    { 9, "mArco|mVoo|fCorda|mHorizonte|fSeta|mFalcão", "mvoo|fseta|fcorda|fpluma" },
    { 10, "fBesta|mVirote|mEstalo|fMordida|mGatilho|fVíbora", "mvirote|mestalo|fseta|fmordida" },
    { 11, "mCajado|mCetro|mRamo|mVerbo|fBengala|mFarol", "mverbo|mcetro|mramo|mfarol" },
    { 12, "mGrimório|mVerso|fPágina|mCódice|fEscritura|mTomo", "mverso|fletra|mverbo|mtomo" },
    { 13, "mChakram|mAro|fRoda|fÓrbita|mAnel|fAuréola", "mgiro|froda|mdisco|flua" },
    { 14, "fManopla|mPunho|fGarra|fMão|mMurro|fForja", "mpunho|fgarra|mmurro|fmão" },
    { 15, "mChicote|mLaço|fCauda|fSerpente|mAçoite|fVíbora", "mlaço|fcauda|fvíbora|mnó" },
    { 16, "pGêmeas|pIrmãs|fDupla|pPresas|mPar|pAsas", "pfarpas|ppresas|plâminas|mpar" },
    { 17, "fAlabarda|fHaste|mBico|fVigia|mPenacho|fMeia-Lua", "fhaste|mtalho|mbico|fvigia" },
    { 18, "mFlorete|fAgulha|mFerrão|fEstocada|fCortesia|mDuelo", "fponta|mrisco|mferrão|mduelo" },
    { 19, "mEscudo|fMuralha|mBaluarte|fGuarda|mBroquel|fPorta", "fguarda|mmuro|fcasca|fporta" },
    { 20, "fPicareta|mBico|mVeio|fCavadeira", "mbico|mveio|fracha" },
    { 21, "fMachadinha|mLenhador|fLasca|mTalho", "flasca|fracha|mtalho" },
    { 22, "fVara|mAnzol|fIsca|fPaciência", "ffisga|flinha|mbrejo" },
    { 23, "fEnxada|fColheita|mSulco|fSemente", "msulco|fterra|mbroto" },
    { 24, "fMarreta|mMalho|mEstrondo|fQueda", "mbaque|mmalho|fracha" },
    { 30, "mElmo|fCoroa|mCapacete|fFronte|mSemblante", "ffronte|fcoroa|fcrista" },
    { 31, "mPeitoral|fCouraça|mManto|fCarapaça|mBastião", "fcasca|mmuro|mmanto" },
    { 32, "pBotas|pPassadas|mPasso|fTrilha|pPegadas", "mpasso|ftrilha|msalto" },
    { 33, "mAnel|mSelo|fAliança|mElo|fPromessa", "mselo|mlaço|mlume" },
    { 34, "mAmuleto|mTalismã|mColar|fRelíquia|mCoração", "mlume|mselo|fconta" },
    { 35, "fLanterna|fChama|mFarol|fVigília|mLume", "mlume|mfarol|fchama" },
    { 50, "mBacamarte|mTrovão|mEstouro|fBoca|mCanhão|mRugido", "mtrovão|mbrado|fboca|mrugido" },
    { 51, "fLira|fCanção|mAcorde|fBalada|mCanto|fSerenata", "mcanto|fcorda|fcantiga|fvoz" },
    { 52, "fÂncora|mPeso|mNaufrágio|fCorrente|mGancho|fAmarra", "mpeso|mgancho|fmaré|mfundo" },
    { 53, "mLeque|fBrisa|mSopro|fPluma|mVendaval|fDança", "fbrisa|fpluma|msopro|fdança" },
    { 54, "mCutelo|mTalho|fFome|fFatia|mBanquete|mAçougue", "mtalho|mnaco|fmordida|ffome" },
    { 55, "mEstandarte|fBandeira|mBrado|fVigília|mJuramento|fMarcha", "mbrado|mvéu|fmarcha|fvigília" },
};
struct NMetal { const char* key, * raiz, * adj, * ep; };
static const NMetal nMetais[] = {
    { "cobre", "Cupri", "Acobreado/Acobreada|Caloroso/Calorosa", "da Primeira Mão|do Lar Antigo|das Moedas Perdidas" },
    { "estanho", "Estani", "Brando/Branda|Andarilho/Andarilha", "do Mercador Sorridente|da Promessa Leve|do Soldadinho" },
    { "ferro", "Ferri", "Férreo/Férrea|Teimoso/Teimosa", "do Velho Ferreiro|da Muralha Caída|dos Homens Comuns" },
    { "ambar", "Ambari", "Dourado/Dourada|Adormecido/Adormecida", "da Seiva Antiga|do Sol Preso|da Abelha Eterna" },
    { "fungita", "Fungi", "Esporado/Esporada|Viçoso/Viçosa", "do Jardim Podre|dos Mil Esporos|da Caverna Viva" },
    { "prata", "Argenti", "Argênteo/Argêntea|Imaculado/Imaculada", "da Meia-Lua|do Espelho Quebrado|dos Mortos Quietos" },
    { "ouro", "Auri", "Áureo/Áurea|Avarento/Avarenta", "do Rei Falido|da Cobiça|do Tesouro Maldito" },
    { "toxinita", "Toxi", "Peçonhento/Peçonhenta|Tóxico/Tóxica", "da Víbora|do Brejo Fundo|do Cálice Verde" },
    { "coralina", "Corali", "Marinho/Marinha|Salgado/Salgada", "da Maré Cantante|do Recife|da Sereia Rouca" },
    { "ossalita", "Ossi", "Descarnado/Descarnada|Ancestral/Ancestral", "do Colosso Morto|dos Ossos Frios|do Último Osso" },
    { "fulgurita", "Fulguri", "Fulminante/Fulminante|Trovejante/Trovejante", "do Raio Rancoroso|da Areia Partida|do Trovão Seco" },
    { "gelidita", "Geli", "Gélido/Gélida|Congelante/Congelante", "do Inverno Longo|da Nevasca Muda|do Lago Branco" },
    { "mitril", "Mitri", "Veloz/Veloz|Lendário/Lendária", "dos Anões Zangados|do Vento Alto|da Pluma de Prata" },
    { "ignita", "Igni", "Incandescente/Incandescente|Ardente/Ardente", "da Brasa Viva|do Vulcão Manso|da Vigília Acesa" },
    { "obsidiana", "Obsidi", "Vítreo/Vítrea|Negro/Negra", "do Vidro Negro|da Memória Queimada|do Espelho Escuro" },
    { "solarita", "Soli", "Solar/Solar|Radiante/Radiante", "do Meio-Dia|da Tarde Eterna|do Sol Teimoso" },
    { "lunarita", "Luni", "Lunar/Lunar|Prateado/Prateada", "da Lua Cheia|da Meia-Noite|da Última Lua" },
    { "hemalita", "Hemo", "Sangrento/Sangrenta|Rubro/Rubra", "do Coração Faminto|da Veia Aberta|do Pacto Rubro" },
    { "umbrita", "Umbri", "Sombrio/Sombria|Umbroso/Umbrosa", "da Sombra Solta|do Breu|do Quarto Vazio" },
    { "ecoita", "Eco", "Ressonante/Ressonante|Repetido/Repetida", "do Eco Perdido|da Segunda Voz|do Vale Oco" },
    { "astralita", "Astri", "Astral/Astral|Estrelado/Estrelada", "da Estrela Caída|do Céu Partido|das Constelações" },
    { "gravitita", "Gravi", "Pesado/Pesada|Inclinado/Inclinada", "do Peso do Mundo|da Queda Lenta|do Horizonte Torto" },
    { "runita", "Runi", "Rúnico/Rúnica|Cifrado/Cifrada", "da Língua Morta|das Sete Runas|do Escriba Louco" },
    { "adamantina", "Adamanti", "Inquebrável/Inquebrável|Adamantino/Adamantina", "das Três Forjas|da Montanha Surda|do Juízo Final" },
    { "aetherita", "Eteri", "Etéreo/Etérea|Flutuante/Flutuante", "do Vento Preso|da Nuvem Alta|do Céu Sem Chão" },
    { "draconio", "Draco", "Dracônico/Dracônica|Escamado/Escamada", "do Dragão Teimoso|da Escama Rubra|do Ninho em Chamas" },
    { "cronita", "Crono", "Atemporal/Atemporal|Antecipado/Antecipada", "da Hora Errada|do Relógio Parado|de Ontem e Amanhã" },
    { "caosita", "Caoti", "Caótico/Caótica|Insano/Insana", "da Moeda no Ar|do Riso Torto|das Mil Faces" },
    { "oricalco", "Orica", "Soberano/Soberana|Harmonioso/Harmoniosa", "da Cidade Afundada|dos Sete Reis|da Coroa Inteira" },
    { "abissalita", "Abissi", "Abissal/Abissal|Insondável/Insondável", "do Olhar de Volta|do Fundo Sem Fundo|da Última Escada" },
    { "primordial", "Primi", "Primordial/Primordial|Primevo/Primeva", "da Primeira Brasa|do Começo de Tudo|da Grande Forja" },
    { "pirita", "Piri", "Faiscante/Faiscante|Tolo/Tola", "do Ouro Falso|da Faísca|do Tolo Esperto" },
    { "malaquita", "Malaqui", "Verdejante/Verdejante|Listrado/Listrada", "da Primavera Enterrada|dos Anéis Verdes|do Musgo Velho" },
    { "grafita", "Grafi", "Riscado/Riscada|Cinzento/Cinzenta", "do Aprendiz|do Primeiro Risco|da Carta Queimada" },
    { "niquel", "Nique", "Enfeitiçado/Enfeitiçada|Travesso/Travessa", "do Mineiro Enganado|do Duende Velho|do Quase Cobre" },
    { "magnetita", "Magne", "Magnético/Magnética|Atraente/Atraente", "do Norte Perdido|dos Mil Pregos|da Bússola Louca" },
    { "cinabrio", "Cinabri", "Escarlate/Escarlate|Choroso/Chorosa", "do Pranto de Prata|do Selo Vermelho|do Alquimista" },
    { "enxofre", "Sulfuri", "Sulfuroso/Sulfurosa|Explosivo/Explosiva", "do Pavio Curto|da Fumaça Amarela|do Último Aviso" },
    { "rodocrosita", "Rodo", "Rosado/Rosada|Apaixonado/Apaixonada", "do Bem-Querer|da Rosa de Pedra|do Beijo Tardio" },
    { "turquesa", "Turqui", "Desértico/Desértica|Sedento/Sedenta", "do Oásis Falso|da Miragem|do Deserto Azul" },
    { "lapis", "Lazuli", "Arcano/Arcana|Noturno/Noturna", "da Madrugada|do Mago Falido|do Céu Moído" },
    { "bismuto", "Bismu", "Iridescente/Iridescente|Labiríntico/Labiríntica", "da Escada Infinita|do Labirinto|das Sete Cores" },
    { "cobalto", "Cobalti", "Azulado/Azulada|Zombeteiro/Zombeteira", "do Duende Azul|do Bolso Furado|da Mina Risonha" },
    { "jade", "Jadi", "Sereno/Serena|Imperial/Imperial", "do Monge Quieto|da Folha Fria|do Dragão de Jade" },
    { "cerejita", "Cereji", "Florido/Florida|Perfumado/Perfumada", "das Cerejeiras|da Raiz que Chora|da Última Pétala" },
    { "nacarita", "Nacari", "Perolado/Perolada|Paciente/Paciente", "da Ostra Teimosa|da Pérola Negra|dos Mil Anos" },
    { "fluorita", "Fluori", "Cambiante/Cambiante|Violeta/Violeta", "das Duas Cores|da Noite Verde|do Olhar Furtivo" },
    { "titanio", "Titani", "Titânico/Titânica|Colossal/Colossal", "do Gigante Dormente|do Titã|da Montanha Andante" },
    { "fatuita", "Fatui", "Errante/Errante|Fátuo/Fátua", "do Fogo Azul|da Luz Errada|do Viajante Perdido" },
    { "nectarita", "Necta", "Melado/Melada|Zumbidor/Zumbidora", "da Colmeia|do Enxame Dourado|da Última Flor" },
    { "auroralita", "Aurora", "Boreal/Boreal|Dançante/Dançante", "da Noite Polar|do Véu do Norte|da Aurora Esquecida" },
    { "espectrita", "Espectri", "Espectral/Espectral|Translúcido/Translúcida", "do Outro Lado|da Alma Penada|do Hóspede Invisível" },
    { "meteorita", "Meteo", "Cadente/Cadente|Apressado/Apressada", "da Cratera|do Céu em Queda|da Estrela Raivosa" },
    { "tempestita", "Tempesti", "Tempestuoso/Tempestuosa|Elétrico/Elétrica", "da Tempestade|dos Sete Trovões|do Olho do Furacão" },
    { "magmatita", "Magma", "Derretido/Derretida|Vulcânico/Vulcânica", "do Rio de Fogo|da Casca Fina|do Vulcão Zangado" },
    { "radiolita", "Radi", "Luminoso/Luminosa|Insone/Insone", "da Luz sem Sono|do Brilho Doente|do Quarto Verde" },
    { "prismalita", "Prismi", "Prismático/Prismática|Multicor/Multicor", "do Arco-Íris Partido|das Sete Luzes|do Prisma" },
    { "vorpalita", "Vorpa", "Vorpal/Vorpal|Implacável/Implacável", "do Corte Perfeito|da Cabeça Rolada|do Silêncio Fino" },
    { "nebulita", "Nebuli", "Nebuloso/Nebulosa|Sideral/Sideral", "do Berço de Estrelas|da Nebulosa|da Poeira Cósmica" },
    { "celestium", "Celesti", "Celestial/Celestial|Sagrado/Sagrada", "do Julgamento|da Consciência Leve|do Anjo Cansado" },
    { "infernita", "Inferni", "Infernal/Infernal|Profano/Profana", "do Andar de Baixo|do Pacto Vencido|das Nove Fornalhas" },
    { "gaiana", "Gaia", "Telúrico/Telúrica|Pulsante/Pulsante", "do Coração da Terra|da Montanha Viva|da Mãe Pedra" },
    { "singularita", "Singu", "Impossível/Impossível|Faminto/Faminta", "do Ponto Sem Volta|da Luz Engolida|do Fim do Mapa" },
    { "eternium", "Eterni", "Eterno/Eterna|Infinito/Infinita", "do Último Metal|da Eternidade|do Fim e do Começo" },
};
static const char* nGerais = "fPromessa|mJuramento|mLamento|fVigília|fHerança|fFúria|mSussurro|fSaudade|fRuína|mPresságio|fCanção|mDestino|fPalavra|mSegredo|fVingança|mPranto|fMisericórdia|mOrgulho|fTormenta|fMemória";

static vector<string> parte(const char* s, char sep = '|') { vector<string> v; string a; for (; *s; s++) if (*s == sep) { v.push_back(a); a.clear(); } else a += *s; v.push_back(a); return v; }
static bool fimE(const string& s, const char* f) { const size_t n = strlen(f); return s.size() >= n && !s.compare(s.size() - n, n, f); }
static string plural(const string& s) { if (fimE(s, "vel")) return s.substr(0, s.size() - 3) + "veis"; if (fimE(s, "el")) return s.substr(0, s.size() - 2) + "éis"; if (fimE(s, "il")) return s.substr(0, s.size() - 2) + "is"; if (fimE(s, "al")) return s.substr(0, s.size() - 2) + "ais"; if (fimE(s, "r") || fimE(s, "z")) return s + "es"; return s + "s"; }
static string concorda(const string& par, char g) { const vector<string> v = parte(par.c_str(), '/'); const string& s = g == 'm' ? v[0] : v.back(); return g == 'p' ? plural(s) : s; }
static string cunha(const string& raiz, const string& fim) { if ((fim[0] == 'r' || fim[0] == 's') && fim.size() > 1) return raiz + fim[0] + fim; if (raiz.back() == fim[0]) return raiz + fim.substr(1); return raiz + fim; }
// adjetivo do prefixo de acordo com a peca: Botas Pesadas, Laminas Gemeas Velozes, Elmo Pesado
string nomeAdj(int t, const char* m, const char* f) { return t == W_GEMEAS || t == E_BOTAS ? plural(f) : string(wdef(t).fem ? f : m); }

vector<string> nomesDaPeca(const Item& it, u32 seed, int n) {
    vector<string> out; if (!it.type || !it.m1 || it.m1 > METALS) return out; const int t = it.type - 1; const string& mk = metals[it.m1 - 1].key; const NTipo* T = &nTipos[0]; for (auto& q : nTipos) if (q.t == t) T = &q; const NMetal* M = &nMetais[2]; for (auto& q : nMetais) if (mk == q.key) M = &q;
    const vector<string> S = parte(T->subs), F = parte(T->fins), A = parte(M->adj), E = parte(M->ep), Gg = parte(nGerais); Rng r(seed ^ 0x5bd1e995u); const int ord[6] = { 1, 3, 4, 0, 1, 2 }; auto um = [&](const vector<string>& v) -> const string& { return v[r.i(0, (int)v.size() - 1)]; };
    for (int i = 0, tent = 0; (int)out.size() < n && tent < n * 40; tent++) { const int p = ord[i % 6]; string s; if (p == 0) { const string& a = um(S); s = a.substr(1) + " " + concorda(um(A), a[0]); } else if (p == 1) s = um(S).substr(1) + " " + um(E); else if (p == 4) s = um(Gg).substr(1) + " " + um(E); else { const string& f = um(F); s = cunha(M->raiz, f.substr(1)); if (p == 3) s += string(f[0] == 'm' ? ", o " : f[0] == 'p' ? ", as " : ", a ") + concorda(um(A), f[0]); }
        if (s.size() > 38 || std::find(out.begin(), out.end(), s) != out.end()) { if (tent % 7 == 6) i++; continue; } out.push_back(s); i++; }
    return out;
}
