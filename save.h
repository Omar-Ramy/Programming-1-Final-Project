#ifndef SAVE_H
#define SAVE_H
// generate id
int generateID();
//save id after a move has been played to avoid saving empty games
void saveID(int gameID);

// saves game using game id
int saveGame(int gameID);
//returns string of saved games
char * loadgameMenuData();   // make sure to free pointer , returns char array with id names seperated by commas (hf disha with strtok :) ) void was here <3
//loads target game id in global variables
int loadGame(int gameID);
// deletes saved game
int deleteGame(int gameID); // return 0 if success 1 if fail
// saves player data from globar var to player.txt
int savePlayer();
// saves finished match in matches.txt
int saveMatch(int gameID);

void initGameId();
void initPlayer();
void initMatch();
int saveEmptyPlayer(int whichPlayer);
#endif