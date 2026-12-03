// enemies.cpp - comportamento de cada inimigo
#include "enemies.h"
#include <cmath>

Enemy MakeEnemy(int type, float x, float y, float minX, float maxX, float speed) {
    Enemy e;
    e.rect = { x, y, 32, 32 };
    e.speed = speed;
    e.velocityY = 0.0f;
    e.minX = minX;
    e.maxX = maxX;
    e.active = true;
    e.type = type;
    e.baseY = y;
    e.timer = 0.0f;
    e.dead = false;
    e.deadTimer = 0.0f;
    return e;
}

// Mata o inimigo: ele mostra o sprite dead antes de sumir
void KillEnemy(Enemy& e) {
    e.dead = true;
    e.deadTimer = 0.8f;
    e.velocityY = 0.0f;
}

bool UpdateEnemies(Game& game, float dt) {
    Player& p = game.player;
    bool playerHurt = false;

    for (auto& enemy : game.enemies) {
        if (!enemy.active) continue;

        // --- Morto: mostra sprite dead e depois some ---
        if (enemy.dead) {
            enemy.deadTimer -= dt;
            if (enemy.type == BEE) { // abelha morta cai
                enemy.velocityY += 600.0f * dt;
                enemy.rect.y += enemy.velocityY * dt;
            }
            if (enemy.deadTimer <= 0 || enemy.rect.y > SCREEN_H) enemy.active = false;
            continue;
        }

        // --- Comportamento de cada tipo ---
        if (enemy.type == SLIME) {
            bool onGround = (enemy.rect.y >= enemy.baseY);
            if (onGround && enemy.timer > 0) {
                // fica amassado no chao antes de pular
                enemy.timer -= dt;
                if (enemy.timer <= 0) enemy.velocityY = -280.0f;
            } else {
                enemy.rect.x += enemy.speed * dt;
                enemy.velocityY += 700.0f * dt;
                enemy.rect.y += enemy.velocityY * dt;
                if (enemy.rect.y >= enemy.baseY) {
                    enemy.rect.y = enemy.baseY;
                    enemy.velocityY = 0;
                    enemy.timer = 0.5f;
                }
            }
        }
        else if (enemy.type == BEE) {
            // voa de um lado pro outro fazendo uma onda
            enemy.rect.x += enemy.speed * dt;
            enemy.timer += dt;
            enemy.rect.y = enemy.baseY + sinf(enemy.timer * 3.0f) * 25.0f;
        }
        else {
            // RAT e BALL: so andam
            enemy.rect.x += enemy.speed * dt;
        }

        // Virar nas bordas
        if (enemy.rect.x <= enemy.minX) { enemy.rect.x = enemy.minX; enemy.speed = fabsf(enemy.speed); }
        if (enemy.rect.x >= enemy.maxX) { enemy.rect.x = enemy.maxX; enemy.speed = -fabsf(enemy.speed); }

        // --- Colisao com o jogador ---
        if (CheckCollisionRecs(p.rect, enemy.rect)) {
            bool stomp = p.velocityY > 0 && p.rect.y + p.rect.height - p.velocityY * dt <= enemy.rect.y + 12;
            if (stomp) {
                KillEnemy(enemy);
                p.velocityY = -320.0f; // quica
                game.score += 60;
            } else if (p.hurtTimer <= 0 && p.dashTimer <= 0) {
                playerHurt = true;
            }
        }
    }
    return playerHurt;
}
