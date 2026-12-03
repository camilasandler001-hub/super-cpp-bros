// player.h - jogador, tiro e moedas
#pragma once
#include "types.h"

// Movimento, pulo, nado e dash. Retorna true se caiu no buraco ou no fogo.
bool UpdatePlayer(Game& game, float dt);

// Tiros do jogador (cria, move e acerta inimigos)
void UpdateProjectiles(Game& game, float dt);

// Pega moedas e diamantes
void CollectCoins(Game& game);
