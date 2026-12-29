# Forge & Chill

*Minere. Forje. Funda. Volte para jantar.*

Jogo de mineração, forja e batalha para PC, num mundo 3D visto de cima com acabamento de pixel art. É fantasia sombria, mas com casa, horta e taverna esperando no fim do dia.

![A Vila Brasa à noite, com as janelas acesas](prints/2-vila-brasa-a-noite.webp)

## Jogar

1. Baixe o [ForgeAndChill-windows.zip](https://github.com/ddmelo0104/forge-and-chill/raw/main/dist/ForgeAndChill-windows.zip) e extraia numa pasta.
2. Abra o `ForgeAndChill.exe`. Não precisa instalar nada.
3. Se aparecer "O Windows protegeu o computador", clique em "Mais informações" e em "Executar assim mesmo". O aviso vem porque o jogo não tem assinatura digital.

Precisa de Windows 10 ou 11 (64 bits) e vídeo com OpenGL 3.3. Controles, dicas e a pasta das jornadas salvas estão no [LEIA-ME](dist/LEIA-ME.txt).

## O que tem no jogo

- **Mundo:** 9 regiões, cada uma com cidade, guardião e coisas só dela, três camadas de cavernas e um Abismo sem fim.
- **Forja:** 31 metais, cada um com seu traço, dois por peça. Há reforja, joias e 36 lendários.
- **Fusão:** duas peças viram uma, que junta os traços e as habilidades delas.
- **Combate:** 16 tipos de arma com habilidade própria, mais de 100 criaturas e 15 chefes, alguns bem escondidos.
- **Vida na superfície:** casa para construir, plantação, pesca, cozinha, moradores com rotina, clima e eventos.

| | |
|---|---|
| ![Casa construída ao entardecer](prints/1-casa-construida-ao-entardecer.webp) | ![Luta no Véu de Cristal](prints/3-luta-no-veu-de-cristal.webp) |
| ![Ignaroth, guardião das Terras de Cinza](prints/4-chefe-ignaroth.webp) | ![Fusão de duas armas](prints/6-fusao-de-armas.webp) |
| ![A Mina-Escola](prints/5-mina-escola.webp) | ![Cratera Estelar à noite](prints/7-cratera-estelar.webp) |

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

Versão 1.2, testada no Linux e no Wine. Ainda não rodou num Windows com placa de vídeo de verdade nem com um controle de videogame físico.

## Créditos

Modelos, texturas, sons e música são gerados por código, dentro do jogo.

- [raylib 5.5](https://github.com/raysan5/raylib), licença zlib. A cópia daqui tem uma mudança: a captura de tela e o gravador de GIF estão desligados em `config.h`.
- Fontes Jersey 10, Jacquard 12, Jacquard 24 e Silkscreen, sob a SIL Open Font License. As licenças estão em `third_party/fonts`.
