#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <ctype.h>
#include "display_functions.h"
#include "variables.h"
#include "Leaderboard_Query.h"
#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77
#define ENTER 13
#define BTN_WIDTH 20
#define BTN_HEIGHT 5


void clearScreen() {
    printf("\033[H\033[2J\033[3J"); // ANSI Escape codes for clearing the terminal
    fflush(stdout); // sends the output (cleared terminal) immediatly instead of waiting in the buffer
}

void moveCursor(int x, int y){
    printf("\033[%d;%dH", y, x); // moves the cursor to coordinates x and y in the terminal
}

void hideCursor(){
    printf("\033[?25l"); // ANSI escape code for hiding the cursor
}

void showCursor(){
    printf("\033[?25h"); // ANSI escape code for showing the cursor
}

void Alert(const char *str){
    // count the lines and find the longest one
    int lines = 1, maxLen = 0, curLen = 0;
    for (const char *p = str; *p; p++) {
        if (*p == '\n') {
            lines++;
            curLen = 0;
        } else {
            curLen++;
            if (curLen > maxLen) maxLen = curLen;
        }
    }

    int w = maxLen + 4;   // +4 because of the 4 extra characters here : "| " + text + " |"

    int cols, rows;
    getScreenSize(&cols, &rows);

    int x = (cols - w) / 2 + 1;
    int y = (rows - (lines + 2)) / 2 + 1;   // text lines + top and bottom border

     // top border
    moveCursor(x, y);
    putchar('+');
    for (int i = 0; i < w - 2; i++) putchar('-');
    putchar('+');

    // text
    const char *p = str;
    for (int i = 0; i < lines; i++) {
        int len = 0;
        while (p[len] && p[len] != '\n') len++;   

        moveCursor(x, y + 1 + i);
        printf("| %-*.*s |", maxLen, len, p);    

        p += len;
        if (*p == '\n') p++;                      
    }

    // bottom border
    moveCursor(x, y + lines + 1);
    putchar('+');
    for (int i = 0; i < w - 2; i++) putchar('-');
    putchar('+');

    fflush(stdout);
    Sleep(strlen(str)*35);
}

void getScreenSize(int *cols, int *rows){
    CONSOLE_SCREEN_BUFFER_INFO csbi;    // struct contatining terminal info like size and other stuff
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);  // getstdhandle gets a handle on the terminal output like a pointer of some sort
    // GetConsoleScreenBufferInfo(handle, &csbi) gets the handle and puts the answer in csbi so i can get the terminal x and y from it
    *cols = csbi.srWindow.Right  - csbi.srWindow.Left + 1;
    *rows = csbi.srWindow.Bottom - csbi.srWindow.Top  + 1;
}

void setInitialWindowSize(){ // this function just simulates the alt + enter keys to make the window fullscreen
    INPUT inputs[4] = {0};

    // Press Alt
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_MENU;

    // Press Enter
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_RETURN;

    // Release Enter
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = VK_RETURN;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

    // Release Alt
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_MENU;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(4, inputs, sizeof(INPUT));
    Sleep(300); // Long Wait for the getScreenSize function to get the size
    // when it was 100 it wouldn't work
}

void introScreen(){
    int cols, rows;
    getScreenSize(&cols, &rows);

    int x = (cols - 47) / 2 + 1;   // the logo is 47 char
    int y = (rows - 8) / 2 + 1;    // 6 logo rows + 1 blank row + 1 prompt row

    hideCursor();

    moveCursor(x, y);     printf(RED " _____                             _       " YELLOW "___");
    moveCursor(x, y + 1); printf(RED "/  __ \\                           | |     " YELLOW "/   |");
    moveCursor(x, y + 2); printf(RED "| /  \\/ ___  _ __  _ __   ___  ___| |_   " YELLOW "/ /| |");
    moveCursor(x, y + 3); printf(RED "| |    / _ \\| '_ \\| '_ \\ / _ \\/ __| __| " YELLOW "/ /_| |");
    moveCursor(x, y + 4); printf(RED "| \\__/\\ (_) | | | | | | |  __/ (__| |_  " YELLOW "\\___  |");
    moveCursor(x, y + 5); printf(RED " \\____/\\___/|_| |_|_| |_|\\___|\\___|\\__|     " YELLOW "|_/");

    moveCursor(x + 11, y + 7);     // (47 - 25) / 2 = 11 centers the prompt under the logo
    printf(RESET "Press any button to start");
    fflush(stdout);

    _getch(); // wait for input from user to start
    printf("\nworking");
    Sleep(100); // pause to check it is working
    printf(".");
    Sleep(75);
    printf(".");
    Sleep(75);
    printf(".");
    Sleep(75);
}

void drawBorder(int x, int y, int w){
    moveCursor(x, y);
    putchar('+');
    for (int i = 0; i < w - 2; i++) putchar('-');
    putchar('+');
}


void printLeaderboard(prof *recieve,int numofplayer){
    int c;
    if(recieve == NULL){
        Alert("LeaderBoard Error - No File found");
        _getch();               // keep the alert on screen until a key is pressed
        return;
    }
    if(numofplayer <= 0){
        free(recieve);
        Alert("No players yet");
        _getch();
        return;
    }

    int cols, rows;
    getScreenSize(&cols, &rows);

    int nameW = 11;             // at least as wide as the "Player Name"
    for (int i = 0; i < numofplayer; i++) {
        int len = strlen(recieve[i].playerName);
        if (len > nameW) nameW = len;
    }

    int boxW  = nameW + 46;
    int shown = numofplayer;
    if (shown > rows - 11) shown = rows - 11;   // title + table + back button need 11 rows besides the players
    if (shown < 1) shown = 1;

    int x = (cols - boxW) / 2 + 1;
    int y = (rows - (shown + 11)) / 2 + 1;
    if (x < 1) x = 1;
    if (y < 1) y = 1;

    hideCursor();
    clearScreen();

    // title
    moveCursor((cols - 11) / 2 + 1, y);
    printf(YELLOW "LEADERBOARD" RESET);

    // table
    drawBorder(x, y + 1, boxW);

    moveCursor(x, y + 2);
    printf("| %-4s | %-*s | %-10s | %-9s | %-7s |",
           "Rank", nameW, "Player Name", "High Score", "W-L-D", "Matches");

    drawBorder(x, y + 3, boxW);

    for (int i = 0; i < shown; i++) {
        char rankStr[16], wld[32];
        snprintf(rankStr, sizeof rankStr, "#%d", recieve[i].rank);
        snprintf(wld, sizeof wld, "%d-%d-%d", recieve[i].win, recieve[i].lose, recieve[i].draw);

        moveCursor(x, y + 4 + i);
        printf("| %-4s | %-*s | %-10d | %-9s | %-7d |",
               rankStr, nameW, recieve[i].playerName,
               recieve[i].highestScore, wld, recieve[i].MatchesPlayed);
    }

    drawBorder(x, y + 4 + shown, boxW);

    // back button - done like farouk style
    makebutton(y + 6 + shown, (cols - BTN_WIDTH) / 2 + 1, "[Q] Back", 1);
    fflush(stdout);

    do {
        c = tolower(_getch());
    } while (c != 'q' && c != ENTER);

    free(recieve);
}

int choose()
{
    int choice[3][2]={{1,2},{3,4},{5,6}};
    char *options[3][2]={{"[1] pvp","[2]pvc"},{"[3]Load game","[4]Leaderboard"},{"[5]rules","[6]Exit"}};
    int selectedrow=0,selectedcol=0;
    hideCursor();
    clearScreen();
    int gapx=4,gapy=1,startrow=6,startcol=38;
    moveCursor(startcol,startrow-2);
    printf("please select an option:\n");
    moveCursor(startcol,startrow+3*(BTN_HEIGHT+gapy));
    printf("use arrow keys to navigate:-\n");
    while(1)
    {
        for(int i=0;i<3;i++)
    {
        for(int j=0;j<2;j++)
        {
         int btnrow=startrow+i*(BTN_HEIGHT+gapy);
         int btncol=startcol+j*(BTN_WIDTH+gapx);
         makebutton(btnrow,btncol,options[i][j],(selectedrow==i && selectedcol==j));
        }
    }
        fflush(stdout);
        
        int nav=_getch();
        if (nav==0 || nav==224)
        {
            nav=_getch();
            selectedrow%=3;
            selectedcol%=2;
            if(nav==UP)
            {
                if(selectedrow>0)
                {
                    selectedrow--;
                }

            }
            else if (nav==DOWN)
        {
            if(selectedrow<2)
            {
                selectedrow++;
            }
        }
            else if(nav==LEFT)
            {
                if(selectedcol>0)
                {
                    selectedcol--;
                }

            }
            else if(nav==RIGHT)
            {
                if(selectedcol<1)
                {
                    selectedcol++;
                }
            }}
            else if(nav==ENTER)
            {
                return choice[selectedrow][selectedcol];
            }
        }
    }
        
void makebutton(int row,int col,char *data,int isSelected)
{
    int batates=BTN_WIDTH-2;
    if(isSelected)
    {
        printf(GREEN);
    }
    moveCursor(col,row);
    printf("+");
    for(int i=0;i<BTN_WIDTH-2;i++)
    {
        printf("-");
    }
    printf("+");
    for(int i=1;i<BTN_HEIGHT-1;i++)
    {
        moveCursor(col,row+i);
        if(i==BTN_HEIGHT/2)
        {
            printf("|%-*s|",batates,data);
        }
        else
        {
            printf("|%-*s|",batates,"");
        }
    }
    moveCursor(col,row+BTN_HEIGHT-1);
    printf("+");
    for(int i=0;i<BTN_WIDTH-2;i++)
    {
        printf("-");
    }
    printf("+");
    if(isSelected)
    {
        printf(RESET);
    }



}


