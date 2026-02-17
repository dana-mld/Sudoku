# Console Sudoku (C++)

A Windows console-based Sudoku game implemented in C++.

## Features
- Random puzzle generation
- 3 difficulty levels
- Backtracking solver
- Hint system
- Undo 
- Colored console interface

## Technologies
- C++
- Windows console API (SetConsoleCursorPosition, SetConsoleTextAttribute)

## How to Run
Compile with a Windows-compatible compiler (MinGW / MSVC):

g++ sudoku.cpp -o sudoku.exe
./sudoku.exe

Note: Works only on Windows because it uses <windows.h> and <conio.h>.
