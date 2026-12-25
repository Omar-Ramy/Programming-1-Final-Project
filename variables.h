#ifndef VARIABLES_H
#define VARIABLES_H
// Colors
#define RESET "\033[0m"
#define RED "\033[91m"   // grid lines, borders, dividers
#define BLUE "\033[94m"  // player names, ages, player headers
#define WHITE "\033[97m" // X and O pieces
#define YELLOW "\033[93m"
#define GREEN "\033[32m" // Option Chosen

#define MAX_NAME 200
#define MAX_ROW 6
#define MAX_COL 7
#define MAX_CHAIN (MAX_ROW * MAX_COL)
#define MAX_STEP 43
#define PLAYERS 2

// Struct for players
typedef struct
{
    char name[MAX_NAME]; // becomes "Computer" if PVC (player type = 1)
    int age;
    int playerType; // 0 if real person 1 if computer
    int score;
    int win; // if win = 1 if lose = -1 draw = 0 and 5 for still in progress
    char symbol;

} player;

// struct for board (has built in redo uno)
typedef struct
{
    char board[MAX_ROW][MAX_COL]; // declaring board
    int turn;                     // this will be either 1 or 2 according to respecitve player
    // stores scores for player 1 and 2 (for undo and redo)
    int scoreP1;
    int scoreP2;
    /* data */
} board;

// struct for movement/position

typedef struct
{
    int row;      // row where current move was played (0-5)
    int col;      // column where current move was played (0-6)
    int currMove; // which board are you at (current step/move you are at) RANGE 0 - 41
    /* data */

} POS;

extern board bd[MAX_STEP];   // like book of 43 (include the intial zero board) pages each page has move (max moves 42)
extern player pl[PLAYERS];   // declaring 2 players pl[0] = player 1 and pl[1] = player 2
extern POS turnPos;          // current turn position (row and col) and current move (which board you are at)
extern POS chain[MAX_CHAIN]; // array of (row, col) positions for newly formed chains
extern int chainCount;       // number of valid positions currently stored in chain[] // array for highlight position
#endif