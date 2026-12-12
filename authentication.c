#include "authentication.h"
#include "leaderboard.h"
#include "mainmenu.h"

#define MAX_ATTEMPTS 3
#define COOLDOWN 300

// USER REGISTRATION
void userRegistration(void) {

    char username[50];
    char password[30];
    char confirmPassword[30];
    char existingUsername[50];
    char existingPassword[30];

    printf("\n===== USER REGISTRATION =====\n");

    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    printf("Confirm password: ");
    fgets(confirmPassword, sizeof(confirmPassword), stdin);
    confirmPassword[strcspn(confirmPassword, "\n")] = '\0';

    if (strchr(username, ' ') != NULL ||
    strchr(password, ' ') != NULL) {

    printf("Username and password cannot contain spaces!\n");
    return;
}

    if (strlen(username) == 0 ||
        strlen(password) == 0 ||
        strlen(confirmPassword) == 0) {

        printf("Fields cannot be empty!\n");
        return;
    }

    if (strcmp(password, confirmPassword) != 0) {
        printf("Passwords do not match!\n");
        return;
    }

    FILE *file = fopen("users.txt", "r");

    if (file != NULL) {

        while (fscanf(file, "%49s %29s",
                      existingUsername,
                      existingPassword) == 2) {

            if (strcmp(username, existingUsername) == 0) {
                printf("Username already exists!\n");
                fclose(file);
                return;
            }
        }

        fclose(file);
    }

    file = fopen("users.txt", "a");

    if (file == NULL) {
        printf("Error opening users file!\n");
        return;
    }

    fprintf(file, "%s %s\n", username, password);
    fclose(file);

    Player newPlayer = {0};
    strcpy(newPlayer.username, username);

    saveStats(&newPlayer);

    printf("Registration successful!\n");
}

// USER LOGIN
void userLogin(Player *p) {

    char enteredPassword[30];
    char storedUsername[50];
    char storedPassword[30];

    if (p->failedAttempts >= MAX_ATTEMPTS) {

        time_t currentTime = time(NULL);

        if (currentTime < p->lockoutTime) {

            int remaining = (int)difftime(
                p->lockoutTime, currentTime
            );

            printf("\nToo many failed attempts!\n");
            printf("Try again in %d seconds.\n", remaining);
            return;
        }

        p->failedAttempts = 0;
        p->lockoutTime = 0;
    }

    printf("\n===== USER LOGIN =====\n");

    printf("Enter username: ");
    fgets(p->username, sizeof(p->username), stdin);
    p->username[strcspn(p->username, "\n")] = '\0';

    printf("Enter password: ");
    fgets(enteredPassword, sizeof(enteredPassword), stdin);
    enteredPassword[strcspn(enteredPassword, "\n")] = '\0';

    FILE *file = fopen("users.txt", "r");

    if (file == NULL) {
        printf("No registered users found!\n");
        return;
    }

    int found = 0;

    while (fscanf(file, "%49s %29s",
                  storedUsername,
                  storedPassword) == 2) {

        if (strcmp(p->username, storedUsername) == 0 &&
            strcmp(enteredPassword, storedPassword) == 0) {

            found = 1;
            break;
        }
    }

    fclose(file);

    if (found) {

        strcpy(p->password, storedPassword);

        p->failedAttempts = 0;
        p->lockoutTime = 0;

        loadStats(p);

        p->loginTime = time(NULL);

       printf("\nLogin successful! Welcome, %s!\n",
       p->username);

p->loginTime = time(NULL);

mainMenu(p);

p->totalPlaytime += difftime(time(NULL), p->loginTime);

saveStats(p);

        // Main game menu will be connected here later.

    } else {

        p->failedAttempts++;

        printf("\nIncorrect username or password!\n");

        int remainingAttempts =
            MAX_ATTEMPTS - p->failedAttempts;

        if (remainingAttempts > 0) {

            printf("Attempts remaining: %d\n",
                   remainingAttempts);

        } else {

            p->lockoutTime = time(NULL) + COOLDOWN;

            printf("Too many attempts!\n");
            printf("Account locked for 5 minutes.\n");
        }
    }
}

// AUTHENTICATION MENU
void menu(Player *p) {

    int choice;

    do {

        printf("\n===== GAMING SYSTEM =====\n");
        printf("[1] Register\n");
        printf("[2] Login\n");
        printf("[3] Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {

            printf("Invalid input!\n");

            while (getchar() != '\n');
            continue;
        }

        while (getchar() != '\n');

        switch (choice) {

            case 1:
                userRegistration();
                break;

            case 2:
                userLogin(p);
                break;

            case 3:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);
}
