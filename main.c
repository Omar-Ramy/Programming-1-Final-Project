#include <direct.h>

#include "display_functions.h"
#include "options.h"

int main()
{
    int flag =0 ;
    _mkdir("players"); //create new folder names players
    setInitialWindowSize();
    clearScreen();
    Alert("Check out our github repo!\nhttps://github.com/Omar-Ramy/Programming-1-Final-Project\nPress any button to start the game and have fun <3");
    clearScreen();
    introScreen();

    while((flag=choose())){
        switch(flag){
            case 1: optionPvP(0,0);         break; // Start PvP board
            case 2: optionPvC(0,0);         break; // Start PvC board
            case 3: optionLoadGame();       break; // Start Load Game
            case 4: optionLeaderboard();    break; // Open Leaderboard Options
            case 5: optionRules();          break; // Open Rules Menu
            case 6: return 0;               break; // Exits Program
            default: break;
        }
    }
   


    return 0;
}