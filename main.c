#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#include "connect4board.h"
#include "game_logic.h"
#include "save.h"
#include "variables.h"
#include "Leaderboard_Query.h"
#include "display_functions.h"
#include "options.h"

int main()
{

    int flag =0 ;
    setInitialWindowSize();
    introScreen();

    flag=choose();
    switch(flag){
        case 1: optionPvP();            break; // Start PvP board
        case 2: optionPvC();            break; // Start PvC board
        case 3: optionLoadGame();       break; // Start Load Game
        case 4: optionLeaderboard();    break; // Open Leaderboard Options
        case 5: optionRules();          break; // Open Rules Menu
        case 6: return 0;               break; // Exits Program
        default: break;
    }

    clearScreen();
    
    player p1 = {"Deyaa",19,0,0,0,'X'};
    player p2 = {"Farouk",19,0,0,0,'O'};
    int move;
    int round = 0;


    initBoard(&bd[0]);
    printFullBoard(bd[0], 1001, p1, p2, 0);
    printf("\nRound: %d", round);

    while((move = tolower(_getch())) != 'q'){
        switch (move)
        {
        case 'u':
            if(!undoMove()) round--;
            break;
        case 'r':
            if(!redoMove()) round++;
            break;
        case 'n':
            restart_game();
            round = 0;
            break;
        default:
            if(!makeMove((round%2)?p1:p2, &bd[round], move)) round++;
            break;
        }
        clearScreen();
        printFullBoard(bd[turnPos.currMove], 1001, p1, p2, 0);
        if(move == 'f'){
            Alert("Ello i am test thing\nDeyaa <3\nHAHA multiline WORKS");
        }
        
        printf("\nRound: %d", round);
    }

    
    //free(matchHistory);    

    //prof * test = highScore(&num); 
    //printf("success");

    //free(test);

    
    // initBoard(&bd[0]);
    // printBoard(bd[0].board);
    // //Initialising test data
    // strcpy(pl[0].name , "Dodo");
    // pl[0].playerType=10;
    // pl[0].score=10;
    // strcpy(pl[1].name , "Computers");
    // pl[1].score = 2500;
    // pl[1].playerType = 1;
    // turnPos.currMove = 0;

    // // testing save
    // //saveGame(generateID());
    // //testing recieving of menue data
    // //char * menu = loadgameMenuData();
    // //printf("\n%s" , menu);
    // //free(menu);
    // //testing game loading
    // loadGame(1903);
    // printBoard(bd[0].board);
    // saveGame(1111);
    // pl[0].win = 1;
    // pl[1].win = -1;
    // savePlayer();
    
    // HighestData * test;
    // char nameTest[] = "Dodo";
    // test = highestGame(nameTest);
    // free(test);

    
    return 0;
}