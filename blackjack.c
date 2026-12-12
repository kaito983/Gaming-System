
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "blackjack.h"
#include "leaderboard.h"

// GUIDE
static void howToPlay(void) {

    printf("\n===== HOW TO PLAY BLACKJACK =====\n");

    printf("1. The goal is to get a card total\n");
    printf("   closer to 21 than the dealer.\n");
    printf("2. Each player receives two cards.\n");
    printf("3. Cards 2-10 have their face value.\n");
    printf("4. Jack, Queen, and King are worth 10.\n");
    printf("5. Ace is worth 1 or 11.\n");
    printf("6. Choose HIT to receive another card.\n");
    printf("7. Choose STAND to keep your total.\n");
    printf("8. Going over 21 means BUST and lose.\n");
    printf("9. The dealer must draw until reaching 17.\n");
    printf("10. The highest total without exceeding 21 wins.\n");

    printf("\n=================================\n");
}

// Draw a random card
static int drawCard(void) {
    return (rand() % 13) + 1;
}

// Calculate the value of a card
static int cardValue(int card) {

    if (card > 10)
        return 10;

    if (card == 1)
        return 11;

    return card;
}

// Calculate the total of all cards
static int calculateTotal(int cards[], int count) {

    int total = 0;
    int aces = 0;

    for (int i = 0; i < count; i++) {

        total += cardValue(cards[i]);

        if (cards[i] == 1)
            aces++;
    }

    while (total > 21 && aces > 0) {

        total -= 10;
        aces--;
    }

    return total;
}

// Display cards
static void displayCards(int cards[], int count) {

    for (int i = 0; i < count; i++) {
        printf("%d ", cards[i]);
    }
}

// GAME
static void playBlackjack(Player *p) {

    int playerCards[12];
    int dealerCards[12];

    int playerCount = 2;
    int dealerCount = 2;

    int choice;
    int playerTotal;
    int dealerTotal;

    playerCards[0] = drawCard();
    playerCards[1] = drawCard();

    dealerCards[0] = drawCard();
    dealerCards[1] = drawCard();

    printf("\n===== BLACKJACK GAME =====\n");

    printf("\nYour cards: ");
    displayCards(playerCards, playerCount);

    playerTotal = calculateTotal(playerCards, playerCount);

    printf("\nYour total: %d\n", playerTotal);

    printf("\nDealer's visible card: %d\n", dealerCards[0]);

    if (playerTotal == 21) {

        printf("\nBLACKJACK! YOU WIN!\n");

        p->blackjackWins++;
        saveStats(p);

        return;
    }

    // PLAYER'S TURN
    while (playerTotal < 21 && playerCount < 12) {

        printf("\n1. HIT");
        printf("\n2. STAND");
        printf("\nEnter choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("Invalid input! Enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        if (choice == 1) {

            playerCards[playerCount] = drawCard();
            playerCount++;

            printf("\nNew card: %d\n", playerCards[playerCount - 1]);

            printf("Your cards: ");
            displayCards(playerCards, playerCount);

            playerTotal = calculateTotal(playerCards, playerCount);

            printf("\nYour total: %d\n", playerTotal);

            if (playerTotal > 21) {

                printf("\nBUST! YOU LOSE!\n");

                p->blackjackLosses++;
                saveStats(p);

                return;
            }

        } else if (choice == 2) {

            break;

        } else {

            printf("Invalid choice!\n");
        }
    }

    // DEALER'S TURN
    printf("\n===== DEALER'S TURN =====\n");

    printf("Dealer cards: ");
    displayCards(dealerCards, dealerCount);

    dealerTotal = calculateTotal(dealerCards, dealerCount);

    printf("\nDealer total: %d\n", dealerTotal);

    while (dealerTotal < 17 && dealerCount < 12) {

        dealerCards[dealerCount] = drawCard();
        dealerCount++;

        printf("\nDealer draws: %d\n", dealerCards[dealerCount - 1]);

        dealerTotal = calculateTotal(dealerCards, dealerCount);

        printf("Dealer total: %d\n", dealerTotal);
    }

    // FINAL RESULT
    printf("\n===== FINAL RESULT =====\n");

    printf("Your total: %d\n", playerTotal);
    printf("Dealer total: %d\n", dealerTotal);

    if (dealerTotal > 21) {

        printf("\nDEALER BUST! YOU WIN!\n");

        p->blackjackWins++;

    } else if (playerTotal > dealerTotal) {

        printf("\nYOU WIN!\n");

        p->blackjackWins++;

    } else if (playerTotal < dealerTotal) {

        printf("\nYOU LOSE!\n");

        p->blackjackLosses++;

    } else {

        printf("\nIT'S A DRAW!\n");

        p->blackjackDraws++;
    }

    saveStats(p);
}

// BLACKJACK MENU
void blackjackMenu(Player *p) {

    int choice;

    srand((unsigned int)time(NULL));

    do {

        printf("\n===== BLACKJACK MENU =====\n");

        printf("1. HOW TO PLAY\n");
        printf("2. PLAY GAME\n");
        printf("3. EXIT\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {

            printf("Invalid input! Enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice) {

            case 1:
                howToPlay();
                break;

            case 2:
                playBlackjack(p);
                break;

            case 3:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);
}
