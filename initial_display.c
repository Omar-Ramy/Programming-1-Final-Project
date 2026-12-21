#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include "display_functions.h"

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
    printf("Press any button to start");
    _getch(); //wait for input from user to start
    printf("\nworking");
    Sleep(200); // pause to check it is working
}