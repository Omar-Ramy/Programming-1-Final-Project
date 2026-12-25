#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "variables.h"

int put_X_O(board *b, int col, char symbol);
int count_direction(board *b, POS pos, int drow, int dcol, char symbol);
void score(board *b, POS pos, char symbol);
int makeMove(player p, board *game_board, char move);
int undoMove();
int redoMove();
void restart_game();
int is_board_full(board *b);
int computer_move(player comp, board *b);
void checkwin();
void add_chain_pos(int row, int col);
#endif