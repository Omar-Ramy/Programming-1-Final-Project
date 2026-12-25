#include <stdio.h>
#include <conio.h>
#include <string.h> // wanted for memcpy
// memcpy(dest, src, n) copies n bytes of memory from src to dest.  like strcpy but for just data not specifcally strings
#include <windows.h>

#include "connect4board.h"
#include "display_functions.h"

void printBoard(char board[MAX_ROW][MAX_COL], int x, int y){
    int highlight[MAX_ROW][MAX_COL]={0}; 
    for(int k=0;k<chainCount;k++)
    {
        int r=chain[k].row;
        int c=chain[k].col;
        if(r>=0 && r<MAX_ROW && c>=0 && c<MAX_COL )
        {
            highlight[r][c]=1;
        }
    }
    static char prev[MAX_ROW][MAX_COL];   // the board as it was last drawn
    int newR[2], newC[2], n = 0;

    // find the pieces that weren't there last time
    for (int r = 0; r < MAX_ROW; r++)
        for (int c = 0; c < MAX_COL; c++)
            if (prev[r][c] == ' ' && board[r][c] != ' ') {
                if (n < 2) { newR[n] = r; newC[n] = c; }
                n++;
            }
    if (n > 2) n = 0;                     // loaded game, so don't animate

    // in PvC two pieces appear at once: X has to fall first
    if (n == 2 && board[newR[0]][newC[0]] == 'O') {
        int tr = newR[0], tc = newC[0];
        newR[0] = newR[1]; newC[0] = newC[1];
        newR[1] = tr;      newC[1] = tc;
    }

    moveCursor(x, y);
    printf("  1   2   3   4   5   6   7 ");

    moveCursor(x, y + 1);
    printf(RED "+---+---+---+---+---+---+---+");

    for (int r = 0; r < MAX_ROW; r++) {
        moveCursor(x, y + 2 + r * 2);
        printf("|");
        for (int c = 0; c < MAX_COL; c++) {
            char cell = board[r][c];
            for (int i = 0; i < n; i++){   // leave new pieces blank for now
                if (newR[i] == r && newC[i] == c) cell = ' ';
            }
                if(highlight[r][c]==1)
                {
                     printf(RESET GREEN " %c" RESET RED " |", cell);     // cell that has piece
                }
                else
                {
                     printf(RESET WHITE " %c" RESET RED " |", cell);
                }
            
        }

        moveCursor(x, y + 3 + r * 2);
        printf("+---+---+---+---+---+---+---+");
    }

    // Main falling logic, drop each new piece down its column
    for (int i = 0; i < n; i++) {
        int col = x + 2 + newC[i] * 4;
        for (int r = 0; r <= newR[i]; r++) {
            moveCursor(col, y + 2 + r * 2);
            printf(WHITE "%c", board[newR[i]][newC[i]]);
            fflush(stdout);
            if (r < newR[i]) {
                Sleep(FALLING_SPEED);
                moveCursor(col, y + 2 + r * 2);
                printf(" ");
            }
        }
    }
    for(int k=0;k<chainCount;k++)
    {
         int r=chain[k].row;
        int c=chain[k].col;
        if(r>=0 && r<MAX_ROW && c>=0 && c<MAX_COL )
        {
             moveCursor(x+2+c*4, y + 2 + r * 2);
             printf(YELLOW"%c",board[r][c]);
        }
    }
    printf(RESET);
    fflush(stdout);


    memcpy(prev, board, sizeof prev);     // remember for next time VERY IMPORTANT
    chainCount=0;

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

