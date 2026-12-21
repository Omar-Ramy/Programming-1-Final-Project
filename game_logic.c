#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "variables.h"

int put_X_O(board *b, int col, char symbol)
{
    // checks for the col selected if in range of (0->6)
    if (col < 0 || col >= MAX_COL)
    {
        return 0;
    }
    // loops in the rows(elements) in selected col if there is free space to put symbol
    for (int row = MAX_ROW - 1; row >= 0; row--)
    {
        if (b->board[row][col] == ' ')
        {
            b->board[row][col] = symbol;
            return row;
        }
    }
    // if failed to find a empty row in col that dont contain (X - O)
    return 0;
}

// counts direction have points
int count_direction(board *b, int row, int col, int drow, int dcol, char symbol)
{
    int count = 0;
    int r = row + drow;
    int c = col + dcol;
    while (r > 0 && c > 0 && c < MAX_COL && r < MAX_ROW && b->board[r][c] == symbol)
    {
        count += 1;
        r += drow;
        c += dcol;
    }
    return count;
}

// counts score
int score(board *b, int row, int col, char symbol)
{
    int score_total = 0;
    //    (drow,dcol)
    // 1- right dir (0,1)
    // 2- down dir (1,0)
    // 3- diagonal up (1,1)
    // 4- diagonal down (-1,1)
    int drow[4] = {0, 1, 1, -1};
    int dcol[4] = {1, 0, 1, 1};

    for (int i = 0; i < 4; i++)
    {
        int forward = count_direction(b, row, col, drow[i], dcol[i], symbol);
        int backward = count_direction(b, row, col, -drow[i], -dcol[i], symbol);
        int count = 1 + forward + backward;

        if (count == 4)
        {
            score_total += 100;
        }
        else if (count == 5)
        {
            score_total += 150;
        }
        else if (count >= 6)
        {
            score_total += 200;
        }
    }

    return score_total;
}

void makeMove(player p, board *game_board){
    char move = getchar(); // character (number from 1 to 7)
    while(move < '1' || move > '7'){
        printf("Invalid move. Please enter a number between 1 and 7.\n");
        move = getchar();
    }
    switch (move-'1'){
        case 0: put_X_O(&game_board, 0, p.symbol); break;
        case 1: put_X_O(&game_board, 1, p.symbol); break;
        case 2: put_X_O(&game_board, 2, p.symbol); break;
        case 3: put_X_O(&game_board, 3, p.symbol); break;
        case 4: put_X_O(&game_board, 4, p.symbol); break;
        case 5: put_X_O(&game_board, 5, p.symbol); break;
        case 6: put_X_O(&game_board, 6, p.symbol); break;
    }
}