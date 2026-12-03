// types.h - todas as structs e constantes do jogo
#pragma once
#include "raylib.h"
#include <vector>
#include <string>

const int SCREEN_W = 800;
const int SCREEN_H = 450;
const int TILE = 32;      // tamanho de cada bloco
const int MAP_ROWS = 14;  // linhas de cada fase

// Uma fase: nome + desenho com letras
struct LevelData {
    const char* name;
    std::vector<std::string> map;
};

struct Block {
    Rectangle rect;
    bool isTop; // true = tem ar em cima (tile.png), false = terra (tile_wall1.png)
};

struct Liquid {          // usado para fogo e agua
    Rectangle rect;
    bool isSurface;      // true = primeira linha (desenha a onda)
};

struct Decor {           // plantas (nao tem colisao)
    Vector2 pos;
    char kind;
};

struct Coin {
    Vector2 pos;
    bool collected;
    bool isDiamond;
};

enum EnemyType {
    SLIME = 1, // pula e anda (enemy3.png)
    BEE   = 2, // voa em onda (enemy1_fly1/2.png)
    RAT   = 3, // anda no chao (enemy_walk1/2.png)
    BALL  = 4  // anda no chao (enemy2.png)
};

struct Enemy {
    Rectangle rect;
    float speed;
    float velocityY;
    float minX;
    float maxX;
    bool active;     // false = sumiu de vez
    int type;
    float baseY;     // chao do slime / centro do voo da abelha
    float timer;
    bool dead;       // mostrando o sprite "dead"
    float deadTimer;
};

struct Projectile {
    Rectangle rect;
    float speed;
    bool active;
    float traveled; // quanto o tiro ja andou
};

const float SHOT_RANGE = 150.0f; // alcance do tiro (uns 4-5 blocos)

struct Player {
    Rectangle rect = { 0, 0, 32, 32 };
    float velocityY = 0;
    bool isGrounded = false;
    bool isMoving = false;
    bool inWater = false;
    bool facingRight = true;
    float dashTimer = 0;
    float dashCooldown = 0;
    float animTimer = 0;
    int animFrame = 0;
    float hurtTimer = 0;
};

// Tudo que existe no jogo fica aqui dentro
struct Game {
    Player player;

    std::vector<Block> blocks;
    std::vector<Liquid> fires;
    std::vector<Liquid> waters;
    std::vector<Decor> decors;
    std::vector<Coin> coins;
    std::vector<Enemy> enemies;
    std::vector<Projectile> projectiles;
    Rectangle goal = { 0, 0, 32, 64 };
    float levelWidth = SCREEN_W;

    int score = 0;
    int lives = 5;
    int currentLevel = 1;
    bool gameWon = false;
    bool gameOver = false;

    int diamondsCollected = 0;  // diamantes pegos nesta fase
    int diamondsTotal = 0;      // diamantes que a fase tem (2)
    float lockedMsgTimer = 0;   // mostra o aviso "pegue os diamantes"

    float worldTime = 0;        // relogio geral (animacoes)
    float levelIntroTimer = 0;  // mostra o nome da fase
    Camera2D camera = {};
};