# Xonix with Login and Leaderboard

A Data Structures course project: a Xonix-style territory-capture game in C++ and SFML, wrapped in a small game system with user accounts, a menu, a game-over screen and a persistent top-10 leaderboard built on a min-heap.

## Gameplay

- Move your cursor out from the safe border and draw a trail across the open field.
- When you get back to safe ground, the area you enclosed (with no enemy inside) is filled and becomes yours. Each tile you claim is worth a point.
- Four enemies bounce around the open field. If one touches your trail, or you cross your own trail, the round ends.

## Features

- **Accounts**: register and log in; accounts are stored in `users.txt`
- **Game states**: Login → Menu → Game → Game Over → High Scores, driven by a simple state machine in `GameManager`
- **Flood fill** to claim enclosed regions (recursive `drop` on the grid)
- **Leaderboard**: top 10 players kept in a fixed-size **min-heap** (`LeaderBoard.h`). A new score only enters if it beats the current minimum at the root; scores accumulate per player and are saved to `scores.txt`
- Restart or return to the menu from the game-over screen

## Controls

| Input | Action |
|---|---|
| Arrow keys | Move |
| `S` or click **Start Game** | Start a round |
| Click **HighScores** | Show the leaderboard |
| `Esc` | Clear the board and restart (in game) / back to menu (from the leaderboard) |

## Data structures used

| Structure | Where | Why |
|---|---|---|
| Min-heap (array-based) | `LeaderBoard.h` | O(log n) insert/replace while keeping only the top 10 |
| 2D grid array | `XonixGame` | Board state: empty, wall, trail |
| Recursive flood fill | `XonixGame::drop` | Mark regions reachable by enemies; everything else is captured |
| File-backed records | `UserManager`, `Leaderboard` | Persist accounts and scores between runs |

## Tech stack

C++17 · SFML 2.5+ · CMake or Visual Studio

## Build and run

Install SFML (`sudo apt install libsfml-dev` on Ubuntu, `brew install sfml` on macOS), then:

```bash
cmake -S . -B build
cmake --build build
cd build && ./xonix
```

CMake copies the images, fonts and save files next to the executable. Log in with the demo account `demo` / `demo123`, or register a new one.

**Visual Studio**: open `DataStructuresProject/DataStructuresProject.sln` and run.

## Project structure

```
DataStructuresProject/DataStructuresProject/
├── main.cpp           Entry point
├── GameManager.*      Window and state machine
├── UserManager.*      Login / register screen and account file
├── User.*             Account record
├── XonixGame.*        Board, player, enemies, flood fill, scoring
├── Menu.*, GameOver.* Screens
├── LeaderBoard.h      Min-heap leaderboard
├── images/            Tiles, enemy sprite, font
├── users.txt          Accounts (demo data)
└── scores.txt         Saved leaderboard
```
