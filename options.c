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
    int numofplayer;
    prof *recie;

    
    // Top Players Leaderboard Display
    numofplayer;
    recie = highScore(&numofplayer);
    printLeaderboard(recie, numofplayer);

    // Search by Player Name (Profile & Match History):
    numofplayer;
    recie = highScore(&numofplayer);
    printLeaderboard(recie, numofplayer);

    // Highest Score Record Lookup:
    numofplayer;
    recie = highScore(&numofplayer);
    printLeaderboard(recie, numofplayer);
    
    // Recent Matches & Filter by Date:
    numofplayer;
    recie = highScore(&numofplayer);
    printLeaderboard(recie, numofplayer);

    return ;
}
void optionRules() 
{ 
    
    return ;
}

#include "variables.h"