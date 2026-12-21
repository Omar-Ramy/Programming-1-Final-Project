#ifndef DISPLAY_FUNCTIONS_H
#define DISPLAY_FUNCTIONS_H

#include <stdio.h>

void clearScreen();
void moveCursor(int x, int y);
void hideCursor();
void showCursor();

// Intital Display Functions
void setInitialWindowSize();
void introScreen();
void choose();

#endif