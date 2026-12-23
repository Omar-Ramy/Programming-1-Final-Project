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

void optionPvP(int id, int isLoaded) 
{ 
    clearScreen();
    
    pl[0] = (player){"Deyaa",19,0,0,0,'X'};
    pl[1] = (player){"Farouk",19,0,0,0,'O'};
    int move, loadedRound = 0;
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
                if(!undoMove()) {round--; loadedRound--;}
                break;
            case 'r':
                if(!redoMove()) {round++; loadedRound++;}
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
                if(isLoaded){
                    if(!makeMove((turnPos.currMove%2)?pl[0]:pl[1], &bd[turnPos.currMove], move)){
                        loadedRound++;
                        round++;
                    }
                }
                else{
                     if(!makeMove((turnPos.currMove%2)?pl[0]:pl[1], &bd[turnPos.currMove], move)) round++;
                }
                break;
        }
        clearScreen();
        printFullBoard(bd[turnPos.currMove], id, pl[0], pl[1], 0);
        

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
void optionPvC() 
{ 
    
    return ;
}
void optionLoadGame() 
{ 
    loadGame(6072);
    optionPvP(6072, 1);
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