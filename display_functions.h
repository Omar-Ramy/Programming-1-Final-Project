#ifndef DISPLAY_FUNCTIONS_H
#define DISPLAY_FUNCTIONS_H

#include <stdio.h>

// Intital Display Functions
void setInitialWindowSize();
void introScreen();
void getScreenSize(int *cols, int *rows);
void setInitialWindowSize();
void introScreen();
int choose();

void drawBorder(int x, int y, int w);
void clearScreen();
void moveCursor(int x, int y);
void hideCursor();
void showCursor();
void Alert(const char *str);
void printLeaderboard();


// Intital Display Functions
void setInitialWindowSize();
void introScreen();
void makebutton(int row,int col,char *data,int isSelected);
int choose();


#endif