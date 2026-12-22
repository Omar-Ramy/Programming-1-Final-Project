#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include "display_functions.h"
#include "variables.h"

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
    Sleep(100);
}

void introScreen(){
   


    hideCursor();
    moveCursor(70,90);
    printf("\033[10;70H _____                             _       ___"
           "\n\033[70G/  __ \\                           | |     /   |"
           "\n\033[70G| /  \\/ ___  _ __  _ __   ___  ___| |_   / /| |"
           "\n\033[70G| |    / _ \\| '_ \\| '_ \\ / _ \\/ __| __| / /_| |"
           "\n\033[70G| \\__/\\ (_) | | | | | | |  __/ (__| |_  \\___  |"
           "\n\033[70G \\____/\\___/|_| |_|_| |_|\\___|\\___|\\__|     |_/"
           "\n\n\033[82GPress any button to start");
    fflush(stdout);
    _getch(); //wait for input from user to start
    printf("\nworking");
    Sleep(200); // pause to check it is working
}
void choose()
{
    printf("\nplease select an option:\n");
    char *options[3][2]={{"[1] pvp","[2]pvc"},{"[3]Load game","[4]Leaderboard"},{"[5]rules","[6]Exit"}};
    int selectedrow=0,selectedcol=0;

    hideCursor();
    while(1)
    {
    moveCursor(0,93);
        for(int i=0;i<3;i++)
    {
        for(int j=0;j<2;j++)
        {
            if(selectedrow==i && selectedcol==j)
           {
            printf(GREEN"%-20s",options[i][j]);
            printf(RESET);
           } 
           else
           {
            printf("%-20s",options[i][j]);
           }
        }
        printf("\n");
    }
        fflush(stdout);
        printf("use arrow keys to navigate:-\n");
        int nav=_getch();
        if (nav==0 || nav==224)
        {
            nav=_getch();
            if(nav==72)
            {
                if(selectedrow>0)
                {
                    selectedrow--;
                }

            }
            else if (nav==80)
        {

        }
        }
        

    }


}