# C Programming Final Project – Video Game Collection Manager

> **Student note:** This is a working project draft. Your instructor says the initial design must be your own work. Review this document, change the design choices to match your own thinking, and make sure you can explain every section before submitting it.

## 1. Program Purpose

**Identify a problem that will be solved by your program?**

Keeping track of a video game collection can become difficult as the collection grows. A person may forget which games they own, which platform each game uses, or how much they paid.

**What will someone use your program to do?**

A user can add games, view the collection, search for a game by title, remove a game, and sort the collection alphabetically.

**How does your program solve this problem?**

The program stores each game as a record in a dynamically growing array. It can save the records to `games.txt` and load them again the next time the program starts.

## 2. Input, Output, and Memory Management

**What input(s) will a user need to provide?**

The user enters a menu choice. When adding a game, the user enters its title, platform, price, and release year. When searching, the user enters a title. When removing, the user enters the number of the game to remove.

**What output is the program expected to generate?**

The program displays a menu, game records, search results, and messages confirming additions or removals. It also displays validation and file-error messages when needed.

**What variables will your program need to define?**

- `int choice` – the selected menu option.
- `int gameCount` – the number of records currently stored.
- `int capacity` – the number of records the allocated array can hold.
- `Game *games` – pointer to the dynamically allocated array.
- `Game newGame` – temporary record being entered.
- `char input[128]` – temporary input buffer.
- `double price` – the game's price.
- `int releaseYear` – the game's release year.
- `int index` – a record's position in the array.

**Identify which of your program's data will live on the stack and which data will live on the heap? Explain why.**

Local variables such as `choice`, `gameCount`, `capacity`, `newGame`, and the input buffer are automatic local variables and normally live on the stack. The array of `Game` records is allocated on the heap with `malloc()` and expanded with `realloc()`. The heap is appropriate because the number of games is not known in advance and can change while the program runs. The pointer variable itself is local, but the memory it points to is on the heap.

**Estimate how many bytes your program will need to hold 10 records and 1,000 records. Show the arithmetic you used.**

The structure has `title[50]`, `platform[30]`, `double price`, and `int releaseYear`. Assuming 1 byte per `char`, 8 bytes per `double`, and 4 bytes per `int`, the member-size estimate is:

`50 + 30 + 8 + 4 = 92 bytes per record`

- 10 records: `92 × 10 = 920 bytes`
- 1,000 records: `92 × 1,000 = 92,000 bytes`

These are estimates. The compiler may add structure padding for alignment, so the actual size should be checked with `sizeof(Game)` in Part 2. The estimate also excludes array-management overhead and unused capacity.

## 3. Functions Needed

The program will use these functions:

1. `void displayMenu(void);` – displays the menu.
2. `int addGame(Game **games, int *gameCount, int *capacity);` – asks for a game, grows the array if needed, and adds the record. It changes the array and count through pointers.
3. `void displayGames(const Game *games, int gameCount);` – displays all records.
4. `int searchGame(const Game *games, int gameCount, const char *title);` – searches for a title and returns its index or `-1`.
5. `void removeGame(Game *games, int *gameCount, int index);` – removes a record by shifting later records.
6. `void saveGames(const Game *games, int gameCount);` – saves records to `games.txt`.
7. `int loadGames(Game **games, int *gameCount, int *capacity);` – loads records from `games.txt` and grows the array as needed.
8. `void sortGames(Game *games, int gameCount);` – sorts records alphabetically by title.

**Pointer function:** `addGame()` and `loadGames()` update the array, count, and capacity through pointers.

**Search function:** `searchGame()` searches for a title.

**Sort function:** `sortGames()` sorts the records alphabetically.

Function I will write myself without AI: displayGames(). I will write this function myself. It will loop through the game records, display each game, and calculate the total value of the collection.

## 4. Data Structures

**Define a simple struct to use in your program.**

```c
typedef struct {
    char title[50];
    char platform[30];
    double price;
    int releaseYear;
} Game;
```

This structure represents one video game. The title and platform are strings, while price and release year are numeric values.

**Why does a growing array fit your program better than a fixed-size array?**

The user may own a small or large number of games, and the program does not know the final number when it starts. A dynamic array can grow with `realloc()` as records are added. A fixed-size array would impose an arbitrary maximum.

**Name one situation where a linked list would be the better choice.**

A linked list could be a better choice if records were frequently inserted and removed in the middle of a very large collection, because those operations would not require shifting every later array element. A linked list would have additional pointer and memory-allocation overhead.

## 5. File Responsibilities

**main.c**

Contains `main()`, initializes the array, loads saved records, displays the menu, calls the helper functions, saves changes, and frees allocated memory before exiting.

**helpers.h**

Contains the `Game` structure definition, required standard-library includes, and function prototypes shared by `main.c` and `helpers.c`.

**helpers.c**

Contains the function definitions for menu display, adding, displaying, searching, removing, sorting, saving, and loading game records. It also contains private input and validation helpers.

**Data file: games.txt**

Stores one game per line. Each line uses this format:

`title|platform|price|releaseYear`

Example:

```text
Minecraft|PC|29.99|2011
Grand Theft Auto V|PlayStation|39.99|2013
```

The program does not allow `|` inside a title or platform because that character separates fields.

## 6. Test Plan

| Test case | Input | Expected output | Why the case matters |
|---|---|---|---|
| Normal input | Choose Add and enter `Minecraft`, `PC`, `29.99`, `2011`; then view games. | The game is added and displayed with the entered details. | Confirms the normal add-and-view workflow. |
| Boundary value | Add a game with a price of `0.00` and a valid year. | The record is accepted and its price displays as `$0.00`. | Confirms that zero is treated as a valid price. |
| Invalid input | Type `abc` at the menu prompt. | The program reports an invalid choice and displays the menu again. | Checks that nonnumeric menu input does not crash the program. |
| Empty collection | Start with no `games.txt` file and choose View or Search. | The program reports that the collection is empty or no match was found. | Checks empty-list behavior. |
| Array growth | Add at least 12 games. | All records can be displayed; the array capacity grows beyond its initial allocation. | Exercises `realloc()` rather than only the initial allocation. |
| Save and reload | Add a game, quit, start the program again, and view the collection. | The previously added game appears after restart. | Confirms persistent file storage. |
| Search and not found | Search for a title that is not in the collection. | The program reports that no matching game was found. | Checks the unsuccessful search path. |
| Remove a record | Remove a displayed game by its list number, then view the collection. | The selected game is gone and the other records remain. | Checks removal and array shifting. |

## 7. Research Plan

I plan to use AI as a coding assistant while still reviewing and testing the C program myself. I will begin with the project design and use the assignment requirements to decide what information each game record needs and what operations the program should support. As I code, I will ask AI for help with one function or one programming concept at a time instead of asking it to create the entire project without explanation.

I will use AI to review how the `Game` structure is declared and how an array of structures is allocated dynamically. I will ask for explanations of pointers, pointer parameters, `malloc()`, `realloc()`, and `free()` because incorrect memory management can cause crashes or memory leaks. I will also ask for help with reading user input safely, validating numeric values, and handling file operations with `fopen()`, `fgets()`, and `fprintf()`.

After each major function is added, I will compile the program and test it before moving on. I will use the test plan in this README to check normal input, boundary values, invalid input, an empty collection, array growth, searching, removing, and saving data between program runs. If I receive a compiler error or unexpected output, I will give AI the relevant code and exact error message and ask it to explain the cause. I will then review the suggested correction, make sure I understand it, and run the test again. I will not assume generated code is automatically correct. I will compare it with class examples and keep screenshots of my AI questions, responses, code changes, and test results as documentation of my process.

**Example AI prompts:**

1. "Explain how a pointer to a struct array works in C, using a small example."
2. "Review this `realloc()` code and explain how to avoid losing the original pointer if allocation fails."
3. "Help me write and understand a function that searches an array of Game structures by title."
4. "Explain how to read and write pipe-separated records in a text file in C."
5. "Here is my compiler error and the function that caused it. Explain the problem and suggest a correction."
