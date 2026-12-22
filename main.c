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
    // needs to make move random
    // needs to start in main so computer_move work
    srand(time(NULL));

    initBoard(&bd[0]);
    // printBoard(bd[0].board);
    // Initialising test data
    strcpy(pl[0].name, "Dodo");
    pl[0].playerType = 10;
    pl[0].score = 10;
    strcpy(pl[1].name, "Computers");
    pl[1].score = 2500;
    pl[1].playerType = 1;
    turnPos.currMove = 0;

    // testing save
    // saveGame(generateID());
    // testing recieving of menue data
    // char * menu = loadgameMenuData();
    // printf("\n%s" , menu);
    // free(menu);
    // testing game loading
    // loadGame(1903);
    // printBoard(bd[0].board);
    // saveGame(1111);
    // pl[0].win = 1;
    // pl[1].win = -1;
    // saveMatch(1903);
    // savePlayer();
    // prof test ;
    /*char * matchHistory = NULL;
    char name[] = "dodo";
    int status= searchPlayer(name , &test);
    printf("%s" , test.matchHistory);
    if (status)
    {
        printf("Fail");
    }

    free(matchHistory);    */

    // prof * test = highScore(&num);
    // printf("success");

    //free(test);
    //HighestData * test;
    //char nameTest[] = "Dodo";
    //test = highestGame(nameTest);
    //free(test);

    //char * test = fecthGamesSorted(2026,11,11);
    //printf("%s" , test);
    loadGame(1903);
    printBoard(bd[0].board);

    // free(test);
    HighestData *test;
    char nameTest[] = "Dodo";
    test = highestGame(nameTest);
    free(test);
    return 0;
}
