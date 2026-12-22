#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include "variables.h"
#include "Leaderboard_Query.h"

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

    //open players txt file and get number of players there
    FILE * playerfp = fopen(PLAYERFN , "r+");
    if (playerfp == NULL)
    {
        printf("Fatal Error History File Not Found.....");
        return -1;
    }
    char numOfEl[4];
    fgets(numOfEl , 4 , playerfp);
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
            strtok(NULL , ",");//skips age(why was it required to store then??)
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
        return -1; //player is not found
        /* code */
    }

    //getting match history chronologically (no need to sort it is already stored sorted)
    FILE * matchfp = fopen(HISTORYFN , "r+");
    if (matchfp == NULL)
    {
        printf("Fatal Error History File Not Found.....");
        return -1;
    }
    char numOfMatch[4];
    fgets(numOfMatch , 4 , matchfp);
    int matchCount = atoi(numOfMatch);
    profile -> matchHistory = malloc(matchCount * 8 * 300);
    char matchData[8][300];
    strcpy(profile -> matchHistory , "No Matches Found");//initialising match history
    int foundPlayer = 0;
    for (int j = 0; j < matchCount; j++)
    {
        for (int i = 0; i < 8; i++)
        {
        fgets(matchData[i],300,matchfp);//stores match data in array of strings 1. id 2.time 3.mode 4.p1 name 5.p1 score 6.p2 name 7.p2 score 8.game result
        }
        char * n1 , * n2 , name1[200] , name2[200];
        strcpy(name1 , matchData[3]);
        strcpy(name2 , matchData[5]);
        strtok(name1 , " ");
        n1 = strtok(NULL , " ");
        strtok(name2 , " ");
        n2 = strtok(NULL , " ");
        toUpper(n1);
        toUpper(n2);
        if (strcmp(n1 , playerName) == 0 || strcmp(n2 , playerName) == 0 )//if either player 1 or 2 is target player store match data in match history
        {
            foundPlayer++;
            if (foundPlayer == 1)
            {
                strcpy(profile -> matchHistory , "");//clearing it for storing data (happens only once)
            }
            
            //storing match in match history
            
            for (int i = 0; i < 8; i++)
            {
                strcat(profile -> matchHistory , matchData[i]);
            }
            
            
        }
        
    }
    return 0;
}

prof * highScore(int * returnNumOfPlayers){
    
    

    //open players txt file and get number of players there
    FILE * playerfp = fopen(PLAYERFN , "r+");
    if (playerfp == NULL)
    {
        printf("Fatal Error History File Not Found.....");
        return NULL;
    }
    //get number of players
    char numOfEl[4];
    fgets(numOfEl , 4 , playerfp);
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
        }
        
        
        
    }
    for (int i = 0; i < num; i++)
    {
        result[i].rank = i+1;//stores rank of each player
    }





    return result;
    //returns all players sorted by highest score

}


int highestGame(char * playerName){
    prof target;
    searchPlayer(playerName , &target);
    int found = 0;
    char datatemp[3000];
    strcpy(datatemp , target.matchHistory);
    Leaderboard_Query result;
    while (!found)
    {
        char * tok = strtok(datatemp , "\n");//id
        sscanf(tok , "Game ID: %d\n" , &result.maxGameId);
        tok = strtok(NULL , "\n");//time
        result.timstamp = malloc(22);
        sscanf(tok ,"TIMESTAMP:  %20[^\n]\n" , result.timstamp);
        strtok(NULL , "\n");//mode
        tok = strtok(NULL , "\n");//p1 name

        tok = strtok(NULL , "\n");//p1 score
        tok = strtok(NULL , "\n");//p2 name
        tok = strtok(NULL , "\n");//p2 score
        
    }
    return 0;
    

}
