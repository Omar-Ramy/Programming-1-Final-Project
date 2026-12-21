#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "variables.h"

int put_X_O(board *b, int col, char symbol);
int count_direction(board *b, int row, int col, int drow, int dcol, char piece);
int score(board *b, int row, int col, char piece);
int makeMove(player p, board *game_board, char move);
void undoMove();
void redoMove();

#endif