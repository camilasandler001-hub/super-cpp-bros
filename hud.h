// hud.h - textos, painel de pontos/vidas e telas de fim
#pragma once
#include "types.h"
#include "assets.h"

void DrawTextNice(Font font, const char* text, float x, float y, float size, Color color);
void DrawTextCentered(Font font, const char* text, float centerX, float y, float size, Color color);

void DrawHUD(const Game& game, const Assets& a);      // painel + nome da fase
void DrawGameOver(const Game& game, const Assets& a);
void DrawWin(const Game& game, const Assets& a);
