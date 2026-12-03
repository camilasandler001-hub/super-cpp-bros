// enemies.h - slime, abelha, rato e bola
#pragma once
#include "types.h"

Enemy MakeEnemy(int type, float x, float y, float minX, float maxX, float speed);
void KillEnemy(Enemy& e);

// Move os inimigos e checa se encostaram no jogador.
// Retorna true se o jogador levou dano.
bool UpdateEnemies(Game& game, float dt);
