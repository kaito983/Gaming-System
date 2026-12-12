
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "leaderboard.h"

// CALCULATE TOTAL WINS
int getTotalWins(Player p) {
    return p.ticWins + p.sudokuWins + p.blackjackWins;
}

// CALCULATE TOTAL LOSSES
int getTotalLosses(Player p) {
    return p.ticLosses + p.sudokuLosses + p.blackjackLosses;
}

// CALCULATE TOTAL DRAWS
int getTotalDraws(Player p) {
    return p.ticDraws + p.sudokuDraws + p.blackjackDraws;
}

// READ A PLAYER RECORD
int readPlayerRecord(char line[], Player *p) {

    int tw, tl, sw, sl, bw, bl, bd;

    int result = sscanf(line,
        "%49s %d %d %d %d %d %d %d %d %d %lld",
        p->username,
        &p->ticWins, &p->ticLosses, &p->ticDraws,
        &p->sudokuWins, &p->sudokuLosses, &p->sudokuDraws,
        &p->blackjackWins, &p->blackjackLosses,
        &p->blackjackDraws, &p->totalPlaytime);

    if (result == 11) {
        return 1;
    }

    result = sscanf(line,
        "%49s %d %d %d %d %d %d %d",
        p->username, &tw, &tl, &sw, &sl, &bw, &bl, &bd);

    if (result == 8) {

        p->ticWins = tw;
        p->ticLosses = tl;
        p->ticDraws = 0;

        p->sudokuWins = sw;
        p->sudokuLosses = sl;
        p->sudokuDraws = 0;

        p->blackjackWins = bw;
        p->blackjackLosses = bl;
        p->blackjackDraws = bd;

        p->totalPlaytime = 0;

        return 1;
    }

    return 0;
}

// WRITE PLAYER RECORD
void writePlayerRecord(FILE *fp, Player *p) {

    fprintf(fp,
        "%s %d %d %d %d %d %d %d %d %d %lld\n",
        p->username,
        p->ticWins, p->ticLosses, p->ticDraws,
        p->sudokuWins, p->sudokuLosses, p->sudokuDraws,
        p->blackjackWins, p->blackjackLosses,
        p->blackjackDraws, p->totalPlaytime);
}

// LOAD PLAYER STATISTICS
void loadStats(Player *p) {

    FILE *fp = fopen("leaderboard.txt", "r");

    char line[256];
    Player record = {0};
    int found = 0;

    p->ticWins = p->ticLosses = p->ticDraws = 0;
    p->sudokuWins = p->sudokuLosses = p->sudokuDraws = 0;
    p->blackjackWins = p->blackjackLosses = p->blackjackDraws = 0;
    p->totalPlaytime = 0;

    if (fp != NULL) {

        while (fgets(line, sizeof(line), fp) != NULL) {

            if (readPlayerRecord(line, &record)) {

                if (strcmp(record.username, p->username) == 0) {

                    p->ticWins = record.ticWins;
                    p->ticLosses = record.ticLosses;
                    p->ticDraws = record.ticDraws;

                    p->sudokuWins = record.sudokuWins;
                    p->sudokuLosses = record.sudokuLosses;
                    p->sudokuDraws = record.sudokuDraws;

                    p->blackjackWins = record.blackjackWins;
                    p->blackjackLosses = record.blackjackLosses;
                    p->blackjackDraws = record.blackjackDraws;

                    p->totalPlaytime = record.totalPlaytime;

                    found = 1;
                    break;
                }
            }
        }

        fclose(fp);
    }

    if (!found) {

        FILE *oldFile = fopen("records.txt", "r");

        if (oldFile != NULL) {

            char username[50];
            double oldPlaytime;

            while (fscanf(oldFile, "%49s %lf",
                          username, &oldPlaytime) == 2) {

                if (strcmp(username, p->username) == 0) {

                    p->totalPlaytime = (long long)oldPlaytime;
                    break;
                }
            }

            fclose(oldFile);
        }
    }
}

// SAVE PLAYER STATISTICS
void saveStats(Player *p) {

    FILE *fp = fopen("leaderboard.txt", "r");
    FILE *temp = fopen("leaderboard_temp.txt", "w");

    char line[256];
    Player record = {0};

    int found = 0;
    int oldFileExists = (fp != NULL);

    if (temp == NULL) {

        printf("Unable to create temporary leaderboard file.\n");

        if (fp != NULL) {
            fclose(fp);
        }

        return;
    }

    if (fp != NULL) {

        while (fgets(line, sizeof(line), fp) != NULL) {

            if (readPlayerRecord(line, &record)) {

                if (strcmp(record.username, p->username) == 0) {

                    if (!found) {
                        writePlayerRecord(temp, p);
                        found = 1;
                    }

                } else {

                    writePlayerRecord(temp, &record);
                }

            } else {

                fputs(line, temp);
            }
        }

        fclose(fp);
    }

    if (!found) {
        writePlayerRecord(temp, p);
    }

    if (fclose(temp) != 0) {

        printf("Error closing temporary leaderboard file.\n");
        return;
    }

    if (oldFileExists) {

        if (remove("leaderboard.txt") != 0) {

            printf("Unable to remove old leaderboard file.\n");
            return;
        }
    }

    if (rename("leaderboard_temp.txt", "leaderboard.txt") != 0) {

        printf("Unable to rename temporary leaderboard file.\n");
    }
}

// DISPLAY AND SORT LEADERBOARD
void displayLeaderboard(Player *currentPlayer) {

    Player players[MAX_PLAYERS] = {0};
    Player temp;

    FILE *fp = fopen("leaderboard.txt", "r");

    char line[256];
    int count = 0;
    int i, j;
    int currentFound = 0;

    if (fp != NULL) {

        while (fgets(line, sizeof(line), fp) != NULL &&
               count < MAX_PLAYERS) {

            if (readPlayerRecord(line, &players[count])) {
                count++;
            }
        }

        fclose(fp);
    }

    for (i = 0; i < count; i++) {

        if (strcmp(players[i].username,
                   currentPlayer->username) == 0) {

            currentFound = 1;

            if (currentPlayer->loginTime > 0) {

                long long elapsed =
                    (long long)difftime(time(NULL),
                                        currentPlayer->loginTime);

                if (elapsed > 0) {
                    players[i].totalPlaytime =
                        currentPlayer->totalPlaytime + elapsed;
                }
            }

            break;
        }
    }

    if (!currentFound && count < MAX_PLAYERS) {

        players[count] = *currentPlayer;

        if (currentPlayer->loginTime > 0) {

            long long elapsed =
                (long long)difftime(time(NULL),
                                    currentPlayer->loginTime);

            if (elapsed > 0) {
                players[count].totalPlaytime += elapsed;
            }
        }

        count++;
    }

    if (count == 0) {
        printf("\nNo player records found!\n");
        return;
    }

    // SORT BY TOTAL WINS
    for (i = 0; i < count - 1; i++) {

        for (j = 0; j < count - i - 1; j++) {

            int wins1 = getTotalWins(players[j]);
            int wins2 = getTotalWins(players[j + 1]);

            if (wins1 < wins2 ||
                (wins1 == wins2 &&
                 strcmp(players[j].username,
                        players[j + 1].username) > 0)) {

                temp = players[j];
                players[j] = players[j + 1];
                players[j + 1] = temp;
            }
        }
    }

    // DISPLAY LEADERBOARD
    printf("\n================================================================================================================\n");
    printf("                                      GAMING SYSTEM LEADERBOARD\n");
    printf("================================================================================================================\n");

    printf("%-5s %-14s | %-15s | %-15s | %-15s | %-8s | %-12s\n",
           "RANK", "USERNAME",
           "TIC-TAC-TOE", "BLACKJACK", "SUDOKU",
           "TOTAL", "PLAYTIME");

    printf("%-5s %-14s | %4s %4s %4s | %4s %4s %4s | %4s %4s %4s | %-8s | %-12s\n",
           "", "",
           "W", "L", "D",
           "W", "L", "D",
           "W", "L", "D",
           "WINS", "");

    printf("----------------------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {

        long long hours = players[i].totalPlaytime / 3600;
        long long minutes = (players[i].totalPlaytime % 3600) / 60;

        printf("%-5d %-14s | %4d %4d %4d | %4d %4d %4d | %4d %4d %4d | %-8d | %4lldh %02lldm\n",
               i + 1,
               players[i].username,

               players[i].ticWins,
               players[i].ticLosses,
               players[i].ticDraws,

               players[i].blackjackWins,
               players[i].blackjackLosses,
               players[i].blackjackDraws,

               players[i].sudokuWins,
               players[i].sudokuLosses,
               players[i].sudokuDraws,

               getTotalWins(players[i]),

               hours,
               minutes);
    }

    printf("----------------------------------------------------------------------------------------------------------------\n");
}

// LEADERBOARD MENU
void leaderboardMenu(Player *p) {

    int choice;
    int ch;

    do {

        displayLeaderboard(p);

        printf("\n[1] REFRESH LEADERBOARD\n");
        printf("[2] BACK TO MAIN MENU\n");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {

            while ((ch = getchar()) != '\n' && ch != EOF);

            printf("\nInvalid input!\n");
            choice = 0;
            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        if (choice == 1) {

            printf("\nRefreshing leaderboard...\n");

        } else if (choice == 2) {

            printf("\nReturning to Main Menu...\n");

        } else {

            printf("\nInvalid choice!\n");
        }

    } while (choice != 2);
}
