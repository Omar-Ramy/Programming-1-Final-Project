#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "variables.h"

int redoCredit = 0;

int put_X_O(board *b, int col, char symbol)
{
    // checks for the col selected if in range of (0->6)
    if (col < 0 || col >= MAX_COL)
    {
        return -1; // if the input is outside the range return -1
    }
    // loops in the rows(elements) in selected col if there is free space to put symbol
    for (int row = MAX_ROW - 1; row >= 0; row--)
    {
        if (b->board[row][col] == ' ')
        {
            b->board[row][col] = symbol;
            return 0;
        }
    }
    return -2; // if the column is full return -2
}

// counts direction have points
int count_direction(board *b, POS pos, int drow, int dcol, char symbol)
{
    int count = 0;
    int r = pos.row + drow;
    int c = pos.col + dcol;
    while (r >= 0 && c >= 0 && c < MAX_COL && r < MAX_ROW && b->board[r][c] == symbol)
    {
        count += 1;
        r += drow;
        c += dcol;
    }
    return count;
}

// counts score
void score(board *b, POS pos, char symbol)
{
    int row = pos.row;
    int col = pos.col;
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
        int forward = count_direction(b, pos, drow[i], dcol[i], symbol);
        int backward = count_direction(b, pos, -drow[i], -dcol[i], symbol);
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

    if(symbol == 'X') {
        b->scoreP1 += score_total;
    } else {
        b->scoreP2 += score_total;
    }
}

int makeMove(player p, board *game_board, char move){
    board tempBoard = *game_board; // create a temporary board to store the current state
    int status = put_X_O(&tempBoard, move - '1', p.symbol); // putting move in board
    if(status == -1){ // If input is outside range
        printf("Invalid move. Please enter a number between 1 and 7.\n");
        return -1;
    } 
    else if(status == -2){ // If column is full
        printf("Column is full. Please choose another column.\n");
        return -1;
    }
    
    redoCredit = 0; // reset redo credit when a new move is made
    score(&tempBoard, turnPos, p.symbol); // update score

    tempBoard.turn = (tempBoard.turn == 1) ? 2 : 1; // switch turns

    turnPos.currMove++; // increment current board index
    bd[turnPos.currMove] = tempBoard; // save the current board state
    
    return 0; // display the current board state
}

void undoMove(){
    if (turnPos.currMove > 0 && bd[turnPos.currMove - 1].turn != 0) {
        turnPos.currMove--;
        redoCredit++; // increment redo credit when undoing a move
    }
    else{
        printf("No moves to undo.\n");
    }
    //printBoard(bd[turnPos.currMove]); // display the previous board state
}

void redoMove(){
    if (turnPos.currMove < MAX_STEP - 1 && bd[turnPos.currMove + 1].turn != 0 && redoCredit > 0) {
        turnPos.currMove++;
        redoCredit--; // decrement redo credit when redoing a move
    }
    else{
        printf("No moves to redo.\n");
    }
    //printBoard(bd[turnPos.currMove]); // display the next board state
}

