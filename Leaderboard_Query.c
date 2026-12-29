#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include "variables.h"
#include "Leaderboard_Query.h"
#include "display_functions.h"
#include "save.h"

#define IDFN "players/gameid.txt" // ID file name
#define TEMPFN "players/temp.txt" // temp file name
#define PLAYERFN "players/players.txt" // players file name
#define HISTORYFN "players/match_history.txt" // match history txt file


void toUpper(char * str){
    for (int i = 0; str[i] != '\0'; i++)
    {
        str[i] = (char) toupper(str[i]);
        if (str[i] == '\n')
        {
            str[i] = '\0';
            /* code */
        }
        
    }
}


int searchPlayer(char * playerName , prof * profile )
{
    toUpper(playerName);
    profile->matchHistory = NULL;
    //open players txt file and get number of players there
    FILE * playerfp = fopen(PLAYERFN , "r+");

    if (playerfp == NULL)
    {
         initPlayer();
         playerfp = fopen(PLAYERFN , "r+");
    }

    if (playerfp == NULL)
    {
        Alert("Fatal Error Player File Not Found.....");
        return -1;
    }
    char numOfEl[20];
    fgets(numOfEl , 20 , playerfp);
    int num = atoi(numOfEl);
 
    
    


    
    
    int found = 0  , before = 0;
    char nameBuff[1000];

    for (int i = 0; i < num && !found; i++)
    {
        char temp[1000];
        char * tok;


        before = ftell(playerfp);//store start of record
        fgets(nameBuff , 1000 , playerfp);//stores record
        if (strcmp(nameBuff , "\n") == 0)//incase file cursor was on end of last record(\n) ,makes sure a record is taken
        {
            fgets(nameBuff , 1000 , playerfp);
            before++;
        }
        
        
        strcpy(temp , nameBuff);
        tok = strtok(temp , ","); //: Name , Age , Total , Wins , Losses , Draws , Max
        char temps[200];
        strcpy(temps , tok);
        toUpper(temps);
        if (strcmp(playerName , temps) == 0)
        {
            found = 1;
            strcpy(profile -> playerName , tok);//cpy name
            tok = strtok(NULL , ",");//skips age(why was it required to store then??)
            profile ->age = atoi(tok);
            tok = strtok(NULL , ",");//total matches
            profile -> MatchesPlayed = atoi(tok);
            tok = strtok(NULL , ",");//wins
            profile -> win = atoi(tok);
            tok = strtok(NULL , ",");//Losses
            profile -> lose = atoi(tok);
            tok = strtok(NULL , ",");//Draws
            profile -> draw = atoi(tok);
            tok = strtok(NULL , ",");//Max Score
            profile -> highestScore = atoi(tok);
            


        }
        else
        continue;
    }
    if (!found)
    {
        fclose(playerfp);
        return -1; //player is not found
        /* code */
    }

    //getting match history chronologically 
    FILE * matchfp = fopen(HISTORYFN , "r+");

    if (matchfp == NULL)
    {
         initMatch();
         matchfp = fopen(HISTORYFN , "r+");
    }

    if (matchfp == NULL)
    {
        printf("Fatal Error History File Not Found.....");
        fclose(playerfp);
        return -1;
    }
    //getting number of matches
    char numOfMatch[20];
    fgets(numOfMatch , 20 , matchfp);
    int matchCount = atoi(numOfMatch);



    profile->matchHistory = malloc((matchCount > 0 ? matchCount : 1) * 8 * 200);
    if (profile->matchHistory == NULL) {
        fclose(playerfp);
        fclose(matchfp);
        return -1;
    }
    strcpy(profile -> matchHistory , "No Matches Found");//initialising match history
    if (matchCount <= 0) {
        fclose(playerfp);
        fclose(matchfp);
        return 0;
    }

    char (*matchData)[8][200] = malloc(matchCount * sizeof(*matchData));
    if (matchData == NULL) {
        free(profile->matchHistory);
        profile->matchHistory = NULL;
        fclose(playerfp);
        fclose(matchfp);
        return -1;
    }
   

    //reading reverse order all matches
    for (int i = matchCount-1; i >=0; i--)
    {   //get 8 match entries of single game
        for (int j = 0; j < 8; j++)
        {
            fgets(matchData[i][j], sizeof matchData[i][j], matchfp);//stores match data in array of strings 1. id 2.time 3.year 4.p1 name 5.p1 score 6.p2 name 7.p2 score 8.game result
        }
    }

    char  matchName1[200] , matchName2[200];
    int notFirst = 0;
    for (int i = 0; i < matchCount; i++)
        {
                sscanf(matchData[i][3] , "Player_1_Name: %100[^\n]\n" , matchName1);//get player 1 name
                sscanf(matchData[i][5] , "Player_2_Name: %100[^\n]\n" , matchName2);//get player 2 name
                toUpper(matchName1);
                toUpper(matchName2);
                if (strcmp(matchName1 , playerName) == 0 || strcmp(matchName2 , playerName) == 0)
                {
                    if (notFirst == 0)
                    {
                        strcpy(profile -> matchHistory , matchData[i][0]);//clear history if first time storing 
                        notFirst++;
                    }
                    else
                    strcat(profile -> matchHistory , matchData[i][0]);

                    for (int j = 1; j < 8; j++)
                    {
                        //stores latest  games into result same format as comment line 136
                        strcat(profile -> matchHistory , matchData[i][j]);

                    }
                                        
                    
                }
                
                
            
        }

    free(matchData);
    fclose(playerfp);
    fclose(matchfp);
    return 0;
}

prof * highScore(int * returnNumOfPlayers){
    
    

    //open players txt file and get number of players there
    FILE * playerfp = fopen(PLAYERFN , "r+");

    if (playerfp == NULL)
    {
         initPlayer();
         playerfp = fopen(PLAYERFN , "r+");
    }

    if (playerfp == NULL)
    {
        printf("Fatal Error Player File Not Found.....");
        return NULL;
    }
    //get number of players
    char numOfEl[20];
    fgets(numOfEl , 20 , playerfp);
    int num = atoi(numOfEl);
    prof * result = malloc(sizeof(prof) * num);//declare array of players
    //returns number of players
    *returnNumOfPlayers = num;

    
    
    int before = 0;
    char nameBuff[1000];

    for (int i = 0; i < num; i++)
    {
        char temp[1000];
        char * tok;


        before = ftell(playerfp);//store start of record
        fgets(nameBuff , 1000 , playerfp);//stores record
        if (strcmp(nameBuff , "\n") == 0)//incase file cursor was on end of last record(\n) ,makes sure a record is taken
        {
            fgets(nameBuff , 1000 , playerfp);
            before++;
        }
        
        
        strcpy(temp , nameBuff);
        tok = strtok(temp , ","); //: Name , Age , Total , Wins , Losses , Draws , Max
        //get name in token then use previously declared fn to get player details
        searchPlayer(tok,&result[i]);
    }
    prof temp;
    int notordered = 1;
    while (notordered)
    {
        notordered = 0;
        for (int i = 0; i < num-1; i++)
        {
            if (result[i].highestScore < result[i+1].highestScore)
            {
                notordered = 1;
                temp = result[i];
                result[i] = result[i+1];
                result[i+1] = temp;
            }
            // tie breaker
            if (result[i].highestScore == result[i+1].highestScore)
            {
                if (result[i].win < result[i+1].win)
                {
                    notordered = 1;
                    temp = result[i];
                    result[i] = result[i+1];
                    result[i+1] = temp;
                }
            }
            
        }
        
        
        
    }
    for (int i = 0; i < num; i++)
    {
        result[i].rank = i+1;//stores rank of each player
    }



    fclose(playerfp);

    return result;
    //returns all players sorted by highest score

}

HighestData * highestGame(char * playerName){
    prof target;
    if (searchPlayer(playerName , &target) != 0) return NULL;
    int found = 0 , currScore;
    char nameCmp[200];

    char *datatemp = malloc(strlen(target.matchHistory) + 1);
    if (datatemp == NULL) return NULL;
    strcpy(datatemp , target.matchHistory);
    
    HighestData * result = calloc(1, sizeof(HighestData));
    char * tok = strtok(datatemp , "\n");//id
    int moreThanOneIteration = 0;
    while (!found)
    {
        currScore = -1;
        if (moreThanOneIteration)
        {
            tok = strtok(NULL , "\n");//in case not first game doesnt reset strtok
        }
        if (tok == NULL) break;
        sscanf(tok , "Game ID: %d\n" , &(result ->maxGameId));

        tok = strtok(NULL , "\n");//time
        if (tok == NULL) break;
        result ->timstamp = malloc(21);
        sscanf(tok ,"TIMESTAMP:  %19[^\n]\n" , result ->timstamp);

        strtok(NULL , "\n");//year

        tok = strtok(NULL , "\n");//p1 name
        sscanf(tok , "Player_1_Name: %100[^\n]" , nameCmp);
        //compare if names are equal (if not then op)
        toUpper(nameCmp);
        if (strcmp(nameCmp , playerName) != 0)
        {
            result ->op = malloc(strlen(nameCmp) + 1);
            strcpy(result ->op , nameCmp);
            strtok(NULL , "\n");//skip op score
            /* code */
        }
        else{
            sscanf(strtok(NULL , "\n") , "Player_1_Score: %d" , &currScore);//p1 score
            if (currScore == target.highestScore)
            {
            found = 1;
            /* code */
            }
        }
            
        
        
        tok = strtok(NULL , "\n");//p2 name
        
        sscanf(tok , "Player_2_Name: %100[^\n]" , nameCmp);
        //compare if names are equal (if not then op)
        toUpper(nameCmp);
        if (strcmp(nameCmp , playerName) != 0)
        {
            result ->op = malloc(strlen(nameCmp) + 1);
            strcpy(result ->op , nameCmp);
            strtok(NULL , "\n");//skip op score
            /* code */
        }
        else{
            sscanf(strtok(NULL , "\n") , "Player_2_Score: %d" , &currScore);//p2 score
            if (currScore == target.highestScore)
            {
            found = 1;
            /* code */
            }
        }
        strtok(NULL , "\n");//skip match result
        
        moreThanOneIteration++;
    }

     free(datatemp);
    
    if (found)
    {
        result ->maxScore = target.highestScore;
        result ->playerData = target;
        free(target.matchHistory);
        return  result;//NEEDS TO BE FREED
        /* code */
    }
    else{
        free(target.matchHistory);
        free(result ->playerData.matchHistory);
        free(result ->op);
        free(result ->timstamp);
        free(result);
        return NULL;
    }
    
    
    

}

char * fetchGamesSorted(int year, int month , int day){//year = 0 , top 5 , year != 1 filter
    
    //getting match history unchronologically (sort it is to reverse by storing it in reverse in array)
    FILE * matchfp = fopen(HISTORYFN , "r+");

    if (matchfp == NULL)
    {
         initMatch();
         matchfp = fopen(HISTORYFN , "r+");
    }

    if (matchfp == NULL)
    {
        Alert("Fatal Error History File Not Found.....");
        return NULL;
    }
    char * result;
    char numOfMatch[20];
    fgets(numOfMatch , 20 , matchfp);
    int matchCount = atoi(numOfMatch);

    if (matchCount <= 0) { // Fixes the (bro forgor) (he said it fixes when there are 0 matches played)
        fclose(matchfp);
        return calloc(1, 1);
    }
    result = malloc(matchCount * 8 * 200);//allocates 200 chars for each match entry for each match
    if (result == NULL) {
        fclose(matchfp);
        return NULL;
    }
    result[0] = '\0';
    strcpy(result , "");

    char (*matchData)[8][200] = malloc((size_t)matchCount * sizeof(*matchData));
    if (matchData == NULL) {
        free(result);
        fclose(matchfp);
        return NULL;
    }
    for (int i = matchCount-1; i >=0; i--)
        {   //get 8 match entries of single game
            for (int j = 0; j < 8; j++)
            {
                fgets(matchData[i][j], sizeof matchData[i][j], matchfp);//stores match data in array of strings 1. id 2.time 3.year 4.p1 name 5.p1 score 6.p2 name 7.p2 score 8.game result
            }
        }

        //condition for filter or top 5
    if (year <0)//top 5
    {
            for (int i = 0; i < 5 && i < matchCount; i++)
            {
                for (int j = 0; j < 8; j++)
                {
                    //stores latest 5 games into result same format as comment above
                    strcat(result , matchData[i][j]);
                }
            }
    }
    else{//filter
        int targetDate = year * 10000 + month*100 + day;
        int storedCount = 0;
        for (int i = 0 ; i < matchCount; i++)
        {   
            
                    int yearCur , monthCur , dayCur;
                    sscanf(matchData[i][1] , " TIMESTAMP: %04d-%02d-%02d %*02d:%*02d:%*02d\n" , &yearCur , &monthCur , &dayCur);
                    int currDate = yearCur * 10000 + monthCur*100 + dayCur;
                    if (currDate == targetDate)
                    {
                        storedCount++;
                        //stores elligable match
                        for (int j = 0; j < 8; j++)
                        {
                            strcat(result , matchData[i][j]);//stores filtered games
                        }
                    }
                    
                
            }
            /* code */
        }
        
        free(matchData);
        fclose(matchfp);
        return result;
    }
    
    //store 5 latest games