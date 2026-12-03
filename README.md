# 🎮 Ultimate Game Console

A terminal-based **multi-game engine written in C++**, built as the course project for **DS2005 – Object Oriented Programming** (CSE Data Science, VIT Pune).

One login, 15 games, and persistent per-player scores, using only the C++ standard library and the Windows Console API.

---

## ✨ Features

- 🔐 **Login & registration** – accounts stored in a local text file
- 💾 **Persistent scores** – each player's latest score per game is saved automatically
- 🧩 **Modular design** – every game is its own class with a header (`include/`) and implementation (`src/`)
- 🕹️ **15 games** – from turn-based puzzles to real-time arcade classics

## 🎲 Games

| # | Game | Type | Mode |
|---|------|------|------|
| 1 | Tic Tac Toe | Turn-based | vs Bot / 2-Player |
| 2 | Rock Paper Scissors | Turn-based | vs Computer |
| 3 | Hangman | Word | Single player |
| 4 | Card Guessing | Luck | Single player |
| 5 | Word Scramble | Word | Single player |
| 6 | Tetris | Real-time | Single player |
| 7 | Flappy Bird | Real-time | Single player |
| 8 | Snake | Real-time | Single player |
| 9 | Pong | Real-time | 2-Player |
| 10 | Breakout | Real-time | Single player |
| 11 | Doodle Jump | Real-time | Single player |
| 12 | Space Invaders | Real-time | Single player |
| 13 | Othello | Turn-based | vs Computer |
| 14 | 2048 | Puzzle | Single player |
| 15 | Sudoku | Puzzle | Easy / Medium / Hard |

---

## 🧠 OOP Concepts Demonstrated

| Concept | Example |
|---|---|
| Classes, objects & encapsulation | Every game keeps its board and score `private`, exposes `play()` |
| Constructors & destructors | `FlappyBird` restores the console buffer in its destructor |
| Function overloading | `tic_tac_toe::play(char)` (multiplayer) vs `play()` (bot) |
| Static members | `Auth::readAllLines()`, `static const int SIZE` in Othello / 2048 |
| Friend class | `Tetromino` grants `Tetris` access to its private shapes |
| Multiple inheritance | `r_p_s : public Rock, Paper, Scissor` |
| Composition | `Tetris` contains an array of 5 `Tetromino` objects |
| STL | `vector`, `pair`, `string`, `stringstream` |
| File handling | `ifstream` / `ofstream` with `ios::app` and `ios::trunc` on `auth.txt` |
| Recursion | Backtracking solver in Sudoku |

---

## 📁 Project Structure

```
CP/
├── main.cpp            # Entry point – login, menu, score saving
├── include/            # Class declarations
│   ├── Auth.h
│   ├── tic_tac_toe.h   r_p_s.h   hangman.h   cardGuessing.h   scramble.h
│   ├── Tetris.h        Flappy_Bird.h   snake.h   pong.h
│   ├── Breakout.h      DoodleJump.h    SpaceInvaders.h
│   └── Othello.h       Game2048.h      Sudoku.h
├── src/                # Class implementations (one .cpp per game + Tetromino.cpp)
├── auth.txt            # User data (must exist before first run)
└── README.md
```

---

## ⚙️ Requirements

- **g++** with C++17 support (MinGW-w64 on Windows)
- **Windows** is required for the real-time games (Tetris, Flappy Bird, Snake, Pong, Breakout, Doodle Jump, Space Invaders), which use `windows.h` / `conio.h`

## 🚀 Build & Run

**1. Create an empty data file (first time only):**
```
type nul > auth.txt        # Windows CMD
```

**2. Compile:**
```
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o main.exe
```
> In plain CMD, which doesn't expand `src/*.cpp`, use PowerShell or Git Bash, or list the files manually.

**3. Run:**
```
main.exe
```

---

## 🎮 Controls

| Game | Controls |
|---|---|
| Pong | `W`/`S` – Player 1 · `↑`/`↓` – Player 2 · first to 5 wins |
| Snake | Arrow keys |
| Flappy Bird | `SPACE` to flap |
| Tetris | `←`/`→` move · `↓` soft drop · `SPACE` rotate |
| Tic Tac Toe | Enter position `1–9` |
| Others | Follow on-screen prompts |

`ESC` exits any real-time game. Quitting a game returns `-1`, and no score is saved.

---

## 💾 Data Format

Each line of `auth.txt` stores one user:
```
username|password|Game:score,Game:score,...
```
Playing a game again replaces that game's previous score.

> ⚠️ Passwords are stored in plain text. This is a learning project; don't reuse real passwords.

---

## 🔭 Future Scope

- Abstract `Game` base class with `virtual int play() = 0` for runtime polymorphism
- Generic `Board<T>` class template shared by grid games
- Custom exception classes for login and file errors
- Leaderboard using `map` / `priority_queue`
- Password hashing and a cross-platform console layer

## 👥 Team

| Name | Roll No. |
|---|---|
| | |

*DS2005 Object Oriented Programming · Vishwakarma Institute of Technology, Pune · 2026-27*
