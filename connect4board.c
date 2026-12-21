#include <stdio.h>
#include <conio.h>

#include "connect4board.h"
#include "display_functions.h"

void printBoard(char board[MAX_ROW][MAX_COL]){
    printf("\t\t  1   2   3   4   5   6   7 \t\t\n");
    printf(RED"\t\t+---+---+---+---+---+---+---+\t\t\n");
    for(int r = 0; r < MAX_ROW; r++){
        printf("\t\t|");
        for(int c = 0; c < MAX_COL; c++) {
            printf(RESET WHITE" %c"RESET RED" |", board[r][c]);
        }
        printf("\n\t\t+---+---+---+---+---+---+---+\t\t\n");
    }
    printf(RESET);

    printf(GREEN"[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit"RESET);
}

void initBoard(board *b) {
    for (int r = 0; r < MAX_ROW; r++) {
        for (int c = 0; c < MAX_COL; c++) {
            b->board[r][c] = ' ';
        }
    }
    b->turn = 1;
}

void printFullBoard(board b, int gameID, player p1, player p2, int mode){
    printf("CONNECT 4  |  Game ID: #%04d  |  Mode:%s\n", gameID, (mode?"PvC":"PvP"));
    printf(BLUE"Player 1 (%c): %s (Age: %d)\t\t Score: %d\n",p1.symbol,p1.name, p1.age, b.scoreP1);
    printf("Player 2 (%c): %s (Age: %d)\t\t Score: %d\n"RESET,p2.symbol ,p2.name, p2.age, b.scoreP2);
    printf(YELLOW"Current Turn: %s [%c]\n"RESET, (!((b.turn)%2))?p1.name:p2.name, (!((b.turn)%2))?p1.symbol:p2.symbol);
    printf("\n");
    printBoard(b.board);

}

