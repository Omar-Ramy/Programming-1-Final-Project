#ifndef CONNECT4BOARD_H
#define CONNECT4BOARD_H

#define BOARD_W 29          // width of the grid
#define HUD_W   68          // width of full HUD
#define HUD_H   20          // height of full HUD
#define FALLING_SPEED   50  // in ms, lower is faster

#include "variables.h"

void printBoard(char board[MAX_ROW][MAX_COL], int x, int y);
void initBoard(board *b);
void printFullBoard(board b, int gameID, player p1, player p2, int mode); // mode : 0 is PvP 1 is PvC


#endif