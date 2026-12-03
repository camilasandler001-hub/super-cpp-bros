// assets.cpp - carrega e descarrega as imagens da pasta assets
#include "assets.h"

Assets LoadAssets() {
    Assets a;

    // Fonte: se existir assets/font.ttf ela e usada, senao usa a padrao
    a.customFont = FileExists("assets/font.ttf");
    if (a.customFont) a.font = LoadFontEx("assets/font.ttf", 48, 0, 0);
    else a.font = GetFontDefault();

    a.bg          = LoadTexture("assets/bg.png");
    a.tile        = LoadTexture("assets/tile.png");
    a.tileWall    = LoadTexture("assets/tile_wall1.png");
    a.coin        = LoadTexture("assets/coin.png");
    a.diamond     = LoadTexture("assets/red_diamond.png");
    a.goal        = LoadTexture("assets/goal.png");
    a.projectile  = LoadTexture("assets/projetil.png");
    a.fire1       = LoadTexture("assets/fire1.png");
    a.fire2       = LoadTexture("assets/fire2.png");
    a.water1      = LoadTexture("assets/water1.png");
    a.water2      = LoadTexture("assets/water2.png");
    a.plantPurple = LoadTexture("assets/plant.png");
    a.plantGreen  = LoadTexture("assets/plant_green.png");
    a.cactus      = LoadTexture("assets/plant_green1.png");

    a.playerIdle  = LoadTexture("assets/player_idle.png");
    a.playerWalk1 = LoadTexture("assets/player_walk1.png");
    a.playerWalk2 = LoadTexture("assets/player_walk2.png");
    a.playerJump  = LoadTexture("assets/player_jump.png");

    a.slime       = LoadTexture("assets/enemy3.png");
    a.slimeJump1  = LoadTexture("assets/enemy3_jump1.png");
    a.slimeJump2  = LoadTexture("assets/enemy3_jump2.png");
    a.slimeDead   = LoadTexture("assets/dead_enemy3.png");
    a.beeFly1     = LoadTexture("assets/enemy1_fly1.png");
    a.beeFly2     = LoadTexture("assets/enemy1_fly2.png");
    a.beeDead     = LoadTexture("assets/enemy1_dead.png");
    a.ratWalk1    = LoadTexture("assets/enemy_walk1.png");
    a.ratWalk2    = LoadTexture("assets/enemy_walk2.png");
    a.ratDead     = LoadTexture("assets/enemy_dead.png");
    a.ball        = LoadTexture("assets/enemy2.png");
    a.ballDead    = LoadTexture("assets/enemy2_dead.png");

    return a;
}

void UnloadAssets(Assets& a) {
    Texture2D all[] = {
        a.bg, a.tile, a.tileWall, a.coin, a.diamond, a.goal, a.projectile,
        a.fire1, a.fire2, a.water1, a.water2, a.plantPurple, a.plantGreen, a.cactus,
        a.playerIdle, a.playerWalk1, a.playerWalk2, a.playerJump,
        a.slime, a.slimeJump1, a.slimeJump2, a.slimeDead,
        a.beeFly1, a.beeFly2, a.beeDead,
        a.ratWalk1, a.ratWalk2, a.ratDead, a.ball, a.ballDead
    };
    for (auto& t : all) UnloadTexture(t);
    if (a.customFont) UnloadFont(a.font);
}
