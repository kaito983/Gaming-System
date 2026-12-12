
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {

    // ACCOUNT INFORMATION
    char username[50];
    char password[30];

    // LOGIN SECURITY
    int failedAttempts;
    time_t lockoutTime;
    time_t loginTime;

    // GAME STATISTICS
    int ticWins;
    int ticLosses;
    int ticDraws;

    int sudokuWins;
    int sudokuLosses;
    int sudokuDraws;

    int blackjackWins;
    int blackjackLosses;
    int blackjackDraws;

    // TOTAL PLAYTIME IN SECONDS
    long long totalPlaytime;

} Player;

#endif
