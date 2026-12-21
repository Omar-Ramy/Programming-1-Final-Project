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
    //int flag = 0;
    //introScreen();


    clearScreen();
    
    player p1 = {"Deyaa",19, 'X', 0};
    player p2 = {"Farouk",19, 'O', 0};
    board test;


    initBoard(&test);
    printBoardNames(1001, p1, p2, 0, 1);
    printBoard(test.board);

    

    scanf("%d");

    return 0;
}
