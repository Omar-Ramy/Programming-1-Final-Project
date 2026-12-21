#include <stdio.h>
#include "variables.h"
#include <stdlib.h>
#include <time.h>

#define IDFN "gameid.txt" // ID file name

int generateID(){
    FILE * idfp = fopen(IDFN , "r+");
    if (idfp == NULL)
    {
        printf("Fatal Error exiting....");
        return -1;
    }
    

    srand(time(NULL));//seeding random gen with time as a seed
    int numOfId = 0 , found = 1 , newID , readID;

    //extracting pre exsisting game id to prevent repetition
    fscanf(idfp , "%d\n" , &numOfId);

    while (found)
    {
        found = 0;
        newID = rand()%10000 + 1000;
        // generating id making sure it is not repeated 
        for (int i = 0; i < numOfId; i++)
        {
            fscanf(idfp , "%d," , &readID);
            if(readID == newID)
               {
                found = 1;
                break;
               } 
            else
                found = 0;


        }
    }
    printf("Id generated %d" , newID);
    fseek(idfp , 0 , SEEK_END);
    fprintf(idfp , "%d," , newID);
    rewind(idfp);
    fprintf(idfp ,"%d" , ++numOfId);
    return newID;

}





//saves game into txt file and returns game id , if fails returns -1
int SaveGame(int gameID){
    
    char filename[200];
    sprintf(filename , "%d.txt" , gameID);//formatting file name
    FILE * fp = fopen(filename , "w+");
    if (fp == NULL)
    {
        printf("Fatal Error saving.....");
        return -1;
    }

    fprintf(fp , "Game ID: %d\n", gameID);//storing game id
    //storing mode
    if(pl[0].playerType == 1 || pl[1].playerType == 1)
        fprintf(fp , "Mode: PVC\n");
    else
        fprintf(fp , "Mode: PVP\n");
    //time stamp
    time_t now = time(NULL);
    struct tm * t = localtime(&now);
    fprintf(fp , "TIMESTAMP: %04d-%02d-%02d %02d:%02d:%02d\n",t ->tm_year + 1900, t ->tm_mon + 1, t->tm_mday , t->tm_hour , t ->tm_min , t ->tm_sec );
    //turn
    fprintf(fp ,"TURN: %d\n" ,bd[turn.currMove].turn);
    //players 1 2 data 
    fprintf(fp ,"Player_1_Name: %s\n" , pl[0].name);
    fprintf(fp ,"Player_1_Score: %d\n" , pl[0].score);
    fprintf(fp ,"Player_2_Name: %s\n" , pl[1].name);
    fprintf(fp ,"Player_2_Score: %d\n" , pl[1].score);
    //board
    for (int i = 0; i < MAX_ROW; i++)
    {
        for (int j = 0; j < MAX_COL; j++)
        {

            if(bd[turn.currMove].board[i][j] == ' ')
                fprintf(fp , ".\t");
            else
                fprintf(fp , "%c\t" , bd[turn.currMove].board[i][j]);
        }
        fprintf(fp , "\n");
        
    }
    return 1;
        
    

}