#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "connect4board.h"
#include "game_logic.h"
#include "save.h"
#include "variables.h"
#include "Leaderboard_Query.h"

int main()
{
    printf("Ben\n");
    


    initBoard(&bd[0]);
    printBoard(bd[0].board);
    //Initialising test data
    strcpy(pl[0].name , "Dodo");
    pl[0].playerType=0;
    pl[0].score=0;
    strcpy(pl[1].name , "Computer");
    pl[1].score = 1;
    pl[1].playerType = 1;
    turn.currMove = 0;

    // testing save
    //saveGame(generateID());
    //testing recieving of menue data
    //char * menu = loadgameMenuData();
    //printf("\n%s" , menu);
    //free(menu);
    //testing game loading
    loadGame(1903);
    printBoard(bd[0].board);
    saveGame(1111);
    return 0;
}
