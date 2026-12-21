#ifndef VARIABLES_H
#define VARIABLES_H
#define MAX_NAME 200
#define MAX_ROW 6
#define MAX_COL 7
#define MAX_STEP 42
#define PLAYERS 2

// Struct for players
typedef struct
{
    char name[MAX_NAME];//becomes "Computer" if PVC (player type = 1)
    int age;
    char symbol;//symbol used in board (for fun ig yk having custom symbol :)
    int playerType;//0 if real person 1 if computer
    int score;
} player;

// struct for board (has built in redo uno)
typedef struct
{
    char board[MAX_ROW][MAX_COL]; // declaring board
    int turn;                     // this will be either 1 or 2 according to respecitve player
    //stores scores for player 1 and 2 (for undo and redo)
    int scoreP1;
    int scoreP2;
    /* data */
} board;

// struct for movement/position

typedef struct
{
    int row;
    int col;
    int currMove; // which board are you at (current step/move you are at) RANGE 0 - 41
    /* data */
} POS;

extern board bd[MAX_STEP]; // like book of 42 pages each page has move (max moves 42)
extern player pl[PLAYERS]; // declaring 2 players
extern POS turn;

#endif