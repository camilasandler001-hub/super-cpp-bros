# Super C++ Bros - Ultimate Edition

A 2D platformer game made in **C++** with **[raylib](https://www.raylib.com/)**.

Run, jump, swim and shoot through **8 levels**. Collect the **2 diamonds** in each level to unlock the flag!

## Levels
1. First Steps
2. Slime Jump
3. To the Top
4. Blue Lake (water — you can swim)
5. Land of Fire (don't touch the fire!)
6. Bee Nest
7. Rat Cave
8. The Final Challenge

## Controls
| Key | Action |
|---|---|
| A / D or Arrows | Move |
| Space / W / Up | Jump / Swim |
| F or Z | Shoot |
| Shift or X | Dash |
| R | Restart |

## Rules
- Collect **both diamonds** to unlock the flag and go to the next level.
- Coins = 10 points, diamonds = 50 points, defeating an enemy = 50–60 points.
- You have 5 lives. Falling in a hole, touching fire or getting hit by an enemy costs 1 life.

## How to build (macOS)
Install raylib with Homebrew:
```
brew install raylib
```
Then, inside the project folder:
```
g++ *.cpp -o jogo -I/opt/homebrew/include -L/opt/homebrew/lib -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo && ./jogo
```

## Code structure
| File | What it does |
|---|---|
| `main.cpp` | Opens the window and runs the game loop |
| `types.h` | All the structs (Player, Enemy, Coin, Game...) |
| `assets.h/.cpp` | Loads and unloads images |
| `levels.h/.cpp` | The 8 levels, drawn with letters |
| `player.h/.cpp` | Movement, jump, swim, dash, shooting, coins |
| `enemies.h/.cpp` | Slime, bee, rat and ball behavior |
| `draw.h/.cpp` | Draws the world |
| `hud.h/.cpp` | Score, lives, diamonds and text screens |

## Made with help from AI
I used an AI agent (Claude) to help fix bugs, design the levels and organize the code.
