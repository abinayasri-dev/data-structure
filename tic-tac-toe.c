/*
 * TIC-TAC-TOE GAME USING DATA STRUCTURES IN C
 *
 * Data Structures Used:
 * 1. 2D Array  - char board[3][3] stores the game grid
 * 2. Stack     - array-based stack stores move history for UNDO (LIFO)
 */

#include <stdio.h>

#define BOARD_SIZE 3
#define MAX_MOVES 9
#define EMPTY ' '
#define PLAYER_X 'X'
#define PLAYER_O 'O'

/* Structure to store one move on the stack */
typedef struct {
    int row;
    int col;
    char player;
} Move;

/*
 * Array-based Stack
 * data[] - stores Move elements
 * top    - index of top element; -1 means stack is empty
 */
typedef struct {
    Move data[MAX_MOVES];
    int top;
} Stack;

/* Global scoreboard (persists until program exit) */
int scoreX = 0;
int scoreO = 0;

/* ---------- Stack Operations (Data Structure: STACK) ---------- */

void initStack(Stack *s) {
    s->top = -1;
}

int isStackEmpty(Stack *s) {
    return s->top == -1;
}

int isStackFull(Stack *s) {
    return s->top == MAX_MOVES - 1;
}

/*
 * PUSH: Add a move to the top of the stack.
 * Used after every valid move to record move history.
 */
int pushMove(Stack *s, int row, int col, char player) {
    if (isStackFull(s)) {
        return 0;
    }
    s->top++;
    s->data[s->top].row = row;
    s->data[s->top].col = col;
    s->data[s->top].player = player;
    return 1;
}

/*
 * POP: Remove and return the most recent move (LIFO).
 * Used by UNDO to reverse the last move.
 */
int popMove(Stack *s, Move *move) {
    if (isStackEmpty(s)) {
        return 0;
    }
    *move = s->data[s->top];
    s->top--;
    return 1;
}

/* Display stack contents to demonstrate LIFO storage */
void displayMoveHistory(Stack *s) {
    int i;

    if (isStackEmpty(s)) {
        printf("Move history is empty.\n");
        return;
    }

    printf("Move history (bottom to top):\n");
    for (i = 0; i <= s->top; i++) {
        printf("  %d. Player %c at position %d\n",
               i + 1,
               s->data[i].player,
               s->data[i].row * BOARD_SIZE + s->data[i].col + 1);
    }
    printf("Top of stack (most recent): Player %c at position %d\n",
           s->data[s->top].player,
           s->data[s->top].row * BOARD_SIZE + s->data[s->top].col + 1);
}

/* ---------- Board Operations (Data Structure: 2D ARRAY) ---------- */

void clearScreen(void) {
    int i;
    for (i = 0; i < 25; i++) {
        printf("\n");
    }
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void resetBoard(char board[BOARD_SIZE][BOARD_SIZE], Stack *s) {
    initializeBoard(board);
    initStack(s);
}

/*
 * Display the 3x3 board using nested loops over the 2D array.
 * Empty cells show position numbers 1-9.
 */
void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    int position;

    printf("\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                position = i * BOARD_SIZE + j + 1;
                printf(" %d ", position);
            } else {
                printf(" %c ", board[i][j]);
            }

            if (j < BOARD_SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");

        if (i < BOARD_SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

void positionToRC(int position, int *row, int *col) {
    *row = (position - 1) / BOARD_SIZE;
    *col = (position - 1) % BOARD_SIZE;
}

int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int position) {
    int row, col;

    if (position < 1 || position > 9) {
        return 0;
    }

    positionToRC(position, &row, &col);
    return board[row][col] == EMPTY;
}

/*
 * Check rows and columns using loops over the 2D array.
 * Check both diagonals separately.
 */
char checkWinner(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    char symbol;
    int allMatch;

    /* Check rows */
    for (i = 0; i < BOARD_SIZE; i++) {
        symbol = board[i][0];
        if (symbol != EMPTY) {
            allMatch = 1;
            for (j = 1; j < BOARD_SIZE; j++) {
                if (board[i][j] != symbol) {
                    allMatch = 0;
                    break;
                }
            }
            if (allMatch) {
                return symbol;
            }
        }
    }

    /* Check columns */
    for (j = 0; j < BOARD_SIZE; j++) {
        symbol = board[0][j];
        if (symbol != EMPTY) {
            allMatch = 1;
            for (i = 1; i < BOARD_SIZE; i++) {
                if (board[i][j] != symbol) {
                    allMatch = 0;
                    break;
                }
            }
            if (allMatch) {
                return symbol;
            }
        }
    }

    /* Check main diagonal */
    symbol = board[0][0];
    if (symbol != EMPTY &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        return symbol;
    }

    /* Check anti-diagonal */
    symbol = board[0][2];
    if (symbol != EMPTY &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return symbol;
    }

    return EMPTY;
}

/*
 * Draw: scan entire 2D array; all cells filled and no winner.
 */
int checkDraw(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    if (checkWinner(board) != EMPTY) {
        return 0;
    }

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }

    return 1;
}

void displayScore(void) {
    printf("\n========== SCOREBOARD ==========\n");
    printf("Player X wins: %d\n", scoreX);
    printf("Player O wins: %d\n", scoreO);
    printf("================================\n");
}

void flushInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard invalid input */
    }
}

/*
 * Make a move: update 2D array and PUSH move onto stack.
 * Returns 1 on success, 0 on failure.
 */
int makeMove(char board[BOARD_SIZE][BOARD_SIZE], Stack *s,
             int position, char player, char *nextPlayer) {
    int row, col;

    if (!isValidMove(board, position)) {
        return 0;
    }

    positionToRC(position, &row, &col);
    board[row][col] = player;

    /* PUSH: record move in stack for UNDO */
    if (!pushMove(s, row, col, player)) {
        board[row][col] = EMPTY;
        return 0;
    }

    *nextPlayer = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    return 1;
}

/*
 * UNDO: POP the most recent move and clear that board cell.
 * LIFO ensures the last move is undone first.
 */
int undoMove(char board[BOARD_SIZE][BOARD_SIZE], Stack *s, char *currentPlayer) {
    Move move;

    if (isStackEmpty(s)) {
        printf("Nothing to undo. Stack is empty.\n");
        return 0;
    }

    /* POP: retrieve and remove last move from stack */
    popMove(s, &move);
    board[move.row][move.col] = EMPTY;
    *currentPlayer = move.player;

    printf("Undone: Player %c at position %d\n",
           move.player,
           move.row * BOARD_SIZE + move.col + 1);
    return 1;
}

void displayMainMenu(void) {
    clearScreen();
    printf("========================================\n");
    printf("  TIC-TAC-TOE USING DATA STRUCTURES\n");
    printf("========================================\n");
    printf("1. Start New Game\n");
    printf("2. View Score\n");
    printf("3. Exit\n");
    printf("========================================\n");
    printf("Enter choice: ");
}

void playGame(void) {
    char board[BOARD_SIZE][BOARD_SIZE];
    Stack moveStack;
    char currentPlayer = PLAYER_X;
    char nextPlayer;
    char winner;
    int position;
    int gameOver = 0;
    char input[32];
    char choice;
    int running = 1;

    resetBoard(board, &moveStack);

    while (running) {
        clearScreen();
        printf("===== TWO-PLAYER MODE: X vs O =====\n");
        printf("Current player: %c\n", currentPlayer);
        displayBoard(board);
        displayMoveHistory(&moveStack);

        if (!gameOver) {
            printf("Enter position (1-9), U=Undo, R=Restart, M=Menu, H=History: ");
        } else {
            printf("Game over. N=New round, M=Menu: ");
        }

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error. Returning to menu.\n");
            break;
        }

        choice = input[0];

        if (gameOver) {
            if (choice == 'N' || choice == 'n') {
                resetBoard(board, &moveStack);
                currentPlayer = PLAYER_X;
                gameOver = 0;
            } else if (choice == 'M' || choice == 'm') {
                running = 0;
            } else {
                printf("Invalid choice.\n");
                flushInput();
                printf("Press Enter to continue...");
                getchar();
            }
            continue;
        }

        if (choice == 'U' || choice == 'u') {
            undoMove(board, &moveStack, &currentPlayer);
            printf("Press Enter to continue...");
            getchar();
            continue;
        }

        if (choice == 'R' || choice == 'r') {
            resetBoard(board, &moveStack);
            currentPlayer = PLAYER_X;
            gameOver = 0;
            printf("Game restarted.\n");
            printf("Press Enter to continue...");
            getchar();
            continue;
        }

        if (choice == 'M' || choice == 'm') {
            running = 0;
            continue;
        }

        if (choice == 'H' || choice == 'h') {
            displayMoveHistory(&moveStack);
            printf("Press Enter to continue...");
            getchar();
            continue;
        }

        if (sscanf(input, "%d", &position) != 1) {
            printf("Invalid input. Enter a number from 1 to 9.\n");
            printf("Press Enter to continue...");
            getchar();
            continue;
        }

        if (!isValidMove(board, position)) {
            if (position < 1 || position > 9) {
                printf("Invalid position. Choose a number from 1 to 9.\n");
            } else {
                printf("Position %d is already occupied.\n", position);
            }
            printf("Press Enter to continue...");
            getchar();
            continue;
        }

        if (!makeMove(board, &moveStack, position, currentPlayer, &nextPlayer)) {
            printf("Move failed.\n");
            printf("Press Enter to continue...");
            getchar();
            continue;
        }

        currentPlayer = nextPlayer;

        winner = checkWinner(board);
        if (winner != EMPTY) {
            displayBoard(board);
            printf("Player %c wins!\n", winner);
            if (winner == PLAYER_X) {
                scoreX++;
            } else {
                scoreO++;
            }
            displayScore();
            gameOver = 1;
            printf("Press Enter to continue...");
            getchar();
            continue;
        }

        if (checkDraw(board)) {
            displayBoard(board);
            printf("Game drawn!\n");
            displayScore();
            gameOver = 1;
            printf("Press Enter to continue...");
            getchar();
        }
    }
}

int main(void) {
    int choice;
    int running = 1;

    while (running) {
        displayMainMenu();

        if (scanf("%d", &choice) != 1) {
            flushInput();
            printf("Invalid input. Please enter 1, 2, or 3.\n");
            printf("Press Enter to continue...");
            getchar();
            continue;
        }
        flushInput();

        switch (choice) {
            case 1:
                playGame();
                break;
            case 2:
                clearScreen();
                displayScore();
                printf("\nPress Enter to return to menu...");
                getchar();
                break;
            case 3:
                clearScreen();
                printf("Thank you for playing!\n");
                displayScore();
                running = 0;
                break;
            default:
                printf("Invalid choice. Please enter 1, 2, or 3.\n");
                printf("Press Enter to continue...");
                getchar();
                break;
        }
    }

    return 0;
}
