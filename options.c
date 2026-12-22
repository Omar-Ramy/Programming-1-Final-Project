#include <stdio.h>
#include <conio.h>
#include <ctype.h>

#include "connect4board.h"
#include "game_logic.h"
#include "save.h"
#include "variables.h"
#include "Leaderboard_Query.h"
#include "display_functions.h"
#include "options.h"

void optionPvP(int id) 
{ 
    clearScreen();
    
    player p1 = {"Deyaa",19,0,0,0,'X'};
    player p2 = {"Farouk",19,0,0,0,'O'};
    int move;
    int round;


    
    if (id == 0){ 
        initBoard(&bd[0]);
        id = generateID();
        round = 0;
    }
    else round = bd[0].turn;

    printFullBoard(bd[0], id, p1, p2, 0);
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
            case 's':
                saveGame(id);
                break;
            default:
                if(!makeMove((round%2)?p1:p2, &bd[round], move)) round++;
                break;
        }
        clearScreen();
        printFullBoard(bd[turnPos.currMove], id, p1, p2, 0);

        bd[turnPos.currMove].turn = round;

        if(round==42){
            saveMatch(id);
            Alert("GG!");
            break;
        }
        
        printf("\nRound: %d", round);
    }
    return ;
}
void optionPvC() 
{ 
    
    return ;
}
void optionLoadGame() 
{ 
    loadGame(10010);
    optionPvP(10010);
    return ;
}
void optionLeaderboard() 
{ 
    printLeaderboard();
    return ;
}
void optionRules()
{ 
    
    return ;
}

#include "variables.h"