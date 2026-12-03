// hud.cpp - tudo que e texto ou fica "por cima" da tela
#include "hud.h"
#include "levels.h"
#include "draw.h"

// Texto com contorno e sombra
void DrawTextNice(Font font, const char* text, float x, float y, float size, Color color) {
    float spacing = size / 10.0f;
    float o = (size >= 30) ? 3.0f : 2.0f; // grossura do contorno
    Color outline = { 30, 20, 40, 255 };

    DrawTextEx(font, text, { x + o, y + o + 1 }, size, spacing, Fade(BLACK, 0.5f)); // sombra
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            DrawTextEx(font, text, { x + dx * o, y + dy * o }, size, spacing, outline); // contorno
        }
    }
    DrawTextEx(font, text, { x, y }, size, spacing, color);
}

void DrawTextCentered(Font font, const char* text, float centerX, float y, float size, Color color) {
    Vector2 m = MeasureTextEx(font, text, size, size / 10.0f);
    DrawTextNice(font, text, centerX - m.x / 2.0f, y, size, color);
}

void DrawHUD(const Game& game, const Assets& a) {
    Font f = a.font;

    // Painel: fase, pontos e vidas
    DrawRectangleRounded({ 8, 8, 250, 92 }, 0.25f, 8, Fade(BLACK, 0.45f));

    // Diamantes: 0/2
    DrawTex(a.diamond, { 150, 42, 26, 26 }, WHITE, RED);
    Color dColor = (game.diamondsCollected >= game.diamondsTotal) ? Color{ 120, 255, 120, 255 } : WHITE;
    DrawTextNice(f, TextFormat("%d/%d", game.diamondsCollected, game.diamondsTotal), 182, 46, 20, dColor);
    DrawTextNice(f, TextFormat("LEVEL %d/%d", game.currentLevel, TotalLevels()), 20, 16, 20, WHITE);

    DrawTex(a.coin, { 18, 44, 22, 22 }, WHITE, GOLD);
    DrawTextNice(f, TextFormat("%05d", game.score), 48, 46, 20, GOLD);

    for (int i = 0; i < game.lives; i++) {
        DrawTex(a.playerIdle, { 18.0f + i * 26.0f, 70, 22, 22 }, WHITE, RED);
    }

    // Nome da fase no canto direito
    const char* name = levels[game.currentLevel - 1].name;
    Vector2 nameSize = MeasureTextEx(f, name, 20, 2);
    DrawTextNice(f, name, SCREEN_W - nameSize.x - 16, 16, 20, { 255, 230, 150, 255 });

    // Controles
    DrawTextCentered(f, "WASD move   SPACE jump/swim   F shoot   SHIFT dash",
                     SCREEN_W / 2.0f, SCREEN_H - 24, 10, Fade(WHITE, 0.9f));

    // Aviso quando encosta na bandeira sem os diamantes
    if (game.lockedMsgTimer > 0) {
        DrawTextCentered(f, "Collect both diamonds to finish!", SCREEN_W / 2.0f, 110, 20, { 255, 120, 120, 255 });
    }

    // Nome grande quando a fase comeca
    float t = game.levelIntroTimer;
    if (t > 0) {
        float alpha = t > 1.7f ? (2.2f - t) / 0.5f : t < 0.5f ? t / 0.5f : 1.0f;
        DrawRectangle(0, 150, SCREEN_W, 110, Fade(BLACK, 0.45f * alpha));
        DrawTextCentered(f, TextFormat("LEVEL %d", game.currentLevel), SCREEN_W / 2.0f, 160, 40, Fade(GOLD, alpha));
        DrawTextCentered(f, name, SCREEN_W / 2.0f, 212, 30, Fade(WHITE, alpha));
    }
}

void DrawGameOver(const Game& game, const Assets& a) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.7f));
    DrawTextCentered(a.font, "GAME OVER", SCREEN_W / 2.0f, 150, 60, { 255, 80, 80, 255 });
    DrawTextCentered(a.font, TextFormat("Score: %d", game.score), SCREEN_W / 2.0f, 235, 30, GOLD);
    DrawTextCentered(a.font, "Press R to try again", SCREEN_W / 2.0f, 290, 20, WHITE);
}

void DrawWin(const Game& game, const Assets& a) {
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, Fade(BLACK, 0.7f));
    DrawTextCentered(a.font, "YOU WIN!", SCREEN_W / 2.0f, 140, 60, { 120, 255, 120, 255 });
    DrawTextCentered(a.font, TextFormat("Final score: %d", game.score), SCREEN_W / 2.0f, 230, 30, GOLD);
    DrawTextCentered(a.font, "Press R to play again", SCREEN_W / 2.0f, 290, 20, WHITE);
}