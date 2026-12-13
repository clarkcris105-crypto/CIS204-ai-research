# C Programming Final Project -- Video Game Collection Manager

## 1. Program Purpose

**What problem will the program solve?**

Keeping track of a video game collection can become difficult as the
collection grows. A person may forget which games they own, which
platform each game uses, or how much each game cost.

**What will someone use the program to do?**

A user can add games, view the collection, search for a game by title,
remove a game, and sort the collection alphabetically.

**How does the program solve this problem?**

The program stores each game as a record in a dynamically growing array.
It saves the records in `games.txt` and loads them again when the
program starts. This lets the user keep the collection between program
runs.

## 2. Input, Output, and Memory Management

**What input will a user need to provide?**

The user enters a menu choice. To add a game, the user enters its title,
platform, price, and release year. The program puts those values into a
`Game` record and passes that record to `addGame()`. To search, the user
enters a title. To remove a game, the user enters the number shown
beside that game in the collection.

**What output is the program expected to generate?**

The program displays a menu and the games in the collection. It also
displays search results, messages confirming additions or removals, the
total value of the collection, and messages for invalid input or file
errors.

**What variables will the program need?**

-   `int choice` -- stores the menu option selected by the user.
-   `int gameCount` -- stores how many game records are currently in the
    array.
-   `int capacity` -- stores how many records can fit in the allocated
    array.
-   `Game *games` -- points to the dynamically allocated array of games.
-   `Game newGame` -- holds the information for the game currently being
    entered.
-   `char input[128]` -- temporarily holds text entered by the user.
-   `double price` -- holds the price entered for the new game before it
    is stored in the record.
-   `int releaseYear` -- holds the release year entered for the new
    game.
-   `int index` -- identifies a game's position in the array.

**Which data will live on the stack and which data will live on the
heap? Explain why.**

Local variables such as `choice`, `gameCount`, `capacity`, `newGame`,
and the input buffer are automatic local variables and normally live on
the stack. The array of `Game` records lives on the heap because the
program allocates it with `malloc()` and can make it larger with
`realloc()`. The number of games can change while the program runs, so
allocating the array on the heap allows it to grow when needed. The
`games` pointer itself is a local variable; the memory it points to is
on the heap.

**Estimate how many bytes the program will need to hold 10 records and
1,000 records. Show the arithmetic.**

The `Game` structure has `title[50]`, `platform[30]`, a `double` price,
and an `int` release year. Assuming 1 byte per `char`, 8 bytes per
`double`, and 4 bytes per `int`, the estimate is:

`50 + 30 + 8 + 4 = 92 bytes per record`

-   10 records: `92 × 10 = 920 bytes`
-   1,000 records: `92 × 1,000 = 92,000 bytes`

These are estimates. The compiler may add padding to align structure
members, so the actual size can be checked with `sizeof(Game)`. These
estimates do not include array-management overhead or unused capacity.

## 3. Functions Needed

The program will use these functions:

1.  `void displayMenu(void);` -- displays the available menu choices.
2.  `int addGame(Game **games, int *gameCount, int *capacity, const Game *newGame);`
    -- adds the game record received from `main()`. It grows the array
    with `realloc()` when the current capacity is full. It returns a
    success or failure value.
3.  `void displayGames(const Game *games, int gameCount);` -- loops
    through the records and displays each game. It also calculates and
    displays the total value of the collection.
4.  `int searchGame(const Game *games, int gameCount, const char *title);`
    -- searches for a title and returns its array index, or `-1` if the
    title is not found.
5.  `void removeGame(Game *games, int *gameCount, int index);` --
    removes a record by shifting the later records one position to the
    left and reducing the record count.
6.  `int saveGames(const Game *games, int gameCount);` -- writes the
    records to `games.txt`. It returns a success or failure value so the
    program can report if the file could not be opened or saved.
7.  `int loadGames(Game **games, int *gameCount, int *capacity);` --
    reads records from `games.txt`, grows the array when needed, and
    returns the number of records loaded.
8.  `void sortGames(Game *games, int gameCount);` -- sorts the records
    alphabetically by game title.

**Pointer function:** `addGame()` and `loadGames()` use pointer
parameters to update the array, record count, and capacity in `main()`.

**Return-value functions:** `searchGame()` returns a matching record's
index or `-1`. `saveGames()` returns a status value to show whether
saving succeeded. `loadGames()` returns the number of records loaded.

**Search function:** `searchGame()` checks the game titles to find the
requested title.

**Sort function:** `sortGames()` puts the game records in alphabetical
order by title.

**Function I will write myself without AI:** `displayGames()`. I will
write this function myself. It will use a loop to go through the game
records, display each game, and calculate the total value of the
collection.

## 4. Data Structures

**Define a simple struct to use in the program.**

``` c
typedef struct {
    char title[50];
    char platform[30];
    double price;
    int releaseYear;
} Game;
```

The `Game` structure keeps the information for one game together in one
record. The title and platform are character arrays for text. The price
and release year are numeric values.

**Why does a growing array fit the program better than a fixed-size
array?**

The program cannot know in advance how many games the user will enter. A
dynamic array can start with space for four records and grow with
`realloc()` when more space is needed. A fixed-size array would limit
the collection to a set number of games, even if the user wanted to add
more.

**Name one situation where a linked list would be a better choice.**

A linked list could be a better choice if a very large collection needed
frequent insertions and removals in the middle. A linked list can make
those changes without shifting all the later records. For this program,
an array is simpler because the collection is also displayed and sorted,
and the program can access records by index.

## 5. File Responsibilities

**`main.c`**

Contains `main()`. It initializes the array pointer, record count, and
capacity; loads saved records; gets the user's menu choice and game
information; calls the helper functions; saves changes; and frees the
allocated array before exiting.

**`helpers.h`**

Contains the `Game` structure, constants such as the initial array
capacity and data-file name, required standard-library includes, and
function prototypes shared by `main.c` and `helpers.c`.

**`helpers.c`**

Contains the helper function definitions for displaying the menu,
adding, displaying, searching, removing, sorting, saving, and loading
game records. It also contains private functions for reading and
validating input.

**Data file: `games.txt`**

Stores one game per line. Each line uses this format:

`title|platform|price|releaseYear`

Example:

``` text
Minecraft|PC|29.99|2011
Grand Theft Auto V|PlayStation|39.99|2013
```

The vertical bar (`|`) separates the four fields, so the program does
not allow that character inside a title or platform.

## 6. Test Plan

  ----------------------------------------------------------------------------------------------------------
  Test case         Input             Expected output                                      Why the case
                                                                                           matters
  ----------------- ----------------- ---------------------------------------------------- -----------------
  Normal input      Choose Add and    The game is added and displayed with the entered     Confirms the
                    enter             details.                                             normal
                    `Minecraft`,                                                           add-and-view
                    `PC`, `29.99`,                                                         workflow.
                    and `2011`; then                                                       
                    view the                                                               
                    collection.                                                            

  Boundary value    Add a game with a The record is accepted and its price displays as     Confirms that
                    price of `0.00`   `$0.00`.                                             zero is treated
                    and a valid                                                            as a valid price.
                    release year.                                                          

  Invalid input     Type `abc` at the The program displays                                 Checks that
                    menu prompt.      `Invalid menu choice. Enter a number from 0 to 6.`   nonnumeric menu
                                      and shows the menu again.                            input does not
                                                                                           crash the
                                                                                           program.

  Empty collection  Start with an     The program displays exactly:                        Checks the
                    empty collection  `Your collection is empty.`                          program's
                    and choose View                                                        behavior when
                    All Games.                                                             there are no
                                                                                           records to
                                                                                           display.

  Array growth      Start with an     The array grows from 4 to 8 records of capacity, and Confirms that
                    empty collection  all 5 games can be displayed.                        `realloc()`
                    and an initial                                                         expands the array
                    capacity of 4.                                                         after the initial
                    Add 5 games.                                                           four spaces are
                                                                                           filled.

  Save and reload   Add a game, quit, The previously added game appears after the program  Confirms that
                    start the program restarts.                                            records are saved
                    again, and view                                                        in and loaded
                    the collection.                                                        from the data
                                                                                           file.

  Search and not    Search for a      The program displays `No matching game was found.`   Checks the
  found             title that is not                                                      unsuccessful
                    in the                                                                 search path.
                    collection.                                                            

  Remove a record   Remove a          The selected game is gone and the other records      Checks removal
                    displayed game by remain.                                              and shifting the
                    its list number,                                                       remaining array
                    then view the                                                          records.
                    collection.                                                            
  ----------------------------------------------------------------------------------------------------------

## 7. Research Plan

I will use AI as a coding assistant while still reviewing and testing
the C program myself. I will work through the assignment requirements
and make sure I understand the purpose of each function and data
structure before using it in the program.

I will use AI to help explain pointers, arrays of structures,
`malloc()`, `realloc()`, and `free()`. I will also ask for explanations
of safe input, validation, and file operations such as `fopen()`,
`fgets()`, and `fprintf()`. I will review suggestions and compare them
with class examples instead of assuming generated code is correct.

After adding or changing a function, I will compile the program and test
it. I will use the test plan in this README to check normal input,
boundary values, invalid input, an empty collection, array growth,
searching, removing, and saving data between program runs. If I get a
compiler error or unexpected output, I will provide the relevant code
and error message and ask for an explanation. I will make sure I
understand any correction and test the program again. I will keep
screenshots of the AI questions and responses, code changes, and test
results as documentation of my work.

**Example AI prompts:**

1.  "Explain how a pointer to an array of structures works in C, using a
    small example."
2.  "Explain how to use `realloc()` without losing the original pointer
    if memory allocation fails."
3.  "Explain how a function can receive a structure as a parameter and
    add it to a dynamic array."
4.  "Explain how to read and write pipe-separated records in a text file
    in C."
5.  "Here is my compiler error and the function that caused it. Explain
    the problem and how I can correct it."
