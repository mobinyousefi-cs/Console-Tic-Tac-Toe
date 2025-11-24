# Console Tic-Tac-Toe in C

A clean, modular implementation of a two-player Tic-Tac-Toe game for the terminal, written in C with a focus on:

- Clear separation between **game logic** and **console UI**
- Use of **arrays** to model the board
- Robust **win/draw detection** and simple tests
- A professional project structure suitable for a GitHub portfolio

---

## Features

- 3×3 Tic-Tac-Toe board using a `Board` struct and 2D array
- Two human players (`X` and `O`) sharing the same keyboard
- Input via row/column indices (1–3)
- Detection of:
  - Three in a row
  - Three in a column
  - Three in a diagonal
  - Draw (full board, no winner)
- Replay loop: play multiple games in a single run
- Minimal test program for the core game logic

---

## Project Structure

```
console-tic-tac-toe/
├─ src/
│  ├─ main.c      # Entry point, main game loop
│  ├─ game.c      # Board representation and game rules
│  └─ ui.c        # Console input/output helpers
├─ include/
│  ├─ game.h      # Game API: Board, GameState, move/eval functions
│  └─ ui.h        # UI API: printing board, prompts
├─ tests/
│  └─ test_game.c # Simple tests for the evaluation logic
├─ Makefile       # Build rules for app and tests
├─ README.md      # This file
├─ LICENSE        # MIT license
└─ .gitignore     # Ignore build artifacts
```

---

## Build & Run

### Prerequisites

- C compiler supporting C11 (e.g. `gcc`, `clang`)
- `make` (for the provided `Makefile`)

### Build the game

```bash
make
```

### Run the game

```bash
make run
# or
./bin/tictactoe
```

---

## Running Tests

```bash
make test
./bin/test_game
```

---

## Example Interaction

```
Player X, enter your move as 'row col' (1-3 1-3):
...
Player O, enter your move...
...
Player X wins!
```

---

## License

Released under the MIT License.
