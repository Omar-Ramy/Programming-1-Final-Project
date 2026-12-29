#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "variables.h"
#include "game_logic.h"
#include "connect4board.h"
#include "save.h"
#include "display_functions.h"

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
            turnPos.row = row;
            turnPos.col = col;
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
    int score_total = 0;
    //    (drow,dcol)
    // 1- right dir (0,1)
    // 2- down dir (1,0)
    // 3- diagonal up (1,1)
    // 4- diagonal down (-1,1)
    int drow[4] = {0, 1, 1, -1};
    int dcol[4] = {1, 0, 1, 1};

    // reset highlight array on a new turn (in PvC, keep X's chain while Computer 'O' plays)
    if (!(pl[1].playerType == 1 && symbol == 'O'))
    {
        chainCount = 0;
    }

    for (int i = 0; i < 4; i++)
    {
        int forward = count_direction(b, pos, drow[i], dcol[i], symbol);
        int backward = count_direction(b, pos, -drow[i], -dcol[i], symbol);
        int count = 1 + forward + backward;
        // enter the if condition only if there is chain so the chain function work as intended
        if (count >= 4)
        {
            if (count == 4)
            {
                score_total += 100;
            }
            else if (count == 5)
            {
                score_total += 150;
            }
            else
            {
                score_total += 200;
            }

            // store all (row, col) positions belonging to this chain
            for (int step = -backward; step <= forward; step++)
            {
                int r = pos.row + step * drow[i];
                int c = pos.col + step * dcol[i];
                add_chain_pos(r, c);
            }
        }
    }

    if (symbol == 'X')
    {
        b->scoreP1 += score_total;
        pl[0].score = b->scoreP1;
    }
    else
    {
        b->scoreP2 += score_total;
        pl[1].score = b->scoreP2;
    }
}

int makeMove(player p, board *game_board, char move)
{
    if (turnPos.currMove >= MAX_STEP - 1)
    {
        return -3; // if board is maxed it will reject input
    }

    board tempBoard = *game_board;                          // create a temporary board to store the current state
    int status = put_X_O(&tempBoard, move - '1', p.symbol); // putting move in board
    if (status == -1)
    { // If input is outside range
        Alert("Invalid move. Please enter a number between 1 and 7.\n");
        return -1;
    }
    else if (status == -2)
    { // If column is full
        Alert("Column is full. Please choose another column.\n");
        return -1;
    }

    redoCredit = 0;                       // reset redo credit when a new move is made
    score(&tempBoard, turnPos, p.symbol); // update score

    tempBoard.turn = (tempBoard.turn == 1) ? 2 : 1; // switch turns

    turnPos.currMove++;               // increment current board index
    bd[turnPos.currMove] = tempBoard; // save the current board state

    return 0; // display the current board state
}

int undoMove()
{
    int steps = (pl[1].playerType == 1) ? 2 : 1;
    if (turnPos.currMove >= steps && bd[turnPos.currMove - steps].turn != 0)
    {
        turnPos.currMove -= steps;
        pl[0].score = bd[turnPos.currMove].scoreP1;
        pl[1].score = bd[turnPos.currMove].scoreP2;
        redoCredit += steps; // increment redo credit when undoing a move
        chainCount = 0;      // clear previous highlight on undo
    }
    else
    {
        Alert("No moves to undo.\n");
        return -1;
    }
    return 0;
}

int redoMove()
{
    int steps = (pl[1].playerType == 1) ? 2 : 1;
    if (turnPos.currMove < MAX_STEP - steps && bd[turnPos.currMove + steps].turn != 0 && redoCredit >= steps)
    {
        turnPos.currMove += steps;
        pl[0].score = bd[turnPos.currMove].scoreP1;
        pl[1].score = bd[turnPos.currMove].scoreP2;
        redoCredit -= steps; // decrement redo credit when redoing a move
        chainCount = 0;      // clear previous highlight on redo
    }
    else
    {
        Alert("No moves to redo.\n");
        return -1;
    }
    return 0;
}

void restart_game()
{
    // resets board to restart game
    initBoard(&bd[0]);
    // reset score of the board
    bd[0].scoreP1 = 0;
    bd[0].scoreP2 = 0;
    // reset score of the players
    pl[0].score = 0;
    pl[1].score = 0;
    // reset wins/loses/draws of players
    pl[0].win = 5; // 5 as we flag a win = 1 , lose = -1 , draw = 0
    pl[1].win = 5; // 5 as we flag a win = 1 , lose = -1 , draw = 0
    // reset turnPos.col/turnPos.row/turnPos.currMove
    turnPos.row = 0;
    turnPos.col = 0;
    turnPos.currMove = 0;
    // reset the credit of redo/undo
    redoCredit = 0;
    // reset highlighted chain positions
    chainCount = 0;
    // reset turns
    for (int i = 1; i < MAX_STEP; i++)
    {
        bd[i].turn = 0;
    }
}

int is_board_full(board *b)
{ // checks the row index 0 only as if it is full will exit
    for (int col = 0; col < MAX_COL; col++)
    {
        if (b->board[0][col] == ' ')
        {
            return 0;
        }
    }

    return 1;
}

int computer_move(player comp, board *b)
{
    // checks if the board is full
    if (is_board_full(b) == 1)
    {
        return -1;
    }

    int col;
    srand(time(NULL));
    // checks if there is a free space in the random col choosen
    do
    {
        col = rand() % MAX_COL;

    } while (b->board[0][col] != ' ');

    return makeMove(comp, b, col + '1');
}

void checkwin()

{
    if (pl[0].score > pl[1].score)
    {
        pl[0].win = 1;
        pl[1].win = -1;
    }
    else if (pl[0].score < pl[1].score)
    {
        pl[0].win = -1;
        pl[1].win = 1;
    }
    else
    {
        pl[0].win = 0;
        pl[1].win = 0;
    }
}

void add_chain_pos(int row, int col)
{
    // skip if this position is already stored
    for (int i = 0; i < chainCount; i++)
    {
        if (chain[i].row == row && chain[i].col == col)
        {
            return;
        }
    }

    if (chainCount < MAX_CHAIN)
    {
        chain[chainCount].row = row;
        chain[chainCount].col = col;
        chain[chainCount].currMove = 0; // currMove set to zero as it is not used and to evade garbage value
        chainCount++;
    }
}