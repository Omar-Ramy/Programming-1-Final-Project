#ifndef DISPLAY_FUNCTIONS_H
#define DISPLAY_FUNCTIONS_H
#include "variables.h"
#include "Leaderboard_Query.h"

#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77
#define ENTER 13
#define BTN_WIDTH 20
#define BTN_HEIGHT 5
#define INPUT_MAX 100   // most characters the user can type
#define MIN_AGE 1
#define MAX_AGE 120

typedef struct {
    int  id, s1, s2;
    char when[24], mode[8], p1[64], p2[64], result[16];
} MatchRow;

// Terminal helpers
void clearScreen();
void moveCursor(int x, int y);
void hideCursor();
void showCursor();
void getScreenSize(int *cols, int *rows);
void setInitialWindowSize();

// Drawing helpers
void drawBorder(int x, int y, int w);
void makebutton(int row, int col, char *data, int isSelected);
void Alert(const char *str);
char *uniInput(char *input, const char *prompt); // Usage: char name[INPUT_MAX + 1]; uniInput(name, "Enter Name");
int isValidName(const char *s);
int isValidAge(const char *s);
void askName(char *out, const char *prompt, const char *notSame);
int askAge(const char *prompt);


// Screens
void introScreen();
int choose();
void printLeaderboard(prof *recieve,int numofplayer);
int chooseLeaderboard();


//LeaderBoard Functions 
void takeLine(const char **p, char *out, size_t size);
MatchRow *parseMatches(const char *data, int *count);
int printMatches(const char *header, const char *data, int canFilter);

#endif