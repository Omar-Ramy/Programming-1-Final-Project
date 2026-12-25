#include <stdio.h>
#include <conio.h>

#include "connect4board.h"
#include "display_functions.h"

void printBoard(char board[MAX_ROW][MAX_COL], int x, int y){
    moveCursor(x, y);
    printf("  1   2   3   4   5   6   7 ");

    moveCursor(x, y + 1);
    printf(RED "+---+---+---+---+---+---+---+");

    for (int r = 0; r < MAX_ROW; r++) {
        moveCursor(x, y + 2 + r * 2);
        printf("|");
        for (int c = 0; c < MAX_COL; c++) {
            printf(RESET WHITE " %c" RESET RED " |", board[r][c]);
        }

        moveCursor(x, y + 3 + r * 2);
        printf("+---+---+---+---+---+---+---+");
    }
    printf(RESET);
}

void initBoard(board *b) {
    b->scoreP1 = 0;
    b->scoreP2 = 0;
    for (int r = 0; r < MAX_ROW; r++) {
        for (int c = 0; c < MAX_COL; c++) {
            b->board[r][c] = ' ';
        }
    }
    b->turn = 1;
}

void printFullBoard(board b, int gameID, player p1, player p2, int mode){
    int cols, rows;
    getScreenSize(&cols, &rows);

    int hudX   = (cols - HUD_W) / 2 + 1;
    int boardX = (cols - BOARD_W) / 2 + 1;
    int top    = (rows - HUD_H) / 2 + 1;
    if (hudX   < 1) hudX   = 1;
    if (boardX < 1) boardX = 1;
    if (top    < 1) top    = 1;

    clearScreen();

    moveCursor(hudX, top);
    printf("CONNECT 4  |  Game ID: #%04d  |  Mode:%s  | Round: %d", gameID, (mode ? "PvC" : "PvP"), b.turn);

    moveCursor(hudX, top + 1);
    printf(BLUE "Player 1 (%c): %s (Age: %d)", p1.symbol, p1.name, p1.age);
    moveCursor(hudX + 55, top + 1);
    printf("Score: %d", b.scoreP1);

    moveCursor(hudX, top + 2);
    printf("Player 2 (%c): %s (Age: %d)", p2.symbol, p2.name, p2.age);
    moveCursor(hudX + 55, top + 2);
    printf("Score: %d" RESET, b.scoreP2);

    moveCursor(hudX, top + 3);
    printf(YELLOW "Current Turn: %s [%c]" RESET,
           (!((b.turn) % 2)) ? p1.name   : p2.name,
           (!((b.turn) % 2)) ? p1.symbol : p2.symbol);

    printBoard(b.board, boardX, top + 5);

    moveCursor(hudX, top + 19);
    printf(GREEN "[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit" RESET);

    fflush(stdout);
}

