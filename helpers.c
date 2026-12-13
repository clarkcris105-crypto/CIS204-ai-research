#include "helpers.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#define INPUT_SIZE 256

static int parseInt(const char *text, int *value) {
    char *end;
    long parsed;

    errno = 0;
    parsed = strtol(text, &end, 10);
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (text == end || *end != '\0' || errno == ERANGE ||
        parsed < INT_MIN || parsed > INT_MAX) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

static int parseDouble(const char *text, double *value) {
    char *end;
    double parsed;

    errno = 0;
    parsed = strtod(text, &end);
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (text == end || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    *value = parsed;
    return 1;
}



void displayMenu(void) {
    printf("\n=== Video Game Collection Manager ===\n");
    printf("1. Add a game\n");
    printf("2. View all games\n");
    printf("3. Search for a game\n");
    printf("4. Remove a game\n");
    printf("5. Sort games by title\n");
    printf("6. Save games\n");
    printf("0. Save and quit\n");
}

int addGame(Game **games, int *gameCount, int *capacity, const Game *newGame) {
    Game *temporary;

    if (newGame == NULL) {
        return 0;
    }

    if (*gameCount == *capacity) {
        int newCapacity = (*capacity == 0) ? INITIAL_CAPACITY : (*capacity * 2);

        temporary = realloc(*games, (size_t)newCapacity * sizeof(Game));
        if (temporary == NULL) {
            printf("Not enough memory to add another game.\n");
            return 0;
        }

        *games = temporary;
        *capacity = newCapacity;
    }

    (*games)[*gameCount] = *newGame;
    (*gameCount)++;

    printf("Game added successfully.\n");
    return 1;
}

// WRITTEN WITHOUT AI
void displayGames(const Game *games, int gameCount) {
    int i;
    double totalValue = 0.0;

    if (gameCount == 0) {
        printf("Your collection is empty.\n");
        return;
    }

    printf("\nYour game collection:\n");
  for (i = 0; i < gameCount; i++) {
    printf("%d. %s | %s | $%.2f | %d\n",
           i + 1, games[i].title, games[i].platform,
           games[i].price, games[i].releaseYear);

    totalValue += games[i].price;
}

printf("Total collection value: $%.2f\n", totalValue);

}

int searchGame(const Game *games, int gameCount, const char *title) {
    int i;
    int j;

    for (i = 0; i < gameCount; i++) {
        for (j = 0; games[i].title[j] != '\0' && title[j] != '\0'; j++) {
            if (tolower((unsigned char)games[i].title[j]) !=
                tolower((unsigned char)title[j])) {
                break;
            }
        }
        if (games[i].title[j] == '\0' && title[j] == '\0') {
            return i;
        }
    }
    return -1;
}

void removeGame(Game *games, int *gameCount, int index) {
    int i;

    if (index < 0 || index >= *gameCount) {
        return;
    }
    for (i = index; i < *gameCount - 1; i++) {
        games[i] = games[i + 1];
    }
    (*gameCount)--;
}

void sortGames(Game *games, int gameCount) {
    int i;
    int j;

    for (i = 0; i < gameCount - 1; i++) {
        for (j = 0; j < gameCount - i - 1; j++) {
            if (strcmp(games[j].title, games[j + 1].title) > 0) {
                Game temporary = games[j];
                games[j] = games[j + 1];
                games[j + 1] = temporary;
            }
        }
    }
}

int saveGames(const Game *games, int gameCount) {
    FILE *file = fopen(DATA_FILE, "w");
    int i;
    int success = 1;

    if (file == NULL) {
        perror("Could not open games.txt for writing");
        return 0;
    }

    for (i = 0; i < gameCount; i++) {
        if (fprintf(file, "%s|%s|%.2f|%d\n",
                    games[i].title, games[i].platform,
                    games[i].price, games[i].releaseYear) < 0) {
            perror("Error writing games.txt");
            success = 0;
            break;
        }
    }

    if (fclose(file) != 0) {
        perror("Error closing games.txt");
        success = 0;
    }

    if (success) {
        printf("Saved %d game(s) to %s.\n", gameCount, DATA_FILE);
    }

    return success;
}
// Loads saved games from the data file.
int loadGames(Game **games, int *gameCount, int *capacity) {
    FILE *file;
    char line[INPUT_SIZE];

    file = fopen(DATA_FILE, "r");

    if (file == NULL) {
        if (errno == ENOENT) {
            return 0;
        }

        perror("Could not open games.txt");
        return -1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        Game newGame;
        char *title;
        char *platform;
        char *price;
        char *year;

        line[strcspn(line, "\n")] = '\0';

        title = strtok(line, "|");
        platform = strtok(NULL, "|");
        price = strtok(NULL, "|");
        year = strtok(NULL, "|");

        if (title == NULL || platform == NULL ||
            price == NULL || year == NULL) {
            continue;
        }

        if (strlen(title) >= TITLE_SIZE ||
            strlen(platform) >= PLATFORM_SIZE) {
            continue;
        }

        strcpy(newGame.title, title);
        strcpy(newGame.platform, platform);

        if (!parseDouble(price, &newGame.price) ||
            newGame.price < 0.0) {
            continue;
        }

        if (!parseInt(year, &newGame.releaseYear) ||
            newGame.releaseYear < 0) {
            continue;
        }

        if (*gameCount == *capacity) {
            int newCapacity = (*capacity == 0)
                ? INITIAL_CAPACITY : (*capacity * 2);

            Game *temporary = realloc(
                *games, (size_t)newCapacity * sizeof(Game));

            if (temporary == NULL) {
                printf("Not enough memory to load games.\n");
                fclose(file);
                return -1;
            }

            *games = temporary;
            *capacity = newCapacity;
        }

        (*games)[*gameCount] = newGame;
        (*gameCount)++;
    }

    if (ferror(file)) {
        perror("Error reading games.txt");
        fclose(file);
        return -1;
    }

    fclose(file);
    return *gameCount;
}