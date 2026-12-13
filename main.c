#include "helpers.h"

#include <stdlib.h>
#include <string.h>

int main(void) {  // Load saved games from the data file.

// Display the menu repeatedly until the user chooses to quit.

// Use a switch statement to handle each menu choice:
// 1. Add a game.
// 2. Display all games.
// 3. Search for a game.
// 4. Remove a game.
// 5. Sort the games.
// 6. Quit the program.

// Save the games to the data file before quitting.

// Free the dynamically allocated game array.
    Game *games = NULL;
    int gameCount = 0;
    int capacity = 0;
    int choice = -1;
    int loaded;

    loaded = loadGames(&games, &gameCount, &capacity);
    if (loaded > 0) {
        printf("Loaded %d game(s) from %s.\n", loaded, DATA_FILE);
    } else {
        printf("No saved games were loaded.\n");
    }
// WRITTEN WITHOUT AI
while (choice != 0) {
    char input[128];
        

        displayMenu();
        printf("Choose an option: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nInput ended. Saving and exiting.\n");
            break;
        }

        {
            char *end;
            long parsed = strtol(input, &end, 10);
            while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
                end++;
            }
            if (end == input || *end != '\0') {
                printf("Invalid menu choice. Enter a number from 0 to 6.\n");
                continue;
            }
            choice = (int)parsed;
        }

        switch (choice) {
            case 1: {
    Game newGame;

    printf("Enter game title: ");
    if (fgets(newGame.title, sizeof(newGame.title), stdin) == NULL) {
        printf("Could not read game title.\n");
        break;
    }
    newGame.title[strcspn(newGame.title, "\n")] = '\0';

    printf("Enter platform: ");
    if (fgets(newGame.platform, sizeof(newGame.platform), stdin) == NULL) {
        printf("Could not read platform.\n");
        break;
    }
    newGame.platform[strcspn(newGame.platform, "\n")] = '\0';

    printf("Enter price: ");
    if (fgets(input, sizeof(input), stdin) == NULL ||
        sscanf(input, "%lf", &newGame.price) != 1 ||
        newGame.price < 0.0) {
        printf("Invalid price.\n");
        break;
    }

    printf("Enter release year: ");
    if (fgets(input, sizeof(input), stdin) == NULL ||
        sscanf(input, "%d", &newGame.releaseYear) != 1 ||
        newGame.releaseYear < 0) {
        printf("Invalid release year.\n");
        break;
    }

    if (addGame(&games, &gameCount, &capacity, &newGame)) {
        if (!saveGames(games, gameCount)) {
            printf("Warning: Could not save the collection.\n");
        }
    }
    break;
}

            case 2:
                displayGames(games, gameCount);
                break;

            case 3: {
                char title[128];
                int found;

                if (gameCount == 0) {
                    printf("Your collection is empty.\n");
                    break;
                }
                printf("Enter the game title to search for: ");
                if (fgets(title, sizeof(title), stdin) == NULL) {
                    printf("Could not read the title.\n");
                    break;
                }
                title[strcspn(title, "\n")] = '\0';
                found = searchGame(games, gameCount, title);
                if (found >= 0) {
                    printf("Found: %s | %s | $%.2f | %d\n",
                           games[found].title, games[found].platform,
                           games[found].price, games[found].releaseYear);
                } else {
                    printf("No matching game was found.\n");
                }
                break;
            }

            case 4: {
                char inputNumber[128];
                char *end;
                long number;

                if (gameCount == 0) {
                    printf("Your collection is empty.\n");
                    break;
                }
                displayGames(games, gameCount);
                printf("Enter the number of the game to remove: ");
                if (fgets(inputNumber, sizeof(inputNumber), stdin) == NULL) {
                    printf("Could not read the selection.\n");
                    break;
                }
                number = strtol(inputNumber, &end, 10);
                while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
                    end++;
                }
                if (end == inputNumber || *end != '\0' ||
                    number < 1 || number > gameCount) {
                    printf("Invalid game number.\n");
                    break;
                }
                removeGame(games, &gameCount, (int)number - 1);
                printf("Game removed.\n");
                saveGames(games, gameCount);
                break;
            }

            case 5:
                sortGames(games, gameCount);
                printf("Games sorted by title.\n");
                displayGames(games, gameCount);
                saveGames(games, gameCount);
                break;

            case 6:
                saveGames(games, gameCount);
                break;

            case 0:
                saveGames(games, gameCount);
                printf("Goodbye!\n");
                break;

            default:
                printf("Invalid menu choice. Enter a number from 0 to 6.\n");
                choice = -1;
                break;
        }
    }

    free(games);
    return 0;
}
