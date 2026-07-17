# Tic Tac Toe — Console Mini Game (C++)

A console-based Tic Tac Toe game written in C++, built to demonstrate core programming concepts: 2D arrays, loops, conditional logic, and functions.

## Features

- **Dynamic board display** — the 3x3 grid is redrawn after every move
- **Two game modes**
  - Two Player (X vs O)
  - Single Player (X vs Computer, which picks a random valid open cell)
- **Input validation** — rejects out-of-range positions, already-taken cells, and non-numeric input
- **Win detection** — checks all 3 rows, 3 columns, and both diagonals
- **Draw detection** — declares a draw when the board fills with no winner
- **Replay option** — play as many rounds as you like without restarting the program

## Project Structure

```
tic_tac_toe/
├── main.cpp     # Full game source (single file)
└── README.md
```

## Requirements

- Any C++ compiler supporting C++11 or later (g++, clang++, MSVC, etc.)

## How to Compile & Run

**Linux / macOS:**
```bash
g++ -std=c++11 -o tictactoe main.cpp
./tictactoe
```

**Windows (MinGW):**
```bash
g++ -std=c++11 -o tictactoe.exe main.cpp
tictactoe.exe
```

## How to Play

1. Choose a mode: Two Player or vs Computer.
2. Positions are numbered 1–9, mapped left-to-right, top-to-bottom:
   ```
    1 | 2 | 3
   ---+---+---
    4 | 5 | 6
   ---+---+---
    7 | 8 | 9
   ```
3. Player X always moves first. Enter a number to place your mark in that cell.
4. The board redraws after every move.
5. The game announces a winner or a draw, then asks if you'd like to play again.

## Design Notes

- The board is a `char board[3][3]` 2D array; `EMPTY`, `PLAYER_X`, and `PLAYER_O` are the only three cell states.
- `positionToRowCol()` converts the human-friendly 1–9 numbering into array indices, keeping the rest of the logic array-based.
- `checkWin()` loops through rows and columns, then explicitly checks both diagonals — a common, easy-to-follow approach for a fixed 3x3 board.
- The computer's move (`getComputerMove`) just picks random valid cells; it doesn't try to block or win strategically, which keeps the code simple and beginner-friendly. See "Possible Extensions" below if you want to improve it.
- Input reading is guarded against invalid types and premature end-of-input, so the program can't get stuck in an infinite loop.

## Possible Extensions

- Add a smarter computer opponent (e.g., minimax algorithm for unbeatable AI)
- Track and display a running score across multiple rounds
- Support different board sizes (e.g., 4x4 or 5x5 with a "connect 4 in a row" rule)
- Add colored terminal output for X, O, and win highlighting
- Build a second game mode (e.g., Snake) in the same project, selectable from a start-up menu

## License

Free to use and modify for learning or coursework purposes.
