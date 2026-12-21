#include <stdio.h>
#include "connect4board.h"

void printBoard(char board[MAX_ROW][MAX_COL]){
    printf("+---+---+---+---+---+---+---+\n");
    for(int r = 0; r < MAX_ROW; r++){
        printf("|");
        for(int c = 0; c < MAX_COL; c++) {
            printf(" %c |", board[r][c]);
        }
        printf("\n+---+---+---+---+---+---+---+\n");
    }
}

void initBoard(board *b) {
    for (int r = 0; r < MAX_ROW; r++) {
        for (int c = 0; c < MAX_COL; c++) {
            b->board[r][c] = ' ';
        }
    }
    b->turn = 1;
}

void clearScreen() {
    printf("\033[H\033[2J\033[3J"); // ANSI Escape codes for clearing the terminal
    fflush(stdout); // sends the output (cleared terminal) immediatly instead of waiting in the buffer
}