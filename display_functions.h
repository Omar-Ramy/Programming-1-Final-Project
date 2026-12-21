#ifndef DISPLAY_FUNCTIONS_H
#define DISPLAY_FUNCTIONS_H

#include <stdio.h>

void clearScreen() {
    printf("\033[H\033[2J\033[3J"); // ANSI Escape codes for clearing the terminal
    fflush(stdout); // sends the output (cleared terminal) immediatly instead of waiting in the buffer
}

void moveCursor(int x, int y){
    printf("\033[%d;%dH", y, x); // moves the cursor to coordinates x and y in the terminal
}

void hideCursor(){
    printf("\033[?25l"); // ANSI escape code for hiding the cursor
}

void showCursor(){
    printf("\033[?25h"); // ANSI escape code for showing the cursor
}

#endif