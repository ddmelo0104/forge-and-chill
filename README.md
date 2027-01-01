# Forge & Chill

*Minere. Forje. Funda. Volte para jantar.*

Jogo de mineração, forja e batalha para PC, num mundo 3D visto de cima com acabamento de pixel art. É fantasia sombria, mas com casa, horta e taverna esperando no fim do dia.

![Lumieira, a capital, ao anoitecer](prints/1-lumieira-ao-anoitecer.webp)

## Jogar

1. Baixe o [ForgeAndChill-windows.zip](https://github.com/ddmelo0104/forge-and-chill/raw/main/dist/ForgeAndChill-windows.zip) e extraia numa pasta.
2. Abra o `ForgeAndChill.exe`. Não precisa instalar nada.
3. Se aparecer "O Windows protegeu o computador", clique em "Mais informações" e em "Executar assim mesmo". O aviso vem porque o jogo não tem assinatura digital.

Precisa de Windows 10 ou 11 (64 bits) e vídeo com OpenGL 3.3. Controles, dicas e a pasta das jornadas salvas estão no [LEIA-ME](dist/LEIA-ME.txt).

## O que tem no jogo

- **Personagem:** a criação acontece numa oficina, com o herói grande na tela para girar, ver em movimento e provar armas. Dá para mudar a aparência durante a jornada.
- **Mundo:** 12 regiões, das colinas da Vila Brasa às Ilhas Partidas, que flutuam sobre as nuvens, e ao Jardim Carmesim, onde nunca amanhece. São 13 cidades, com uma capital no centro, três camadas de cavernas e um Abismo sem fim.
- **Forja:** 80 metais, cada um com cor, brilho e traço próprios, dois por peça. Há reforja, joias, encomendas dos moradores e 55 lendários.
- **Fusão:** duas peças viram uma, que junta os traços e as habilidades delas. O nome da peça nova é você quem escolhe.
- **Armas de chefe:** cada chefe solta um material próprio, que só na bigorna vira uma de suas armas únicas.
- **Combate:** 26 tipos de arma com habilidade própria, esquiva perfeita, mais de 130 criaturas, 18 chefes, alguns bem escondidos, e uma arena de rodadas sem fim.
- **Masmorras:** entradas que se erguem do chão enquanto você anda, sempre diferentes e à altura do seu equipamento, com emboscadas, enigmas e um guardião. Outras, fixas, ficam entre as ruínas espalhadas pelo mapa.
- **Cozinha livre:** junte de três a seis ingredientes quaisquer, e cada mistura sai com nome e efeitos próprios.
- **Estrada:** 16 montarias e corridas em volta das cidades, caravanas para salvar, duelistas, menestrel, ferreira ambulante, dados e mapas do tesouro.
- **Vida:** casa para construir, plantação, pesca, moradores com rotina, romance e casamento, clima, festivais e noites de vaga-lumes.
- **Menu livre:** F1 abre um menu com tudo liberado, de itens e viagens a clima e chefes, e guarda antes uma cópia da jornada.

| | |
|---|---|
| ![Altavela, nas Ilhas Partidas, com o mar de nuvens por baixo](prints/16-ilhas-partidas.webp) | ![Candeia, no Jardim Carmesim](prints/17-jardim-carmesim.webp) |
| ![Vharok, o Grifo da Tormenta](prints/18-grifo-da-tormenta.webp) | ![Valdoren, o Conde das Rosas](prints/19-conde-das-rosas.webp) |
| ![Criação de personagem na oficina](prints/14-criacao-de-personagem.webp) | ![Andar, golpear com o espadão e rolar](prints/15-movimentos.webp) |
| ![Ninhal, a cidade nas árvores, à noite](prints/2-ninhal-a-noite.webp) | ![Caravana cercada na estrada](prints/3-caravana-na-estrada.webp) |
| ![Ignaroth, guardião das Terras de Cinza](prints/4-chefe-ignaroth.webp) | ![Arena da guilda](prints/5-arena-da-guilda.webp) |
| ![Fusão de duas armas](prints/6-fusao-de-armas.webp) | ![Casamento na praça da Vila Brasa](prints/7-casamento-na-vila-brasa.webp) |
| ![Entrada de masmorra se montando, pedra por pedra](prints/10-entrada-de-masmorra.webp) | ![Guardião no fundo da masmorra](prints/11-guardiao-de-masmorra.webp) |
| ![Ruínas e masmorras fixas em quatro regiões](prints/12-ruinas-pelo-mapa.webp) | ![Algumas das armas de chefe](prints/13-armas-de-chefe.webp) |
| ![Noite dos Vaga-lumes](prints/8-noite-dos-vaga-lumes.webp) | ![Casa construída ao entardecer](prints/9-casa-construida-ao-entardecer.webp) |

## Compilar

O jogo é feito em C++17 com a raylib 5.5, que já vem na pasta `third_party`. No Ubuntu 24.04:

```bash
sudo apt install g++ g++-mingw-w64-x86-64-posix libgl-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

```bash
tools/build_raylib.sh
```

```bash
./build.sh win -O2
```

O jogo para Windows sai em `build/ForgeAndChill.exe`. Com `./build.sh linux` sai a versão para Linux, em `build/forge-and-chill`.

As [notas do projeto](NOTAS.md) explicam a arquitetura e os testes. Elas contam segredos do jogo.

## Estado

Versão 1.7, testada no Linux e no Wine. Ainda não rodou num Windows com placa de vídeo de verdade nem com um controle de videogame físico.

## Créditos

Modelos, texturas, sons e música são gerados por código, dentro do jogo.

- [raylib 5.5](https://github.com/raysan5/raylib), licença zlib. A cópia daqui tem uma mudança: a captura de tela e o gravador de GIF estão desligados em `config.h`.
- Fontes Jersey 10, Jacquard 12, Jacquard 24 e Silkscreen, sob a SIL Open Font License. As licenças estão em `third_party/fonts`.
