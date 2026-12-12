
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sudoku.h"
#include "leaderboard.h"

#define SIZE 9
#define EMPTY_CELLS 45

// GAME BOARDS
static int sudokuBoard[SIZE][SIZE];
static int original[SIZE][SIZE];
static int solution[SIZE][SIZE];

// CHECK IF A NUMBER CAN BE PLACED
static int isSafe(int row, int col, int num) {

    // Check row and column
    for (int i = 0; i < SIZE; i++) {
        if (sudokuBoard[row][i] == num ||
            sudokuBoard[i][col] == num) {
            return 0;
        }
    }

    // Check 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudokuBoard[startRow + i][startCol + j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// SHUFFLE NUMBERS 1-9
static void shuffleNumbers(int numbers[]) {

    for (int i = SIZE - 1; i > 0; i--) {

        int j = rand() % (i + 1);

        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
}

// GENERATE A COMPLETE SUDOKU SOLUTION
static int fillSudoku(void) {

    int row = -1;
    int col = -1;
    int foundEmpty = 0;

    // Find an empty cell
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            if (sudokuBoard[i][j] == 0) {
                row = i;
                col = j;
                foundEmpty = 1;
                break;
            }
        }

        if (foundEmpty) {
            break;
        }
    }

    // No empty cells means the board is complete
    if (!foundEmpty) {
        return 1;
    }

    // Randomize the order of numbers
    int numbers[SIZE];

    for (int i = 0; i < SIZE; i++) {
        numbers[i] = i + 1;
    }

    shuffleNumbers(numbers);

    // Try each number
    for (int i = 0; i < SIZE; i++) {

        int num = numbers[i];

        if (isSafe(row, col, num)) {

            sudokuBoard[row][col] = num;

            if (fillSudoku()) {
                return 1;
            }

            // Backtrack if the number does not work
            sudokuBoard[row][col] = 0;
        }
    }

    return 0;
}

// COPY ONE BOARD INTO ANOTHER
static void copyBoard(int destination[SIZE][SIZE],
                      int source[SIZE][SIZE]) {

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            destination[i][j] = source[i][j];
        }
    }
}

// GENERATE A NEW PUZZLE
static void generatePuzzle(void) {

    // Clear the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            sudokuBoard[i][j] = 0;
        }
    }

    // Generate a complete solution
    fillSudoku();

    // Save the complete solution
    copyBoard(solution, sudokuBoard);

    // Copy the solution to the playable board
    copyBoard(sudokuBoard, solution);

    // Remove random numbers
    int removed = 0;

    while (removed < EMPTY_CELLS) {

        int row = rand() % SIZE;
        int col = rand() % SIZE;

        if (sudokuBoard[row][col] != 0) {
            sudokuBoard[row][col] = 0;
            removed++;
        }
    }

    // Save the original puzzle
    copyBoard(original, sudokuBoard);
}

// DISPLAY SUDOKU BOARD
static void displaySudokuBoard(void) {

    printf("\n");

    for (int i = 0; i < SIZE; i++) {

        if (i % 3 == 0) {
            printf("+-------+-------+-------+\n");
        }

        for (int j = 0; j < SIZE; j++) {

            if (j % 3 == 0) {
                printf("| ");
            }

            if (sudokuBoard[i][j] == 0) {
                printf(". ");
            } else {
                printf("%d ", sudokuBoard[i][j]);
            }
        }

        printf("|\n");
    }

    printf("+-------+-------+-------+\n");
}

// CHECK IF THE PUZZLE IS COMPLETE
static int isComplete(void) {

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {

            int num = sudokuBoard[row][col];

            if (num == 0) {
                return 0;
            }

            sudokuBoard[row][col] = 0;

            int valid = isSafe(row, col, num);

            sudokuBoard[row][col] = num;

            if (!valid) {
                return 0;
            }
        }
    }

    return 1;
}

// RESET TO THE GENERATED PUZZLE
static void resetBoard(void) {
    copyBoard(sudokuBoard, original);
}

// HOW TO PLAY
static void sudokuHowToPlay(void) {

    printf("\n========== HOW TO PLAY SUDOKU ==========\n");

    printf("1. Fill the empty cells with numbers 1-9.\n");
    printf("2. Each row must contain numbers 1-9.\n");
    printf("3. Each column must contain numbers 1-9.\n");
    printf("4. Each 3x3 box must contain numbers 1-9.\n");
    printf("5. Original numbers cannot be changed.\n");
    printf("6. Enter the correct number for each cell.\n");

    printf("========================================\n");
}

// PLAY SUDOKU
static void playSudoku(Player *p) {

    int choice;
    int row, col, num;
    
    // Generate a different puzzle for a new game
    generatePuzzle();

    while (1) {

        displaySudokuBoard();

        printf("\n========== SUDOKU MENU ==========\n");
        printf("1. Enter Number\n");
        printf("2. Clear Number\n");
        printf("3. Reset Puzzle\n");
        printf("4. Return to Menu\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        if (choice == 1) {

            printf("\nEnter row (1-9): ");
            if (scanf("%d", &row) != 1) {
                printf("Invalid input!\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
                continue;
            }

            printf("Enter column (1-9): ");
            if (scanf("%d", &col) != 1) {
                printf("Invalid input!\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
                continue;
            }

            printf("Enter number (1-9): ");
            if (scanf("%d", &num) != 1) {
                printf("Invalid input!\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
                continue;
            }

            row--;
            col--;

            if (row < 0 || row >= SIZE ||
                col < 0 || col >= SIZE ||
                num < 1 || num > 9) {

                printf("\nInvalid number or position!\n");
                continue;
            }

            if (original[row][col] != 0) {
                printf("\nYou cannot change an original number!\n");
                continue;
            }

            if (sudokuBoard[row][col] != 0) {
                printf("\nThat cell is already occupied! Clear it first.\n");
                continue;
            }

            if (!isSafe(row, col, num)) {
                printf("\nThat number conflicts with the Sudoku rules!\n");
                continue;
            }

            if (num != solution[row][col]) {
                printf("\nWrong answer! Try again.\n");
                continue;
            }

            sudokuBoard[row][col] = num;

            printf("\nCorrect move! Number placed successfully.\n");

           if (isComplete()) {
    displaySudokuBoard();
    printf("\nCONGRATULATIONS! YOU COMPLETED SUDOKU!\n");

    p->sudokuWins++;
    saveStats(p);

    printf("\nYour Sudoku win has been saved!\n");

    return;
}
        }

        else if (choice == 2) {

            printf("\nEnter row (1-9): ");
            if (scanf("%d", &row) != 1) {
                printf("Invalid input!\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
                continue;
            }

            printf("Enter column (1-9): ");
            if (scanf("%d", &col) != 1) {
                printf("Invalid input!\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
                continue;
            }

            row--;
            col--;

            if (row < 0 || row >= SIZE ||
                col < 0 || col >= SIZE) {
                printf("\nInvalid position!\n");
                continue;
            }

            if (original[row][col] != 0) {
                printf("\nYou cannot clear an original number!\n");
                continue;
            }

            sudokuBoard[row][col] = 0;

            printf("\nNumber cleared successfully!\n");
        }

        else if (choice == 3) {

            resetBoard();

            printf("\nPuzzle has been reset!\n");
        }

        else if (choice == 4) {
            return;
        }

        else {
            printf("\nInvalid choice!\n");
        }
    }
}

// SUDOKU MENU
void sudokuMenu(Player *p) {

    static int seeded = 0;

    // Seed random numbers only once
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }

    int choice;

    while (1) {

        printf("\n========== SUDOKU ==========\n");
        printf("1. How to Play\n");
        printf("2. Play Game\n");
        printf("3. Exit\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice) {

            case 1:
                sudokuHowToPlay();
                break;

            case 2:
                playSudoku(p);
                break;

            case 3:
                return;

            default:
                printf("\nInvalid choice!\n");
        }
    }
}
