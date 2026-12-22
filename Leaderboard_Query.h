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
    /* data */
} prof ;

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




//fills pointer with data of target player
int searchPlayer(char * playerName , prof * returnData);//MAKE SURE TO FREE POINTERS return data and match history (inside struct) and (name if for some reason you used malloc instead of arrays) , struct return data has player details IF fn returns -1 then not found
//be aware player name will be converted to uppercase
//match history is to be sent as pointer of type char and NOT allocated any memory , memory is allocated in fn

//fn returns data of all players sorted in decending by score
prof * highScore(int * returnNumOfPlayers);//MAKE SURE TO FREE RETURN POINTER
HighestData * highestGame(char * playerName);//MAKE SURE TO FREE RETURN POINTER
extern prof * Players;








#endif