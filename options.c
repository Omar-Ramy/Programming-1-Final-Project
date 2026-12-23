#include <stdio.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>

#include "connect4board.h"
#include "game_logic.h"
#include "save.h"
#include "variables.h"
#include "Leaderboard_Query.h"
#include "display_functions.h"
#include "options.h"

void optionPvP(int id, int isLoaded) 
{ 
    clearScreen();
    
    char name1[INPUT_MAX + 1], name2[INPUT_MAX + 1];

    askName(name1, "Enter Name 1: ", NULL);
    askName(name2, "Enter Name 2: ", name1);
    int age1 = askAge("Enter Age 1: ");
    int age2 = askAge("Enter Age 2: ");
    clearScreen();

    pl[0] = (player){"", age1, 0, 0, 0, 'X'};
    snprintf(pl[0].name, sizeof pl[0].name, "%s", name1);

    pl[1] = (player){"", age2, 0, 0, 0, 'O'};
    snprintf(pl[1].name, sizeof pl[1].name, "%s", name2);
    int move;
    int round;
    
    if (!isLoaded){ 
        initBoard(&bd[0]);
        id = generateID();
        round = 0;
    }
    else round = bd[0].turn;

    printFullBoard(bd[0], id, pl[0], pl[1], 0);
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
                isLoaded=0;
                break;
            case 's':
                saveGame(id);
                break;
            default:
                if(!makeMove((turnPos.currMove%2)?pl[0]:pl[1], &bd[turnPos.currMove], move)) round++;
                break;
        }
        clearScreen();
        printFullBoard(bd[turnPos.currMove], id, pl[0], pl[1], 0);
        bd[turnPos.currMove].turn = round;

        if(round==42){
            saveMatch(id);
            Alert("GG!");
            break;
        }
        
        printf("\nRound: %d", round);
    }
    restart_game();
    return ;
}
void optionPvC(int id, int isLoaded) 
{ 
    clearScreen();
    
    pl[0] = (player){"Deyaa",19,0,0,0,'X'};
    pl[1] = (player){"Computer",99999,1,0,0,'O'};
    int move;
    int round;
    
    if (!isLoaded){ 
        initBoard(&bd[0]);
        id = generateID();
        round = 0;
    }
    else round = bd[0].turn;

    printFullBoard(bd[0], id, pl[0], pl[1], pl[1].playerType);
    printf("\nRound: %d", round);

    while((move = tolower(_getch())) != 'q'){
        switch (move)
        {
            case 'u':
                if(!undoMove()) round-=2;
                break;
            case 'r':
                if(!redoMove()) round+=2;
                break;
            case 'n':
                restart_game();
                round = 0;
                isLoaded=0;
                break;
            case 's':
                saveGame(id);
                break;
            default:
                if(!makeMove(pl[0], &bd[turnPos.currMove], move)) round+=2;
                computer_move(pl[1], &bd[turnPos.currMove]);
                break;
        }
        clearScreen();
        printFullBoard(bd[turnPos.currMove], id, pl[0], pl[1], pl[1].playerType);
        bd[turnPos.currMove].turn = round;

        if(round==42){
            saveMatch(id);
            Alert("GG!");
            _getch();
            break;
        }
        
        printf("\nRound: %d", round);
    }
    restart_game();
    return ;
}
void optionLoadGame() 
{
    loadGame(9206);
    if(pl[1].playerType == 1) optionPvC(9206, 1);
    else optionPvP(1111, 1);
    return ;
}
void optionLeaderboard() 
{ 
    int numofplayer = 0;
    prof *recie = NULL;

    
    // Top Players Leaderboard Display
    recie = highScore(&numofplayer);
    printLeaderboard(recie, numofplayer);

    // // Search by Player Name (Profile & Match History):
    // recie = highScore(&numofplayer);
    // printLeaderboard(recie, numofplayer);

    // // Highest Score Record Lookup:
    // recie = highScore(&numofplayer);
    // printLeaderboard(recie, numofplayer);
    
    // // Recent Matches & Filter by Date:
    // recie = highScore(&numofplayer);
    // printLeaderboard(recie, numofplayer);

    return ;
}
void optionRules()
{ 
    
    return ;
}

#include "variables.h"