// draw.h - desenha o mundo (fundo, blocos, inimigos, jogador...)
#pragma once
#include "types.h"
#include "assets.h"

// Desenha uma imagem dentro de um retangulo (se a imagem nao existir, desenha uma cor)
void DrawTex(Texture2D t, Rectangle dst, Color tint, Color fallback);

void UpdateGameCamera(Game& game);                     // camera segue o jogador
void DrawBackground(const Game& game, const Assets& a); // fundo com parallax
void DrawWorld(const Game& game, const Assets& a);      // tudo da fase
