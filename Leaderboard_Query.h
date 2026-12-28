#ifndef LEADERBOARD_QUERY_H
#define LEADERBOARD_QUERY_H

typedef struct
{
    int rank;
    char playerName[200];
    int highestScore;
    int win;
    int lose;
    int draw;
    int MatchesPlayed;
    char * matchHistory;
    int age;//only used for display
    /* data */
} prof; //profile

typedef struct 
{
    //target player highest game data
    int maxGameId;
    char * op;
    char * timstamp;//free it
    int maxScore;
    //contains all of the target player data
    prof playerData;
    /* data */
}HighestData;//struct for getting data of highest match

void toUpper(char * str);

//fills pointer with data of target player
int searchPlayer(char * playerName , prof * returnData);//MAKE SURE TO FREE POINTERS return data and match history (inside struct) and (name if for some reason you used malloc instead of arrays) , struct return data has player details IF fn returns -1 then not found
//be aware player name will be converted to uppercase
//match history is to be sent as pointer of type char and NOT allocated any memory , memory is allocated in fn

//fn returns data of all players sorted in decending by score
prof * highScore(int * returnNumOfPlayers);//MAKE SURE TO FREE RETURN POINTER
//fn returns data of target playername and data of highest game
HighestData * highestGame(char * playerName);//MAKE SURE TO FREE RETURN POINTER
//gets records for games sorted from newest if year <=0 gets top 5 ,stores match data in array of matches of strings 1. id 2.time 3.year 4.p1 name 5.p1 score 6.p2 name 7.p2 score 8.game result
char * fetchGamesSorted(int year, int month , int day);//MAKE SURE TO FREE RETURN POINTER,
extern prof * Players;








#endif