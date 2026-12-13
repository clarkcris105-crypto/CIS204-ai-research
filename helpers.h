#ifndef HELPERS_H
#define HELPERS_H

#include <stdio.h>

#define TITLE_SIZE 50
#define PLATFORM_SIZE 30
#define INITIAL_CAPACITY 4
#define DATA_FILE "games.txt"

typedef struct {
    char title[TITLE_SIZE];
    char platform[PLATFORM_SIZE];
    double price;
    int releaseYear;
} Game;

void displayMenu(void);
int addGame(Game **games, int *gameCount, int *capacity, const Game *newGame);
void displayGames(const Game *games, int gameCount);
int searchGame(const Game *games, int gameCount, const char *title);
void removeGame(Game *games, int *gameCount, int index);
int saveGames(const Game *games, int gameCount);
int loadGames(Game **games, int *gameCount, int *capacity);
void sortGames(Game *games, int gameCount);

#endif
