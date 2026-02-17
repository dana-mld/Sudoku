# Console Sudoku (C++)

A Windows console-based Sudoku game implemented in C++.

## Features
- Random puzzle generation
- 3 difficulty levels
- Backtracking solver
- Hint system
- Undo 
- Colored console interface
## Algorithm

The solver uses recursive backtracking:

1. Identify empty cells
2. Try values 1–9
3. Check row, column, and 3x3 constraints
4. Backtrack on failure

Puzzle generation:
- Randomly fills diagonal submatrices
- Solves the full board
- Removes symmetric cells based on difficulty

## Technologies
- C++
- Windows console API (SetConsoleCursorPosition, SetConsoleTextAttribute)

## How to Run
Compile with a Windows-compatible compiler (MinGW / MSVC):

g++ sudoku.cpp -o sudoku.exe
./sudoku.exe

Note: Works only on Windows because it uses <windows.h> and <conio.h>.
## Screenshots

### Start Menu
![Start Menu](screenshots/menu.png)

### Gameplay
![Gameplay](screenshots/game.png)

### Messages 
![Solved](screenshots/congrats.png)
![Failed](screenshots/gameOver.png)
