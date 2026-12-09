#include "helpers.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_SIZE 256

static int readLine(const char *prompt, char *buffer, size_t size) {
    int ch;
    size_t length;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the rest of an overlong input line. */
        }
    }

    return 1;
}

static void trimWhitespace(char *text) {
    char *start = text;
    size_t length;

    while (isspace((unsigned char)*start)) {
        start++;
    }
    if (start != text) {
        memmove(text, start, strlen(start) + 1);
    }

    length = strlen(text);
    while (length > 0 && isspace((unsigned char)text[length - 1])) {
        text[--length] = '\0';
    }
}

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

static int containsSeparator(const char *text) {
    return strchr(text, '|') != NULL;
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

int addGame(Game **games, int *gameCount, int *capacity) {
    Game newGame;
    char input[INPUT_SIZE];
    double price;
    int year;
    Game *temporary;

    if (!readLine("Game title: ", newGame.title, sizeof(newGame.title))) {
        return 0;
    }
    trimWhitespace(newGame.title);
    if (newGame.title[0] == '\0' || containsSeparator(newGame.title)) {
        printf("Title cannot be empty or contain '|'. Game not added.\n");
        return 0;
    }

    if (!readLine("Platform: ", newGame.platform, sizeof(newGame.platform))) {
        return 0;
    }
    trimWhitespace(newGame.platform);
    if (newGame.platform[0] == '\0' || containsSeparator(newGame.platform)) {
        printf("Platform cannot be empty or contain '|'. Game not added.\n");
        return 0;
    }

    if (!readLine("Price (0 or greater): ", input, sizeof(input)) ||
        !parseDouble(input, &price) || price < 0.0) {
        printf("Invalid price. Enter a number that is zero or greater.\n");
        return 0;
    }

    if (!readLine("Release year: ", input, sizeof(input)) ||
        !parseInt(input, &year) || year < 0) {
        printf("Invalid release year. Enter a nonnegative whole number.\n");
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

    newGame.price = price;
    newGame.releaseYear = year;
    (*games)[*gameCount] = newGame;
    (*gameCount)++;

    printf("Game added successfully.\n");
    return 1;
}

void displayGames(const Game *games, int gameCount) {// WRITTEN WITHOUT AI}
    int i;

    if (gameCount == 0) {
        printf("Your collection is empty.\n");
        return;
    }

    printf("\nYour game collection:\n");
    for (i = 0; i < gameCount; i++) {
        printf("%d. %s | %s | $%.2f | %d\n",
               i + 1, games[i].title, games[i].platform,
               games[i].price, games[i].releaseYear);
    }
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

void saveGames(const Game *games, int gameCount) {
    FILE *file = fopen(DATA_FILE, "w");
    int i;

    if (file == NULL) {
        perror("Could not open games.txt for writing");
        return;
    }

    for (i = 0; i < gameCount; i++) {
        if (fprintf(file, "%s|%s|%.2f|%d\n",
                    games[i].title, games[i].platform,
                    games[i].price, games[i].releaseYear) < 0) {
            perror("Error writing games.txt");
            break;
        }
    }

    if (fclose(file) != 0) {
        perror("Error closing games.txt");
    } else {
        printf("Saved %d game(s) to %s.\n", gameCount, DATA_FILE);
    }
}

int loadGames(Game **games, int *gameCount, int *capacity) {
    FILE *file = fopen(DATA_FILE, "r");
    char line[INPUT_SIZE];
    int loaded = 0;

    if (file == NULL) {
        if (errno != ENOENT) {
            perror("Could not open games.txt");
        }
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        Game game;
        char *title;
        char *platform;
        char *priceText;
        char *yearText;
        char *newline = strchr(line, '\n');
        double price;
        int year;
        Game *temporary;

        if (newline != NULL) {
            *newline = '\0';
        }

        title = strtok(line, "|");
        platform = strtok(NULL, "|");
        priceText = strtok(NULL, "|");
        yearText = strtok(NULL, "|");

        if (title == NULL || platform == NULL || priceText == NULL ||
            yearText == NULL || strtok(NULL, "|") != NULL ||
            strlen(title) >= sizeof(game.title) ||
            strlen(platform) >= sizeof(game.platform) ||
            !parseDouble(priceText, &price) || price < 0.0 ||
            !parseInt(yearText, &year) || year < 0) {
            printf("Skipping an invalid record in %s.\n", DATA_FILE);
            continue;
        }

        strcpy(game.title, title);
        strcpy(game.platform, platform);
        game.price = price;
        game.releaseYear = year;

        if (*gameCount == *capacity) {
            int newCapacity = (*capacity == 0) ? INITIAL_CAPACITY : (*capacity * 2);
            temporary = realloc(*games, (size_t)newCapacity * sizeof(Game));
            if (temporary == NULL) {
                printf("Not enough memory to load more games.\n");
                break;
            }
            *games = temporary;
            *capacity = newCapacity;
        }

        (*games)[*gameCount] = game;
        (*gameCount)++;
        loaded++;
    }

    fclose(file);
    return loaded;
}
