#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include "common.h"

#define MAX_PLAYERS 100

int getTotalWins(Player p);
int getTotalLosses(Player p);
int getTotalDraws(Player p);

int readPlayerRecord(char line[], Player *p);
void writePlayerRecord(FILE *fp, Player *p);

void loadStats(Player *p);
void saveStats(Player *p);

void displayLeaderboard(Player *currentPlayer);
void leaderboardMenu(Player *p);

#endif