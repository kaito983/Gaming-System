
#include <stdio.h>
#include "mainmenu.h"
#include "ttt.h"
#include "blackjack.h"
#include "sudoku.h"
#include "leaderboard.h"




void mainMenu(Player *p) {

    int choice;

    do {

        printf("\n============================\n");
        printf("        GAMING SYSTEM\n");
        printf("============================\n");

        printf("Welcome, %s!\n\n", p->username);

        printf("[1] Tic-Tac-Toe\n");
        printf("[2] Blackjack\n");
        printf("[3] Sudoku\n");
        printf("[4] Leaderboard\n");
        printf("[5] Logout\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input. Try again!\n");

            while (getchar() != '\n');
            choice = 0;
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {

           case 1:
                ticTacToeMenu(p);
                break;

            case 2:
                blackjackMenu(p);
                break;
           case 3:
                 sudokuMenu(p);
                 break;

           case 4:
                 leaderboardMenu(p);
                  break;

            case 5:
                printf("\nLogging out...\n");
                break;

            default:
                printf("\nInvalid choice. Try again!\n");
        }

    } while (choice != 5);
}
