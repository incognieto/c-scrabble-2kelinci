# 🎯 Scrabble — Console-Based Word Game

> A terminal-based implementation of the classic Scrabble board game, built in C as a final project (*Tugas Besar*) for the Algorithms and Data Structures course.

---

## 👥 Team

**Tim 2Kelinci**

| Name | Student ID |
|------|-----------|
| Farras Ahmad Rasyid | 231524006 |
| Nieto Salim Maula | 231524019 |

> There is no specific task division in this team — all features were developed collaboratively.

---

## 📖 About the Project

This project is a **console-based Scrabble game** written in the **C programming language**. It faithfully implements the core rules of the classic Scrabble board game, including a 15×15 game board, letter tile management, premium squares, word validation against a built-in dictionary, and a score system.

The game supports two human players (P1 vs P2) competing in turns on a shared board displayed in the terminal.

---

## ✨ Features

- **Interactive Menu System** — Navigate using arrow keys through a multi-level menu (Main Menu → Start Game, Highscores, Guide, Credits, Exit).
- **15×15 Game Board** — Rendered in the terminal, complete with premium squares:
  - `W` — Triple Word Score
  - `#` — Double Word Score
  - `$` — Triple Letter Score
  - `*` — Double Letter Score
  - `!` — Center star square (doubles first word score)
- **Player Rack (7 Letters)** — Each player holds up to 7 letter tiles, drawn randomly with a balanced vowel/consonant ratio.
- **Word Validation** — All played words are verified against a large English dictionary (`data/Dictionary.txt`).
- **Turn Timer** — A countdown timer (using POSIX threads via `pthread`) enforces a time limit per turn based on difficulty level:
  - Easy: 120 seconds
  - Medium: 60 seconds
  - Hard: 30 seconds
- **Difficulty Levels** — Players can choose Easy, Medium, or Hard before the game starts.
- **Letter Scoring** — Standard Scrabble letter point values:
  | Points | Letters |
  |--------|---------|
  | 1 | A, E, I, L, N, O, R, S, T, U |
  | 2 | D, G |
  | 3 | B, C, M, P |
  | 4 | F, H, V, W, Y |
  | 5 | K |
  | 8 | J, X |
  | 10 | Q, Z |
- **Premium Square Bonuses** — Letter and word multipliers are applied during scoring.
- **Skip / Reshuffle Turn** — A player can skip their turn (`Y`), reshuffle their rack (`U`), or pull back placed letters and retry (`Y` at cancel prompt).
- **Highscore System** — Game results (player name, score, and date/time) are saved to `data/new_score.txt` and displayed in a leaderboard sorted by history or score.
- **In-Game Guide** — A detailed game guide page is accessible from the main menu, including official Scrabble rules and expert tips.
- **Credits Screen** — Displays team information within the game.

---

## 🗂️ Project Structure

```
A6_2Kelinci_Scrabble/
│
├── main.c              # Entry point — menu navigation and game flow
│
├── src/
│   ├── header.h        # All struct definitions, global variables, and function declarations
│   └── header.c        # All function implementations (~1800 lines)
│
├── data/
│   ├── Dictionary.txt  # English word dictionary for word validation
│   ├── new_score.txt   # Stores accumulated player score history
│   ├── scores.txt      # Legacy score file
│   └── top_score.txt   # Stores the sorted highscore leaderboard
│
├── MAIN.exe            # Compiled executable (main game)
├── TEST.exe            # Compiled test executable
├── TEST_History.exe    # Compiled test executable for history feature
│
└── README.md           # This file
```

---

## 🛠️ How to Build

### Prerequisites

- **GCC** (MinGW recommended on Windows)
- **pthreads** library for Windows (e.g., `winpthreads` bundled with MinGW-w64)

### Compile

```bash
gcc main.c src/header.c -o MAIN -lpthread -lm
```

### Run

```bash
./MAIN
```

> **Note:** The game must be run from the project root directory so that the `data/` folder paths resolve correctly.

---

## 🎮 How to Play

1. Launch the executable.
2. From the **Main Menu**, navigate with the **↑ / ↓ arrow keys** and press **Enter** to select.
3. Choose **Start Game → New Game → P1 VS P2**.
4. Select a difficulty level and enter player names.
5. On each turn:
   - The current player's rack is displayed.
   - Press **Enter any character except Y/U/X** to start placing letters on the board.
   - Enter the letter, row, and column when prompted.
   - Continue placing more letters or submit your word.
   - Type `Y` to skip your turn, `U` to reshuffle your rack and skip, or `X` to return to the menu.
6. Words are validated against the dictionary; invalid plays are rejected and the turn restarts.
7. The game ends when all tiles are exhausted or both players have skipped 6 consecutive turns each.
8. The winner is announced and scores are saved automatically.

---

## 📊 Data Persistence

Score records are stored in plain text format in the `data/` directory:

```
<PlayerName>#<Rank>#<Score>#<Date and Time>
```

Example:
```
Farras#1#320#Thursday, 08 05 2026 (19:30:00)
```

The highscore list is sorted in descending order and saved to `data/top_score.txt` after every game.

---

## 📚 References

- Official Scrabble Game Rules (Hasbro)
- POSIX Threads (`pthread`) documentation
- English Scrabble Dictionary

---

## 📝 Notes

- The **P1 vs COM** (Player vs Computer) mode is currently listed in the menu but is **not yet implemented** (`SOON`).
- The **Continue** (resume saved game) option is also planned but **not yet implemented** (`SOON`).
- The game is designed for **Windows** (`windows.h`, `conio.h`, `cls` system calls) and is not cross-platform without modification.
