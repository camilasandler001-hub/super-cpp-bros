// levels.h - fases do jogo
#pragma once
#include "types.h"

extern std::vector<LevelData> levels;

int TotalLevels();
void LoadLevel(Game& game, int level, bool showIntro); // monta a fase a partir das letras
void StartNewGame(Game& game);                         // volta para a fase 1 com 5 vidas
