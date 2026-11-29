#include <stdio.h>

// User-defined function prototypes
void showMenu();
void showInstructions();
void playGame(int *scoreX, int *scoreO, int *draws);
void initializeBoard(char board[3][3]);
void displayBoard(char board[3][3]);
int makeMove(char board[3][3], char player);
char checkWinner(char board[3][3]);
int isBoardFull(char board[3][3]);
void displayScoreboard(int scoreX, int scoreO, int draws);

int main() {
    int choice;
    int scoreX = 0, scoreO = 0, draws = 0;

    printf("======================================\n");
    printf("     WELCOME TO TIC-TAC-TOE (C)       \n");
    printf("======================================\n");

    // Menu-driven loop
    do {
        showMenu();
        printf("Enter your choice (1-5):- ");

        // Validate menu input
        if (scanf("%d", &choice) != 1) {
            printf("\n[Error] Invalid input! Please enter a number between 1 and 5.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                playGame(&scoreX, &scoreO, &draws);
                break;
            case 2:
                showInstructions();
                break;
            case 3:
                displayScoreboard(scoreX, scoreO, draws);
                break;
            case 4:
                scoreX = 0;
                scoreO = 0;
                draws = 0;
                printf("\n[Status] Scoreboard has been reset to 0.\n");
                break;
            case 5:
                printf("\nExiting game. Thank you for playing!\n");
                break;
            default:
                printf("\n[Error] Invalid choice! Please select an option from 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}

// Displays the main menu options
void showMenu() {
    printf("\n------------- MAIN MENU --------------\n");
    printf("1. Start New Game\n");
    printf("2. How to Play (Instructions)\n");
    printf("3. View Scoreboard\n");
    printf("4. Reset Scoreboard\n");
    printf("5. Exit\n");
    printf("--------------------------------------\n");
}

// Displays clear rules and controls for the players
void showInstructions() {
    printf("\n------------ INSTRUCTIONS ------------\n");
    printf("1. The game is played on a 3x3 grid by two players (X and O).\n");
    printf("2. Player X goes first, followed by Player O.\n");
    printf("3. Enter a cell number (1 to 9) to place your mark in that spot.\n");
    printf("4. The first player to align 3 marks horizontally, vertically,\n");
    printf("   or diagonally wins the round.\n");
    printf("5. If all 9 cells are filled with no winner, the game ends in a draw.\n");
    printf("--------------------------------------\n");
}

// Handles a complete round of Tic-Tac-Toe
void playGame(int *scoreX, int *scoreO, int *draws) {
    char board[3][3];
    char currentPlayer = 'X';
    char winner = ' ';
    char restart;

    do {
        initializeBoard(board);
        currentPlayer = 'X';
        winner = ' ';

        printf("\n[Status] New match started! Player X goes first.\n");

        while (1) {
            displayBoard(board);
            printf("[Turn] Player %c's move.\n", currentPlayer);

            // Accept and validate move
            if (!makeMove(board, currentPlayer)) {
                printf("[Error] Invalid move! Choose an empty cell between 1 and 9.\n");
                continue;
            }

            // Check win condition
            winner = checkWinner(board);
            if (winner != ' ') {
                displayBoard(board);
                printf("======================================\n");
                printf("   GAME OVER: Player %c WINS!         \n", winner);
                printf("======================================\n");
                if (winner == 'X') (*scoreX)++;
                else (*scoreO)++;
                break;
            }

            // Check draw condition
            if (isBoardFull(board)) {
                displayBoard(board);
                printf("======================================\n");
                printf("   GAME OVER: It's a DRAW!            \n");
                printf("======================================\n");
                (*draws)++;
                break;
            }

            // Switch player
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }

        displayScoreboard(*scoreX, *scoreO, *draws);

        // Prompt for immediate restart or return to menu
        printf("Do you want to play another round? (y/n): ");
        scanf(" %c", &restart);
        while (getchar() != '\n'); // Clear remaining characters in buffer

    } while (restart == 'y' || restart == 'Y');

    printf("\n[Status] Returning to Main Menu...\n");
}

// Initializes the 3x3 board with numbers 1-9
void initializeBoard(char board[3][3]) {
    char cell = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = cell++;
        }
    }
}

// Displays the 3x3 board neatly in the console
void displayBoard(char board[3][3]) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf("   %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) {
            printf("  ---|---|---\n");
        }
    }
    printf("\n");
}

// Validates and applies the player's move
int makeMove(char board[3][3], char player) {
    int cell;
    printf("Enter cell number (1-9): ");

    if (scanf("%d", &cell) != 1) {
        while (getchar() != '\n'); // Clear invalid non-numeric input
        return 0;
    }

    if (cell < 1 || cell > 9) {
        return 0;
    }

    int row = (cell - 1) / 3;
    int col = (cell - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O') {
        return 0; // Cell already occupied
    }

    board[row][col] = player;
    return 1;
}

// Checks all rows, columns, and diagonals for 3 matching symbols
char checkWinner(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return ' ';
}

// Returns 1 if no numbered cells remain, 0 otherwise
int isBoardFull(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                return 0;
            }
        }
    }
    return 1;
}

// Displays cumulative scores
void displayScoreboard(int scoreX, int scoreO, int draws) {
    printf("\n------------- SCOREBOARD -------------\n");
    printf("  Player X Wins : %d\n", scoreX);
    printf("  Player O Wins : %d\n", scoreO);
    printf("  Draws         : %d\n", draws);
    printf("--------------------------------------\n");
}
