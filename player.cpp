// player.cpp - tudo que o jogador faz
#include "player.h"
#include "enemies.h"
#include <cmath>

const float GRAVITY = 800.0f;
const float JUMP_FORCE = -420.0f;
const float BASE_SPEED = 240.0f;

bool UpdatePlayer(Game& game, float dt) {
    Player& p = game.player;

    if (p.dashCooldown > 0) p.dashCooldown -= dt;
    if (p.hurtTimer > 0) p.hurtTimer -= dt;

    // Esta na agua?
    p.inWater = false;
    Vector2 center = { p.rect.x + p.rect.width / 2, p.rect.y + p.rect.height / 2 };
    for (const auto& w : game.waters) {
        if (CheckCollisionPointRec(center, w.rect)) { p.inWater = true; break; }
    }

    // Dash (Shift ou X)
    if ((IsKeyPressed(KEY_LEFT_SHIFT) || IsKeyPressed(KEY_X)) && p.dashCooldown <= 0 && p.dashTimer <= 0) {
        p.dashTimer = 0.18f;
        p.dashCooldown = 0.8f;
    }

    // ---------- Movimento horizontal ----------
    p.isMoving = false;
    float speed = (p.dashTimer > 0) ? BASE_SPEED * 2.6f : BASE_SPEED;
    if (p.inWater) speed *= 0.6f;
    float dx = 0.0f;

    if (p.dashTimer > 0) {
        p.dashTimer -= dt;
        dx = (p.facingRight ? 1.0f : -1.0f) * speed * dt;
        p.isMoving = true;
    } else {
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) { dx += speed * dt; p.facingRight = true;  p.isMoving = true; }
        if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) { dx -= speed * dt; p.facingRight = false; p.isMoving = true; }
    }

    p.rect.x += dx;
    if (p.rect.x < 0) p.rect.x = 0;
    if (p.rect.x + p.rect.width > game.levelWidth) p.rect.x = game.levelWidth - p.rect.width;

    // Colisao com paredes (lados)
    for (const auto& b : game.blocks) {
        if (CheckCollisionRecs(p.rect, b.rect)) {
            if (dx > 0) p.rect.x = b.rect.x - p.rect.width;
            else if (dx < 0) p.rect.x = b.rect.x + b.rect.width;
        }
    }

    // Animacao de passos
    if (p.isMoving && p.isGrounded) {
        p.animTimer += dt;
        if (p.animTimer >= 0.12f) { p.animTimer = 0.0f; p.animFrame = (p.animFrame + 1) % 2; }
    } else {
        p.animFrame = 0;
    }

    // ---------- Pulo / Nado ----------
    bool jumpPressed = IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP);
    bool jumpHeld    = IsKeyDown(KEY_SPACE)    || IsKeyDown(KEY_W)    || IsKeyDown(KEY_UP);

    if (p.inWater) {
        if (jumpPressed) p.velocityY = -260.0f; // bracada pra cima
    } else {
        if (jumpPressed && p.isGrounded) { p.velocityY = JUMP_FORCE; p.isGrounded = false; }
        if (p.velocityY < 0 && !jumpHeld) p.velocityY += GRAVITY * 1.5f * dt; // pulo fluido
    }

    // ---------- Gravidade e colisao vertical ----------
    if (p.dashTimer <= 0) {
        if (p.inWater) {
            p.velocityY += GRAVITY * 0.35f * dt;
            if (p.velocityY > 90.0f) p.velocityY = 90.0f; // afunda devagar
        } else {
            p.velocityY += GRAVITY * dt;
        }
        p.rect.y += p.velocityY * dt;
        p.isGrounded = false;

        for (const auto& b : game.blocks) {
            if (CheckCollisionRecs(p.rect, b.rect)) {
                if (p.velocityY > 0) {          // caindo: pisa no bloco
                    p.rect.y = b.rect.y - p.rect.height;
                    p.velocityY = 0;
                    p.isGrounded = true;
                } else if (p.velocityY < 0) {   // subindo: bate a cabeca
                    p.rect.y = b.rect.y + b.rect.height;
                    p.velocityY = 0;
                }
            }
        }
    }

    // ---------- Morreu? ----------
    if (p.rect.y > SCREEN_H) return true; // caiu no buraco

    for (const auto& f : game.fires) {
        Rectangle hot = { f.rect.x + 4, f.rect.y + 10, f.rect.width - 8, f.rect.height - 10 };
        if (CheckCollisionRecs(p.rect, hot)) return true; // encostou no fogo
    }
    return false;
}

void UpdateProjectiles(Game& game, float dt) {
    Player& p = game.player;

    // Atirar (F ou Z)
    if (IsKeyPressed(KEY_F) || IsKeyPressed(KEY_Z)) {
        float dir = p.facingRight ? 1.0f : -1.0f;
        Projectile proj = { { p.rect.x + (p.facingRight ? 32 : -12), p.rect.y + 10, 16, 12 }, 500.0f * dir, true, 0.0f };
        game.projectiles.push_back(proj);
    }

    for (auto& proj : game.projectiles) {
        if (!proj.active) continue;
        proj.rect.x += proj.speed * dt;
        proj.traveled += fabsf(proj.speed * dt);
        if (proj.traveled > SHOT_RANGE) proj.active = false; // tiro curto
        if (proj.rect.x < 0 || proj.rect.x > game.levelWidth) proj.active = false;

        // bate na parede
        for (const auto& b : game.blocks) {
            if (CheckCollisionRecs(proj.rect, b.rect)) { proj.active = false; break; }
        }
        if (!proj.active) continue;

        // acerta inimigo
        for (auto& enemy : game.enemies) {
            if (enemy.active && !enemy.dead && CheckCollisionRecs(proj.rect, enemy.rect)) {
                KillEnemy(enemy);
                proj.active = false;
                game.score += 50;
                break;
            }
        }
    }
}

void CollectCoins(Game& game) {
    for (auto& coin : game.coins) {
        float radius = coin.isDiamond ? 16.0f : 12.0f;
        if (!coin.collected && CheckCollisionCircleRec(coin.pos, radius, game.player.rect)) {
            coin.collected = true;
            if (coin.isDiamond) {
                game.diamondsCollected++; // precisa de 2 para passar de fase
                game.score += 50;
            } else {
                game.score += 10;         // moeda = pontos
            }
        }
    }
}