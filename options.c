#include <stdio.h>
#include <stdlib.h>

#include "display_functions.h"
#include "variables.h"
#include "Leaderboard_Query.h"

void optionPvP() 
{ 
    
    return ;
}
void optionPvC() 
{ 
    
    return ;
}
void optionLoadGame() 
{ 
    
    return ;
}
void optionLeaderboard() 
{ 
    int numofplayer = 0;
    prof *recie = NULL;

    
    // // Top Players Leaderboard Display

    // recie = highScore(&numofplayer);
    // printLeaderboard(recie, numofplayer);

    // Search by Player Name (Profile & Match History):
    searchPlayer("Koko", recie);
    printLeaderboard(recie, numofplayer);

    // // Highest Score Record Lookup

    // recie = highScore(&numofplayer);
    // printLeaderboard(recie, numofplayer);
    
    // // Recent Matches & Filter by Date

    // recie = highScore(&numofplayer);
    // printLeaderboard(recie, numofplayer);

    return ;
}
void optionRules() 
{ 
    
    return ;
}

#include "variables.h"