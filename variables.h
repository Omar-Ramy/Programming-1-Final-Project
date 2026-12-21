#ifndef VARIABLES_H
#define VARIABLES_H
//Colors
#define RESET "\033[0m"
#define RED   "\033[91m"   // grid lines, borders, dividers
#define BLUE  "\033[94m"   // player names, ages, player headers
#define WHITE "\033[97m"   // X and O pieces
#define YELLOW "\033[93m"
#define GREEN "\033[32m" // Option Chosen

#define MAX_NAME 200
#define MAX_ROW 6
#define MAX_COL 7
#define MAX_STEP 42
#define PLAYERS 2

// Struct for players
typedef struct
{
    char name[MAX_NAME];
    int age;
    char symbol;

   int score;

} player;

// struct for board (has built in redo uno)
typedef struct
{
    char board[MAX_ROW][MAX_COL]; // declaring board
    int turn;                     // this will be either 1 or 2 according to respecitve player

    /* data */
} board;

// struct for movement/position

typedef struct
{
    int row;
    int col;
    /* data */
    
} POS;

extern board bd[MAX_STEP]; // like book of 42 pages each page has move (max moves 42)
extern player pl[PLAYERS]; // declaring 2 players
extern POS turn;

#endif