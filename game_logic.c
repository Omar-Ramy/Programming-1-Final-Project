#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "variables.h"

int put_X_O(board *b, int col, char symbol)
{
    // checks for the col selected if in range of (0->6)
    if (col < 0 || col >= MAX_COL)
    {
        return -1;
    }
    // loops in a the rows in selected col if there is free space to put piece
    for (int r = MAX_ROW - 1; r >= 0; r--)
    {
        if (b->board[r][col] == ' ')
        {
            b->board[r][col] = symbol;
            return r;
        }
    }
    // if failed to find a empty row in col that dont contain (X - O)
    return -1;
}
