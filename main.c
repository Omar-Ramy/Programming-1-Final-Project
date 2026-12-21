#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "connect4board.h"
#include "game_logic.h"
#include "save.h"
#include "variables.h"
#include "Leaderboard_Query.h"

int main()
{
    printf("Ben\n");
    

    board test;
    current_bd = 0;
    initBoard(&test);
    printBoard(test.board);

    return 0;
}
