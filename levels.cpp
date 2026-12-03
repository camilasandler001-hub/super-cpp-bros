// levels.cpp - os desenhos das fases e a funcao que monta cada fase
#include "levels.h"
#include "enemies.h"

// =====================================================================
//  COMO CRIAR / EDITAR FASES:
//  Cada fase e um desenho feito com letras (14 linhas).
//  Cada letra = 1 bloco de 32x32 pixels.
//
//    #  = bloco de chao        P = jogador (inicio)
//    G  = bandeira (fim)       c = moeda      d = diamante
//    R  = rato                 S = slime rosa
//    B  = abelha               O = bola (enemy2)
//    F  = fogo (mata!)         W = agua (da pra nadar)
//    p  = planta roxa          v = planta verde   k = cacto
//    (espaco) = ar
//
//  Dicas: o jogador pula no maximo 3 blocos de altura e uns 5 de
//  distancia. Inimigos que andam precisam de um '#' embaixo deles.
//  Para adicionar uma fase nova, copie um bloco { "Nome", { ... } },
// =====================================================================

std::vector<LevelData> levels = {
        { "First Steps", {
            "                                  ",
            "                                  ",
            "                                  ",
            "                                  ",
            "                                  ",
            "                                  ",
            "                  d               ",
            "                                  ",
            "                 ####             ",
            "          c  d       c S          ",
            "         ######      #####        ",
            "  P  p         R   v       p   G  ",
            "##################################",
            "##################################",
        }},
        { "Slime Jump", {
            "                                    ",
            "                                    ",
            "                                    ",
            "                                    ",
            "                                    ",
            "                                    ",
            "                                    ",
            "                       d            ",
            "                      ###           ",
            "            c  c           S        ",
            "           ######        #####      ",
            "  P k  R          S             d G ",
            "#############   ######   ###########",
            "#############   ######   ###########",
        }},
        { "To the Top", {
            "                                    ",
            "                                    ",
            "                               d  G ",
            "                      B       ######",
            "                          S         ",
            "                     d   ###        ",
            "                    ###             ",
            "            B   c                   ",
            "               ###                  ",
            "           c                        ",
            "          ###                       ",
            "  P  v                              ",
            "########                            ",
            "########                            ",
        }},
        { "Blue Lake", {
            "                                        ",
            "                                        ",
            "                                        ",
            "                                        ",
            "                                        ",
            "                      B                 ",
            "                                        ",
            "                                        ",
            "              d              c          ",
            "             ###            ###         ",
            "  P v     c     R    c    S    c     G  ",
            "#######WWWWWWW#####WWWWW######WWW#######",
            "#######WWWcWWW#####WWdWW######WWW#######",
            "########################################",
        }},
        { "Land of Fire", {
            "                                        ",
            "                                        ",
            "                                        ",
            "                                        ",
            "                                        ",
            "                                        ",
            "                         B              ",
            "                                        ",
            "                                        ",
            "               d              d         ",
            "      c       ###      c      ##        ",
            " P        R        O      k          G  ",
            "#####FFFF####FFFFF####FFF###FFFFFF######",
            "########################################",
        }},
        { "Bee Nest", {
            "                                        ",
            "                                        ",
            "                                        ",
            "                                        ",
            "                                        ",
            "                 B                      ",
            "                                        ",
            "                                  B     ",
            "                 d                      ",
            "      c           S          d          ",
            "     ####  B   #####    B   ####        ",
            " P p            R               R     G ",
            "##########   ##########    #############",
            "##########   ##########    #############",
        }},
        { "Rat Cave", {
            "############################################",
            "                                            ",
            "                                            ",
            "          c  d  c            d R            ",
            "        ###########       ########          ",
            "                                            ",
            "     ##                ##                   ",
            "            S   O               R           ",
            "  ##################     #############      ",
            "                                            ",
            "                     ##                     ",
            " P     R      c   O        c       R  p G   ",
            "############################################",
            "############################################",
        }},
        { "The Final Challenge", {
            "                                                  ",
            "                                                  ",
            "                                                  ",
            "                                                  ",
            "                                                  ",
            "                                                  ",
            "                                      B           ",
            "                  B          d                    ",
            "                                         d        ",
            "       c                     S                    ",
            "      ####        c c      #####     c            ",
            " P          R          kS        O       R      G ",
            "######FFFF######WWWWWW#####FFFFF####   #####FF####",
            "####################################   ###########",
        }},
};

int TotalLevels() {
    return (int)levels.size();
}

void LoadLevel(Game& game, int level, bool showIntro) {
    game.blocks.clear();
    game.fires.clear();
    game.waters.clear();
    game.decors.clear();
    game.coins.clear();
    game.enemies.clear();
    game.projectiles.clear();

    Player& p = game.player;
    p.velocityY = 0;
    p.dashTimer = 0;
    p.facingRight = true;
    if (showIntro) game.levelIntroTimer = 2.2f;
    game.diamondsCollected = 0;
    game.diamondsTotal = 0;
    game.lockedMsgTimer = 0;

    // Copia o mapa e deixa todas as linhas do mesmo tamanho
    std::vector<std::string> map = levels[level - 1].map;
    size_t width = 0;
    for (auto& row : map) if (row.size() > width) width = row.size();
    for (auto& row : map) row.resize(width, ' ');
    while ((int)map.size() < MAP_ROWS) map.push_back(std::string(width, ' '));
    game.levelWidth = (float)(width * TILE);
    int cols = (int)width;

    auto at = [&](int r, int c) -> char {
        if (r < 0 || r >= MAP_ROWS || c < 0 || c >= cols) return ' ';
        return map[r][c];
    };
    auto solid = [&](int r, int c) { return at(r, c) == '#'; };

    // Inimigo de chao: anda ate a beirada ou ate uma parede
    auto groundRange = [&](int r, int c, float& minX, float& maxX) {
        int left = c, right = c;
        while (left - 1 >= 0 && !solid(r, left - 1) && solid(r + 1, left - 1)) left--;
        while (right + 1 < cols && !solid(r, right + 1) && solid(r + 1, right + 1)) right++;
        minX = (float)(left * TILE);
        maxX = (float)(right * TILE);
    };
    // Abelha: voa ate 5 blocos para cada lado (para em paredes)
    auto airRange = [&](int r, int c, float& minX, float& maxX) {
        int left = c, right = c;
        while (left - 1 >= 0 && c - left < 5 && !solid(r, left - 1)) left--;
        while (right + 1 < cols && right - c < 5 && !solid(r, right + 1)) right++;
        minX = (float)(left * TILE);
        maxX = (float)(right * TILE);
    };

    float speedBonus = (level - 1) * 6.0f; // fases finais um pouco mais rapidas

    for (int r = 0; r < MAP_ROWS; r++) {
        for (int c = 0; c < cols; c++) {
            char ch = map[r][c];
            float x = (float)(c * TILE);
            float y = (float)(r * TILE);
            float minX, maxX;
            switch (ch) {
                case '#': game.blocks.push_back({ { x, y, TILE, TILE }, !solid(r - 1, c) }); break;
                case 'F': game.fires.push_back({ { x, y, TILE, TILE }, at(r - 1, c) != 'F' }); break;
                case 'W': game.waters.push_back({ { x, y, TILE, TILE }, at(r - 1, c) != 'W' }); break;
                case 'P': p.rect.x = x; p.rect.y = y; break;
                case 'G': game.goal = { x, y - TILE, TILE, TILE * 2 }; break;
                case 'c': game.coins.push_back({ { x + 16, y + 16 }, false, false }); break;
                case 'd': game.coins.push_back({ { x + 16, y + 16 }, false, true }); game.diamondsTotal++; break;
                case 'p': case 'v': case 'k': game.decors.push_back({ { x, y }, ch }); break;
                case 'R':
                    groundRange(r, c, minX, maxX);
                    game.enemies.push_back(MakeEnemy(RAT, x, y, minX, maxX, 100.0f + speedBonus));
                    break;
                case 'S':
                    groundRange(r, c, minX, maxX);
                    game.enemies.push_back(MakeEnemy(SLIME, x, y, minX, maxX, 60.0f + speedBonus));
                    break;
                case 'O':
                    groundRange(r, c, minX, maxX);
                    game.enemies.push_back(MakeEnemy(BALL, x, y, minX, maxX, 120.0f + speedBonus));
                    break;
                case 'B':
                    airRange(r, c, minX, maxX);
                    game.enemies.push_back(MakeEnemy(BEE, x, y, minX, maxX, 90.0f + speedBonus));
                    break;
                default: break;
            }
        }
    }
}

void StartNewGame(Game& game) {
    game.player = Player();
    game.score = 0;
    game.lives = 5;
    game.currentLevel = 1;
    game.gameWon = false;
    game.gameOver = false;
    game.camera.offset = { SCREEN_W / 2.0f, SCREEN_H / 2.0f };
    game.camera.zoom = 1.0f;
    LoadLevel(game, 1, true);
}