# Project Tic-Tac-Toe

A menu-driven, two-player console Tic-Tac-Toe game built in C as part of the **FOCP-I (C Programming) Mini Project**.

## Team Members
* **Tilak Sourot**
* **Ronak Singh**
* **Shashank Soni**
* **Raghav Bhatia**
* **Aditya Negi**

## Project Description
This project is an interactive command-line implementation of the classic 3×3 Tic-Tac-Toe game. Designed with modular user-defined functions, it provides a complete game loop featuring built-in instructions, persistent match score tracking across multiple rounds, and robust input validation.

## Features
* **Menu-Driven Interface:** Navigate between starting a new game, viewing instructions, checking the scoreboard, resetting scores, and exiting.
* **Cumulative Scoreboard:** Tracks Player X wins, Player O wins, and draws across multiple rounds using pointer-based state updates.
* **Robust Input Validation:** Handles non-numeric inputs safely by clearing the input buffer and prevents players from selecting out-of-range (1–9) or already occupied cells.
* **Instant Rematch Loop:** Allows players to immediately play another round (`y/n`) or return to the main menu after a match ends.
* **Automatic Win & Draw Detection:** Checks all rows, columns, and diagonals after every turn to announce winners or draws.

## Repository Structure
* `tic_tac_toe_project.c` – Complete C source code
* `screenshots/` – Output screenshots showing the main menu, active gameplay, and final game result
* `docs/` – Completed Project Documentation Template

## How to Compile and Run

1. **Clone the repository:**
   ```bash
   git clone https://github.com
   cd Project_Tic_Tac_Toe
   ```

2. **Compile the code (using `-Wall` to verify zero compiler warnings):**
   ```bash
   gcc -Wall tic_tac_toe_project.c -o tic_tac_toe_project
   ```

3. **Run the executable:**
   * **On Linux / macOS:**
     ```bash
     ./tic_tac_toe_project
     ```
   * **On Windows:**
     ```bash
     tic_tac_toe_project.exe
     ```
