#include <stdio.h>
#include "variables.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "display_functions.h"
#include "Leaderboard_Query.h"
#define IDFN "players/gameid.txt" // ID file name
#define TEMPFN "players/temp.txt" // temp file name
#define PLAYERFN "players/players.txt" // players file name
#define HISTORYFN "players/match_history.txt" // match history txt file

void initGameId(){
    FILE * fp = fopen(IDFN , "w+");
    if (fp == NULL) return;
    fprintf(fp ,"000000\n");
    fclose(fp);
}
void initPlayer(){
    FILE * fp = fopen(PLAYERFN , "w+");
    if (fp == NULL) return;
    fprintf(fp ,"000000\n");
    fclose(fp);
}
void initMatch(){
    FILE * fp = fopen(HISTORYFN , "w+");
    if (fp == NULL) return;
    fprintf(fp ,"000000\n");
    fclose(fp);
}



int generateID(){
    FILE * idfp = fopen(IDFN , "r");
    if (idfp == NULL)
    {
         initGameId();
         idfp = fopen(IDFN , "r");
    }
    
    if (idfp == NULL)
    {
        Alert("Fatal Error ID file Not Found....");
        return -1;
    }


    srand(time(NULL)); // seeding random gen with time as a seed
    int numOfId = 0, found = 1, newID, readID;

    // extracting pre exsisting game id to prevent repetition
    fscanf(idfp, "%d\n", &numOfId);

    while (found)
    {
        found = 0;
        newID = rand()%9000 + 1000;
        // generating id making sure it is not repeated 
        for (int i = 0; i < numOfId; i++)
        {
            fscanf(idfp, "%d,", &readID);
            if (readID == newID)
            {
                found = 1;

                break;
            }
            else
                found = 0;
        }
    }
    //removed the part where we save id as soon as we generate it (would cause crash in certain cases)
    
    fclose(idfp);
    return newID;
}

void saveID(int gameID){ // made a new function that saves the ID as soon as a move is played (to avoid saving empty games)
    FILE * idfp = fopen(IDFN , "r+");
    if (idfp == NULL)
    {
         initGameId();
         idfp = fopen(IDFN , "r+");
    }
    
    if (idfp == NULL)
    {
        Alert("Fatal Error ID file Not Found....");
        return;
    }

    int numOfId = 0, readID;
    fscanf(idfp, "%d\n", &numOfId);

    for (int i = 0; i < numOfId; i++)
    {
        if (fscanf(idfp, "%d,", &readID) == 1 && readID == gameID)
        {
            fclose(idfp);   // already saved, nothing to do
            return;
        }
    }
    
    fseek(idfp, 0, SEEK_END);
    fprintf(idfp, "%d,", gameID);
    rewind(idfp);
    fprintf(idfp, "%06d", ++numOfId);
    fclose(idfp);
}

// saves game into txt file and returns game id , if fails returns -1
int saveGame(int gameID)
{
    if (turnPos.currMove == 0) // board is empty
    {
        Alert("\nCannot save empty game, please make at least one move\n");
        return -1;
    }
    char filename[200];
    sprintf(filename, "players/%d.txt", gameID); // formatting file name
    FILE *fp = fopen(filename, "w+");
    if (fp == NULL)
    {
        Alert("Fatal Error saving....Failed to create Game file.....");
        return -1;
    }
    fprintf(fp, "Game ID: %d\n", gameID); // storing game id
    // storing mode
    if (pl[0].playerType == 1 || pl[1].playerType == 1)
        fprintf(fp, "Mode: PVC\n");
    else
        fprintf(fp, "Mode: PVP\n");
    // time stamp
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    fprintf(fp, "TIMESTAMP: %04d-%02d-%02d %02d:%02d:%02d\n", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);
    // turn
    fprintf(fp, "TURN: %d\n", bd[turnPos.currMove].turn);
    // players 1 2 data
    fprintf(fp, "Player_1_Name: %s\n", pl[0].name);
    fprintf(fp, "Player_1_Score: %d\n", pl[0].score);
    fprintf(fp, "Player_2_Name: %s\n", pl[1].name);
    fprintf(fp, "Player_2_Score: %d\n", pl[1].score);
    // board
    for (int i = 0; i < MAX_ROW; i++)
    {
        for (int j = 0; j < MAX_COL; j++)
        {

            if (bd[turnPos.currMove].board[i][j] == ' ')
            {
                fprintf(fp, ".\t");
            }

            else
                fprintf(fp, "%c\t", bd[turnPos.currMove].board[i][j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    return 1;
}

char *loadgameMenuData()
{
    FILE *idfp = fopen(IDFN, "r");
    if (idfp == NULL)
    {
        initGameId();
        idfp = fopen(IDFN , "r");
    }
    if (idfp == NULL)
    {
         printf("ID FILE NOT FOUND.....");
        return NULL;
    }

    rewind(idfp);
    int elements = 0;
    fscanf(idfp , "%d\n" , &elements);
    
    if(elements == 0)
        {
            char * out =  malloc(22);
            char error[] = "No saved games found!";
            strcpy(out , error);
            fclose(idfp);
            return out;
        }
    else
    {
        char *out = malloc((elements * 5) + 1);
        fgets(out , (elements * 5 + 1) , idfp);
        out[elements*5-1] = '\0';
        fclose(idfp);
        return out;
    }
    
    


}
int loadGame(int gameID){
    char filename[200] , buffer [1000];
    sprintf(filename , "players/%d.txt" , gameID);
    FILE * gamefp = fopen(filename , "r+");
    if(gamefp == NULL)
    {
        Alert("Game File Not Found....");
        return -1;
    }
    
    fgets(buffer , 1000 , gamefp);
    fgets(buffer , 1000 , gamefp);
    fgets(buffer , 1000 , gamefp);
    fscanf(gamefp , "TURN: %d" ,&bd[0].turn);
    fscanf(gamefp , " Player_1_Name: %200[^\n]\n" , pl[0].name);
    fscanf(gamefp , " Player_1_Score: %d\n" , &pl[0].score);
    fscanf(gamefp , " Player_2_Name: %200[^\n]\n" , pl[1].name);
    fscanf(gamefp , " Player_2_Score: %d\n" , &pl[1].score);
    bd[0].scoreP1 = pl[0].score;
    bd[0].scoreP2 = pl[1].score;

     for (int i = 0; i < 2; i++) {
        char copy[201];
        sprintf(copy, "%s", pl[i].name);   // keeps the real name unchanged, because search player make the playername upper
        prof profile;                                    
        pl[i].age = 0;
        if (searchPlayer(copy, &profile) == 0) {
            pl[i].age = profile.age;
            free(profile.matchHistory);
        }
    }

    pl[0].playerType = 0;
    pl[1].playerType = (strcmp(pl[1].name, "Computer") == 0);
    if (pl[1].playerType) pl[1].age = 999;

    char tempBoardElement;
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            if (j < 6)
            {
                fscanf(gamefp, "%c\t", &tempBoardElement);
            }
            else
                fscanf(gamefp, "%c\t\n", &tempBoardElement);

            if (tempBoardElement == '.')
            {
                bd[0].board[i][j] = ' ';
            }
            else
                bd[0].board[i][j] = tempBoardElement;
        }

        // fscanf(gamefp , "%c\t%c\t%c\t%c\t%c\t%c\t%c\t\n" , &bd[0].board[i][0], &bd[0].board[i][1], &bd[0].board[i][2], &bd[0].board[i][3], &bd[0].board[i][4], &bd[0].board[i][5], &bd[0].board[i][6]);
    }
 
    fclose(gamefp);
    return 1;
}

int deleteGame(int gameID)
{
    char filename[200];
    sprintf(filename , "players/%d.txt" , gameID);
    if(remove(filename))
        return 0;
    return 1;
}

int savePlayer()
{
    FILE *playerfp = fopen(PLAYERFN, "r+");
    if (playerfp == NULL)
        {
            initPlayer();
            playerfp = fopen(PLAYERFN , "r+");
        }
    if (playerfp == NULL)
    {
        return -1;
    }
    int found[2] = {0, 0}, count, before = 0;
    char nameBuff[1000];
    fscanf(playerfp, " %d\n", &count);
    for (int i = 0; i < count; i++)
    {
        before = ftell(playerfp);        // store start of record
        fgets(nameBuff, 1000, playerfp); // stores record
        if (strcmp(nameBuff, "\n") == 0)
        {
            fgets(nameBuff, 1000, playerfp);
            before++;
        }

        char temp[1000];
        int after = ftell(playerfp), j, fail = 0;
        fseek(playerfp, before - after, SEEK_CUR); // return to start of record
        char *tok;
        for (j = 0; j < 2; j++)
        {
            strcpy(temp, nameBuff);
            tok = strtok(temp, ","); //: Name , Age , Total , Wins , Losses , Draws , Max
            if (strcmp(pl[j].name, tok) == 0)
            {
                found[j] = 1;
                int nameLength = strlen(tok);
                tok = strtok(NULL, ",");                         // standing at age
                fseek(playerfp, nameLength + 1, SEEK_CUR); // skip name
                fprintf(playerfp, "%03d,", pl[j].age);
                tok = strtok(NULL, ",");                   // get total matches

                fprintf(playerfp, "%03d,", (atoi(tok) + 1)); // incrementing total matches
                tok = strtok(NULL, ",");                     // standing at wins
                switch (pl[j].win)
                {
                case 1:
                    fprintf(playerfp, "%03d,", (atoi(tok) + 1));
                    tok = strtok(NULL, ",");      // standing at losses
                    tok = strtok(NULL, ",");      // standing at draws
                    tok = strtok(NULL, ",");      // standing at Max
                    fseek(playerfp, 8, SEEK_CUR); // going to max
                    break;
                case -1:
                    tok = strtok(NULL, ","); // standing at losses
                    fseek(playerfp, 4, SEEK_CUR);
                    fprintf(playerfp, "%03d,", (atoi(tok) + 1));
                    tok = strtok(NULL, ","); // standing at draws
                    tok = strtok(NULL, ","); // standing at Max
                    fseek(playerfp, 4, SEEK_CUR);
                    break;
                case 0:
                    fseek(playerfp, 8, SEEK_CUR); // skip wins losses
                    tok = strtok(NULL, ",");      // standing at losses
                    tok = strtok(NULL, ",");      // standing at draws
                    fprintf(playerfp, "%03d,", (atoi(tok) + 1));
                    tok = strtok(NULL, ","); // standing at Max
                    break;
                default:
                    break;
                }
                int curMax = atoi(tok);
                if (pl[j].score > curMax)
                {
                    fprintf(playerfp, "%04d\n", pl[j].score);
                    fseek(playerfp, -1, SEEK_CUR);
                }
                else
                {
                    fseek(playerfp, 5, SEEK_CUR);
                }
            }
            else
                fail++;
        }
        if (fail == 2)
        {
            fseek(playerfp, after, SEEK_SET);
            
        }

    }
    // adding new record if player was not found
    if (found[0] == 0)
    {
        rewind(playerfp);
        fprintf(playerfp, "%06d", ++count);
        int win = 0, loss = 0, draw = 0;
        switch (pl[0].win)
        {
        case 1:
            win = 1;
            break;
        case 0:
            draw = 1;
            break;
        case -1:
            loss = 1;
            break;
        default:
            break;
        }
        fseek(playerfp, 0, SEEK_END);
        fprintf(playerfp, "%s,%03d,%03d,%03d,%03d,%03d,%04d\n", pl[0].name, pl[0].age, 1, win, loss, draw, pl[0].score);
    }
    if (found[1] == 0)
    {
        rewind(playerfp);
        fprintf(playerfp, "%06d", ++count);
        int win = 0, loss = 0, draw = 0;
        switch (pl[1].win)
        {
        case 1:
            win = 1;
            break;
        case 0:
            draw = 1;
            break;
        case -1:
            loss = 1;
            break;
        default:
            break;
        }
        fseek(playerfp, 0, SEEK_END);
        fprintf(playerfp, "%s,%03d,%03d,%03d,%03d,%03d,%04d\n", pl[1].name, pl[1].age, 1, win, loss, draw, pl[1].score);
    }

    fclose(playerfp);
    return 0;
}

int saveMatch(int gameID)
{
    FILE *fp = fopen(HISTORYFN, "r+");
    if (fp == NULL)
        {
            initMatch();
            fp = fopen(HISTORYFN , "r+");
        }
    if (fp == NULL)
    {
        printf("Fatal Error History File Not Found.....");
        return -1;
    }
    char numOfEl[20]; // number of matches played (top number in match history.txt) thanks for no comment ya deyaa very helpful bro
    fgets(numOfEl, 20, fp);
    int num = atoi(numOfEl);
    rewind(fp);
    fprintf(fp, "%06d", ++num);
    fseek(fp, 0, SEEK_END);
    fprintf(fp, "Game ID: %d\n", gameID); // storing game id
                                          // time stamp
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    fprintf(fp, "TIMESTAMP: %04d-%02d-%02d %02d:%02d:%02d\n", t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);
    // storing mode
    if (pl[0].playerType == 1 || pl[1].playerType == 1)
        fprintf(fp, "Mode: PVC\n");
    else
        fprintf(fp, "Mode: PVP\n");
    // players 1 2 data
    fprintf(fp, "Player_1_Name: %s\n", pl[0].name);
    fprintf(fp, "Player_1_Score: %d\n", pl[0].score);
    fprintf(fp, "Player_2_Name: %s\n", pl[1].name);
    fprintf(fp, "Player_2_Score: %d\n", pl[1].score);
    switch (pl[0].win)
    {
    case 1:
        fprintf(fp, "Player 1 Win!\n");
        break;
    case 0:
        fprintf(fp ,"Draw! \n");
        break;
    case -1:
        fprintf(fp, "Player 2 Win!\n");
        break;
    default:
        break;
    }
    fclose(fp);

    return 0;
}



int saveEmptyPlayer(int idpl){
    FILE * playerfp = fopen(PLAYERFN , "r+");
    rewind(playerfp);
    int count;
    fscanf(playerfp , "%d\n" , &count);
    rewind(playerfp);
    fprintf(playerfp , "%06d\n" , ++count);
    fseek(playerfp , 0 , SEEK_END);
    fprintf(playerfp, "%s,%03d,%03d,%03d,%03d,%03d,%04d\n", pl[idpl].name, pl[idpl].age, 0, 0, 0, 0, pl[idpl].score);
    fclose(playerfp);
    return -1;
}