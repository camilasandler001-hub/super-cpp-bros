// draw.cpp - desenho de tudo que aparece dentro da fase
#include "draw.h"
#include <cmath>

void DrawTex(Texture2D t, Rectangle dst, Color tint, Color fallback) {
    if (t.id > 0) DrawTexturePro(t, { 0, 0, (float)t.width, (float)t.height }, dst, { 0, 0 }, 0.0f, tint);
    else DrawRectangleRec(dst, fallback);
}

void UpdateGameCamera(Game& game) {
    float camX = game.player.rect.x + game.player.rect.width / 2;
    if (camX < SCREEN_W / 2.0f) camX = SCREEN_W / 2.0f;
    if (camX > game.levelWidth - SCREEN_W / 2.0f) camX = game.levelWidth - SCREEN_W / 2.0f;
    if (game.levelWidth < SCREEN_W) camX = SCREEN_W / 2.0f;
    game.camera.target = { camX, SCREEN_H / 2.0f };
}

void DrawBackground(const Game& game, const Assets& a) {
    if (a.bg.id == 0) return;
    // o fundo anda mais devagar que a fase (parallax)
    float scroll = fmodf((game.camera.target.x - SCREEN_W / 2.0f) * 0.3f, (float)SCREEN_W);
    for (int i = 0; i < 2; i++) {
        DrawTexturePro(a.bg, { 0, 0, (float)a.bg.width, (float)a.bg.height },
                       { -scroll + i * SCREEN_W, 0, (float)SCREEN_W, (float)SCREEN_H }, { 0, 0 }, 0.0f, WHITE);
    }
}

static void DrawEnemies(const Game& game, const Assets& a, bool frameA) {
    for (const auto& enemy : game.enemies) {
        if (!enemy.active) continue;

        Texture2D t = a.slime;
        if (enemy.type == SLIME) {
            if (enemy.dead) t = a.slimeDead;
            else if (enemy.rect.y < enemy.baseY) t = a.slimeJump2; // no ar
            else if (enemy.timer > 0) t = a.slimeJump1;            // amassado
            else t = a.slime;
        }
        else if (enemy.type == BEE)  t = enemy.dead ? a.beeDead : (frameA ? a.beeFly1 : a.beeFly2);
        else if (enemy.type == RAT)  t = enemy.dead ? a.ratDead : (frameA ? a.ratWalk1 : a.ratWalk2);
        else if (enemy.type == BALL) t = enemy.dead ? a.ballDead : a.ball;

        Color tint = enemy.dead ? Fade(WHITE, enemy.deadTimer / 0.8f) : WHITE; // dead vai sumindo
        if (t.id > 0) {
            // Os sprites olham para a esquerda: vira quando anda para a direita
            float dir = (enemy.speed >= 0) ? -1.0f : 1.0f;
            DrawTexturePro(t, { 0, 0, (float)t.width * dir, (float)t.height }, enemy.rect, { 0, 0 }, 0.0f, tint);
        } else {
            DrawRectangleRec(enemy.rect, enemy.dead ? GRAY : PURPLE);
        }
    }
}

static void DrawPlayer(const Game& game, const Assets& a) {
    const Player& p = game.player;

    // pisca quando acabou de levar dano
    if (p.hurtTimer > 0 && ((int)(p.hurtTimer * 10)) % 2 == 0) return;

    Texture2D t = a.playerIdle;
    if (!p.isGrounded) t = a.playerJump;
    else if (p.isMoving) t = (p.animFrame == 1) ? a.playerWalk1 : a.playerWalk2;

    Rectangle dst = p.rect;
    if (p.dashTimer > 0) { dst.height = 20; dst.y += 12; }

    Color tint = (p.dashTimer > 0) ? SKYBLUE : WHITE;
    if (t.id > 0) {
        float dir = p.facingRight ? 1.0f : -1.0f;
        DrawTexturePro(t, { 0, 0, (float)t.width * dir, (float)t.height }, dst, { 0, 0 }, 0.0f, tint);
    } else {
        DrawRectangleRec(dst, RED);
    }
}

void DrawWorld(const Game& game, const Assets& a) {
    bool frameA    = ((int)(game.worldTime / 0.15f) % 2) == 0; // animacao rapida
    bool slowFrame = ((int)(game.worldTime / 0.4f) % 2) == 0;  // animacao lenta

    BeginMode2D(game.camera);

    // Plantas
    for (const auto& d : game.decors) {
        Texture2D t = (d.kind == 'p') ? a.plantPurple : (d.kind == 'v') ? a.plantGreen : a.cactus;
        DrawTex(t, { d.pos.x, d.pos.y, TILE, TILE }, WHITE, BLANK);
    }

    // Blocos
    for (const auto& b : game.blocks) {
        Texture2D t = (b.isTop || a.tileWall.id == 0) ? a.tile : a.tileWall;
        DrawTex(t, b.rect, WHITE, DARKGREEN);
    }

    // Moedas (balancando)
    for (const auto& coin : game.coins) {
        if (coin.collected) continue;
        float bob = sinf(game.worldTime * 4.0f + coin.pos.x * 0.05f) * 3.0f;
        Texture2D t = coin.isDiamond ? a.diamond : a.coin;
        float size = coin.isDiamond ? 34.0f : 24.0f; // diamante maior
        if (t.id > 0) DrawTex(t, { coin.pos.x - size / 2, coin.pos.y - size / 2 + bob, size, size }, WHITE, GOLD);
        else DrawCircleV({ coin.pos.x, coin.pos.y + bob }, 10, coin.isDiamond ? RED : GOLD);
    }

    // Bandeira
    // Bandeira fica apagada ate pegar os 2 diamantes
    bool unlocked = game.diamondsCollected >= game.diamondsTotal;
    DrawTex(a.goal, game.goal, unlocked ? WHITE : Fade(WHITE, 0.35f), GREEN);

    DrawEnemies(game, a, frameA);

    // Tiros
    for (const auto& proj : game.projectiles) {
        if (proj.active) DrawTex(a.projectile, proj.rect, WHITE, YELLOW);
    }

    DrawPlayer(game, a);

    // Agua e fogo por cima (o jogador parece estar DENTRO deles)
    Color waterColor = { 100, 205, 230, 255 };
    for (const auto& w : game.waters) {
        if (w.isSurface) DrawTex(slowFrame ? a.water1 : a.water2, w.rect, Fade(WHITE, 0.8f), Fade(waterColor, 0.7f));
        else DrawRectangleRec(w.rect, Fade(waterColor, 0.7f));
    }
    Color fireColor = { 230, 100, 20, 255 };
    for (const auto& f : game.fires) {
        if (f.isSurface) DrawTex(frameA ? a.fire1 : a.fire2, f.rect, WHITE, fireColor);
        else DrawRectangleRec(f.rect, fireColor);
    }

    EndMode2D();
}