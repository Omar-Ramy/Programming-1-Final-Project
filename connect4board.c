#include <stdio.h>
#include "connect4board.h"
#include "display_functions.h"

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