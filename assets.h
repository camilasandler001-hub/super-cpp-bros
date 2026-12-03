// assets.h - imagens e fonte do jogo
#pragma once
#include "raylib.h"

struct Assets {
    Font font;
    bool customFont;

    // Cenario
    Texture2D bg, tile, tileWall, coin, diamond, goal, projectile;
    Texture2D fire1, fire2, water1, water2;
    Texture2D plantPurple, plantGreen, cactus;

    // Jogador
    Texture2D playerIdle, playerWalk1, playerWalk2, playerJump;

    // Inimigos
    Texture2D slime, slimeJump1, slimeJump2, slimeDead;
    Texture2D beeFly1, beeFly2, beeDead;
    Texture2D ratWalk1, ratWalk2, ratDead;
    Texture2D ball, ballDead;
};

Assets LoadAssets();
void UnloadAssets(Assets& a);
