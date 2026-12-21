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
int SaveGame(){
    
    
    
    

}