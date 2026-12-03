// main.cpp - abre a janela e roda o jogo
#include "raylib.h"
#include "types.h"
#include "assets.h"
#include "levels.h"
#include "player.h"
#include "enemies.h"
#include "draw.h"
#include "hud.h"

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "Super C++ Bros - Ultimate Edition");
    SetTargetFPS(60);

    Assets assets = LoadAssets();
    Game game;
    StartNewGame(game);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f; // evita "teletransporte" se o jogo travar
        game.worldTime += dt;
        if (game.levelIntroTimer > 0) game.levelIntroTimer -= dt;
        if (game.lockedMsgTimer > 0) game.lockedMsgTimer -= dt;

        // ---------- ATUALIZAR ----------
        if (!game.gameWon && !game.gameOver) {
            bool died = UpdatePlayer(game, dt);
            UpdateProjectiles(game, dt);
            CollectCoins(game);
            if (UpdateEnemies(game, dt)) died = true;

            if (died) {
                game.lives--;
                game.player.hurtTimer = 1.2f; // pisca e fica invencivel um pouco
                if (game.lives <= 0) game.gameOver = true;
                else LoadLevel(game, game.currentLevel, false);
            }
            else if (CheckCollisionRecs(game.player.rect, game.goal)) {
                if (game.diamondsCollected < game.diamondsTotal) {
                    game.lockedMsgTimer = 1.5f; // bandeira trancada: falta diamante
                }
                else if (game.currentLevel < TotalLevels()) {
                    game.currentLevel++;
                    game.score += 100;
                    LoadLevel(game, game.currentLevel, true);
                } else {
                    game.gameWon = true;
                }
            }
        }
        else if (IsKeyPressed(KEY_R)) {
            StartNewGame(game);
        }

        UpdateGameCamera(game);

        // ---------- DESENHAR ----------
        BeginDrawing();
        ClearBackground(SKYBLUE);
        DrawBackground(game, assets);

        if (game.gameOver)     DrawGameOver(game, assets);
        else if (game.gameWon) DrawWin(game, assets);
        else {
            DrawWorld(game, assets);
            DrawHUD(game, assets);
        }

        EndDrawing();
    }

    UnloadAssets(assets);
    CloseWindow();
    return 0;
}