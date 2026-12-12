
#include <stdio.h>
#include <ctype.h>
#include "ttt.h"
#include "leaderboard.h"

char board[3][3];

// VALIDITY
int getValidChoice(void) {

    int choice;
    int ch;

    if (scanf("%d", &choice) != 1) {

        while ((ch = getchar()) != '\n' && ch != EOF);

        printf("\nInvalid choice! Please enter a number.\n");
        return -1;
    }

    while ((ch = getchar()) != '\n' && ch != EOF) {

        if (!isspace(ch)) {

            while ((ch = getchar()) != '\n' && ch != EOF);

            printf("\nInvalid choice! Please enter a number.\n");
            return -1;
        }
    }

    return choice;
}

// MAKING OF BOARD
void initializeBoard(void) {

    char number = '1';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = number++;
        }
    }
}

// DISPLAY BOARD
void displayBoard(void) {

    printf("\n");

    for (int i = 0; i < 3; i++) {

        printf(" %c | %c | %c \n",
               board[i][0], board[i][1], board[i][2]);

        if (i < 2) {
            printf("---|---|---\n");
        }
    }

    printf("\n");
}

// CHECK WINNER
int checkWinner(char player) {

    for (int i = 0; i < 3; i++) {

        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return 1;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return 1;
    }

    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return 1;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return 1;

    return 0;
}

// CHECK EMPTY CELL
int isEmpty(int row, int col) {

    return board[row][col] != 'X' &&
           board[row][col] != 'O';
}

// FIND BEST MOVE
int findBestMove(char player) {

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if (isEmpty(i, j)) {

                char original = board[i][j];

                board[i][j] = player;

                if (checkWinner(player)) {

                    board[i][j] = original;
                    return i * 3 + j;
                }

                board[i][j] = original;
            }
        }
    }

    return -1;
}

// BOT
void botMove(void) {

    int move = findBestMove('O');

    if (move == -1) {
        move = findBestMove('X');
    }

    if (move == -1 && isEmpty(1, 1)) {
        move = 4;
    }

    if (move == -1) {

        int corners[] = {0, 2, 6, 8};

        for (int i = 0; i < 4; i++) {

            int position = corners[i];

            if (isEmpty(position / 3, position % 3)) {

                move = position;
                break;
            }
        }
    }

    if (move == -1) {

        for (int i = 0; i < 9; i++) {

            if (isEmpty(i / 3, i % 3)) {

                move = i;
                break;
            }
        }
    }

    if (move != -1) {

        board[move / 3][move % 3] = 'O';

        printf("\nBot selected position %d.\n", move + 1);
    }
}

// HOW TO PLAY
void howToPlay(void) {

    printf("\n========== HOW TO PLAY ==========\n");
    printf("1. You are X.\n");
    printf("2. The Bot is O.\n");
    printf("3. Choose a position from 1 to 9.\n");
    printf("4. Get three marks in a row to win.\n");
    printf("5. If the board is full, the game is a draw.\n");
    printf("=================================\n");
}

// GAME
void playGame(Player *p) {

    int choice;
    int moves = 0;

    initializeBoard();

    while (moves < 9) {

        displayBoard();

        printf("Enter your position (1-9): ");

        choice = getValidChoice();

        if (choice == -1) {
            continue;
        }

        if (choice < 1 || choice > 9) {

            printf("\nInvalid choice! Choose from 1 to 9.\n");
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (!isEmpty(row, col)) {

            printf("\nPosition already occupied! Try again.\n");
            continue;
        }

        board[row][col] = 'X';
        moves++;

        if (checkWinner('X')) {

            displayBoard();
            printf("\nCongratulations! You win!\n");

            p->ticWins++;
            saveStats(p);

            printf("Your Tic-Tac-Toe win has been saved!\n");
            return;
        }

        if (moves == 9) {
            break;
        }

        botMove();
        moves++;

        if (checkWinner('O')) {

            displayBoard();
            printf("\nThe Bot wins! Better luck next time.\n");

            p->ticLosses++;
            saveStats(p);

            printf("Your Tic-Tac-Toe loss has been saved!\n");
            return;
        }
    }

    displayBoard();

    printf("\nIt's a Draw!\n");

    p->ticDraws++;
    saveStats(p);

    printf("Your Tic-Tac-Toe draw has been saved!\n");
}

// TIC TAC TOE MENU
void ticTacToeMenu(Player *p) {

    int choice;

    do {

        printf("\n========== TIC TAC TOE ==========\n");
        printf("[1] HOW TO PLAY\n");
        printf("[2] PLAY GAME\n");
        printf("[3] EXIT\n");
        printf("=================================\n");
        printf("Enter choice: ");

        choice = getValidChoice();

        if (choice == -1) {
            continue;
        }

        switch (choice) {

            case 1:
                howToPlay();
                break;

            case 2:
                playGame(p);
                break;

            case 3:
                printf("\nReturning to Main Menu...\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 3);
}
