#ifndef SAVE_H
#define SAVE_H

int generateID();
int saveGame(int gameID);
char * loadgameMenuData();   // make sure to free pointer , returns char array with id names seperated by commas (hf disha with strtok :) )
int loadGame(int gameID);
int deleteGame(int gameID); // return 0 if success 1 if fail
int savePlayer();
int saveMatch(int gameID);
#endif