#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "connect4board.h"
#include "game_logic.h"
#include "save.h"
#include "variables.h"
#include "Leaderboard_Query.h"
#include "display_functions.h"

int main()
{
    int flag = 0;
    introScreen();

    // board test;
    // initBoard(&test);
    // put_X_O(&test, 0, 'x');
    // put_X_O(&test, 1, 'x');
    // put_X_O(&test, 0, '0');
    // printBoard(test.board);
    choose();

    return 0;
}
