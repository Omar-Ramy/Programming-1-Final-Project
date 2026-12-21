#ifndef CONNECT4BOARD_H
#define CONNECT4BOARD_H

#include "variables.h"

void printBoard(char board[MAX_ROW][MAX_COL]);
void initBoard(board *b);
void printFullBoard(board b, int gameID, player p1, player p2, int mode); // mode : 0 is PvP 1 is PvC


#endif