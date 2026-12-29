#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <windows.h>
#include <ctype.h>
#include "display_functions.h"
#include "variables.h"
#include "Leaderboard_Query.h"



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
    _getch();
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
        return;
    }
    if(numofplayer <= 0){
        Alert("No players yet");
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
    makebutton(y + 6 + shown, (cols - BTN_WIDTH) / 2 + 1, "[Q] Back", 1,BTN_WIDTH);
    fflush(stdout);

    do {
        c = tolower(_getch());
    } while (c != 'q' && c != ENTER);
}

int choose()
{
    int choice[3][2]={{1,2},{3,4},{5,6}};
    char *options[3][2]={{"[1] pvp","[2]pvc"},{"[3]Load game","[4]Leaderboard"},{"[5]rules","[6]Exit"}};
    int selectedrow=0,selectedcol=0;
    hideCursor();
    clearScreen();
    int gapx=4,gapy=1;
    int cols, rows;
    getScreenSize(&cols, &rows);
    int startcol = (cols - (2*BTN_WIDTH + gapx)) / 2 + 1;
    int startrow = (rows - (3*(BTN_HEIGHT+gapy) + 3)) / 2 + 3;   // +3 leaves room for the title
    if (startcol < 1) startcol = 1;
    if (startrow < 3) startrow = 3;
    moveCursor((cols - 24) / 2 + 1, startrow-2);
    printf("please select an option:\n");
    moveCursor((cols - 28) / 2 + 1, startrow+3*(BTN_HEIGHT+gapy));
    printf("use arrow keys to navigate:-\n");
    while(1)
    {
        for(int i=0;i<3;i++)
    {
        for(int j=0;j<2;j++)
        {
         int btnrow=startrow+i*(BTN_HEIGHT+gapy);
         int btncol=startcol+j*(BTN_WIDTH+gapx);
         makebutton(btnrow,btncol,options[i][j],(selectedrow==i && selectedcol==j),BTN_WIDTH);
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
            }
        }
            else if(nav==ENTER)
            {
                return choice[selectedrow][selectedcol];
            }
            switch(nav){
            case '1': return 1;         
            case '2': return 2;        
            case '3': return 3;       
            case '4': return 4;    
            case '5': return 5;          
            case '6': return 6;                
            default: break;
        }
    }
}
      
void makebutton(int row,int col,char *data,int isSelected,int width)
{
    int batates=width-2;
    if(isSelected)
    {
        printf(GREEN);
    }
    moveCursor(col,row);
    printf("+");
    for(int i=0;i<width-2;i++)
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
    for(int i=0;i<width-2;i++)
    {
        printf("-");
    }
    printf("+");
    if(isSelected)
    {
        printf(RESET);
    }



}

char *uniInput(char *input, const char *prompt){
    int w    = INPUT_MAX + 4;      // "| " + field + " |"
    int plen = strlen(prompt);

    int cols, rows;
    getScreenSize(&cols, &rows);


    //Centering Coordinates and Stuff
    int x  = (cols - w) / 2 + 1;        
    int px = (cols - plen) / 2 + 1;     
    int y  = (rows - 4) / 2 + 1;        
    if (x  < 1) x  = 1;
    if (px < 1) px = 1;
    if (y  < 1) y  = 1;

    // prompt above the box
    moveCursor(px, y);
    printf("%s", prompt);

    // the box
    drawBorder(x, y + 1, w);
    moveCursor(x, y + 2);
    printf("| %-*s |", INPUT_MAX, "");
    drawBorder(x, y + 3, w);

    // typing
    int len = 0, c;
    input[0] = '\0';
    moveCursor(x + 2, y + 2);
    showCursor();
    fflush(stdout);

    while (1) {
        c = _getch();

        if (c == 0 || c == 224) {        // arrow / function key: skip its second code
            _getch();
            continue;
        }
        if (c == ENTER) break;

        if (c == 8) {                    // backspace handling
            if (len > 0) {
                len--;
                input[len] = '\0';
                moveCursor(x + 2 + len, y + 2);
                putchar(' ');
                moveCursor(x + 2 + len, y + 2);
            }
        }
        else if (c >= 32 && c <= 126 && len < INPUT_MAX) {   // normal character that still fits
            input[len++] = (char)c;
            input[len] = '\0';
            putchar(c);
        }
        fflush(stdout);
    }

    hideCursor();
    return input;
}

int isValidName(const char *s){
    int letters = 0;
    for (int i = 0; s[i]; i++) {
        if (isalpha((unsigned char)s[i])) letters++;
        else if (s[i] != ' ') return 0;      // only letters and spaces allowed
    }
    return letters > 0;                       // rejects empty or spaces-only names
}

int isValidAge(const char *s){
    int len = strlen(s);
    if (len == 0 || len > 3) return 0;
    for (int i = 0; i < len; i++)
        if (!isdigit((unsigned char)s[i])) return 0;   // digits only
    int age = atoi(s);
    return age >= MIN_AGE && age <= MAX_AGE;
}

void askName(char *out, const char *prompt, const char *notSame){
    while (1) {
        clearScreen();
        uniInput(out, prompt);
        int lead = 0;
        while (out[lead] == ' ') lead++;

        if (lead > 0) {
            int i = 0;
            while (out[lead + i] != '\0') {
                out[i] = out[lead + i];
                i++;
            }
            out[i] = '\0';
        }

        clearScreen();                        // so the alert doesn't overlap the input box
        if (!isValidName(out)) {
            Alert("Invalid name!\nUse letters and spaces only.");
        } else if (notSame && _stricmp(out, notSame) == 0) {
            Alert("Invalid name!\nBoth players must have different names.");
        } else if (_stricmp(out, "Computer") == 0) {
             Alert("That name is reserved!\nPlease choose another one.");
        } else {
            return;
        }
    }
}

int askAge(const char *prompt){
    char buf[INPUT_MAX + 1];
    while (1) {
        clearScreen();
        uniInput(buf, prompt);

        if (isValidAge(buf)) return atoi(buf);

        clearScreen();
        Alert("Invalid age!\nEnter a number from 1 to 120.");
    }
}

int chooseLeaderboard(){
    clearScreen();
    char *options[2][2]={{"[1]Top Players","[2]Search By Name"},{"[3]Highest Score Lookup","[4]Recent Matches & FIlter By Date"}};
    int choice[2][2]={{1,2},{3,4}};
    int selectedrow=0,selectedcol=0;
    hideCursor();
    int gapx=4,gapy=1;
    int cols, rows;
    getScreenSize(&cols, &rows);
    int startcol = (cols - (2*LB_WIDTH + gapx)) / 2 + 1;
    int startrow = (rows - (2*(LB_HEIGHT+gapy) + 3)) / 2 + 3;   // +3 leaves room for the title
    if (startcol < 1) startcol = 1;
    if (startrow < 3) startrow = 3;
    moveCursor((cols - 24) / 2 + 1, startrow-2);
    printf("please select an option:\n");
    moveCursor((cols - 50) / 2 + 1, startrow+2*(LB_HEIGHT+gapy));
    printf("use arrow keys to navigate (press [Q] to return):-\n");
      while(1)
    {
        for(int i=0;i<2;i++)
    {
        for(int j=0;j<2;j++)
        {
         int btnrow=startrow+i*(LB_HEIGHT+gapy);
         int btncol=startcol+j*(LB_WIDTH+gapx);
         makebutton(btnrow,btncol,options[i][j],(selectedrow==i && selectedcol==j),LB_WIDTH);
        }
    }
        fflush(stdout);
        
        int nav=_getch();
        if (nav==0 || nav==224)
        {
            nav=_getch();
            selectedrow%=2;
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
            if(selectedrow<1)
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
            else if(toupper(nav)=='Q')
            {
                return 0;
            }
            hideCursor();
            switch(nav){
            case '1': return 1;         
            case '2': return 2;        
            case '3': return 3;       
            case '4': return 4;                  
            default: break;
        }
    }
}


int printMatches(const char *header, const char *data, int canFilter){
    int count = 0;
    MatchRow *m = parseMatches(data, &count);

    int cols, rows;
    getScreenSize(&cols, &rows);

    int nameW = 8;                                   // at least as wide as "Player 1"
    for (int i = 0; i < count; i++) {
        int a = strlen(m[i].p1), b = strlen(m[i].p2);
        if (a > nameW) nameW = a;
        if (b > nameW) nameW = b;
    }
    if (nameW > 14) nameW = 14;                      // longer names are cut so the table fits
    int boxW = 77 + 2 * nameW;

    int h = 1;                                       // number of header lines
    for (const char *q = header; *q; q++)
        if (*q == '\n') h++;

    int view = count > 0 ? count : 1;                // table rows shown at once
    if (view > rows - (h + 7)) view = rows - (h + 7);
    if (view < 1) view = 1;

    int x = (cols - boxW) / 2 + 1;
    int y = (rows - (h + view + 6)) / 2 + 1;
    if (x < 1) x = 1;
    if (y < 1) y = 1;

    int top = 0, result = 0;
    hideCursor();
    clearScreen();

    const char *p = header;
    for (int i = 0; i < h; i++) {
        char line[200];
        takeLine(&p, line, sizeof line);
        int hx = (cols - (int)strlen(line)) / 2 + 1;
        if (hx < 1) hx = 1;
        moveCursor(hx, y + i);
        printf(YELLOW "%s" RESET, line);
    }

    drawBorder(x, y + h, boxW);
    moveCursor(x, y + h + 1);
    printf("| %-7s | %-19s | %-4s | %-*s | %-5s | %-*s | %-5s | %-12s |","Game ID", "Date & Time", "Mode", nameW, "Player 1", "Score", nameW, "Player 2", "Score", "Result");
    drawBorder(x, y + h + 2, boxW);
    drawBorder(x, y + h + 3 + view, boxW);

    while (1) {
        for (int i = 0; i < view; i++) {
            moveCursor(x, y + h + 3 + i);
            if (count == 0) {
                printf("| %-*s |", boxW - 4, i == 0 ? "No matches found" : "");
            } else {
                const MatchRow *r = &m[top + i];
                char idStr[16];
                snprintf(idStr, sizeof idStr, "#%d", r->id);
                printf("| %-7s | %-19s | %-4s | %-*.*s | %-5d | %-*.*s | %-5d | %-12s |",
                       idStr, r->when, r->mode, nameW, nameW, r->p1, r->s1,
                       nameW, nameW, r->p2, r->s2, r->result);
            }
        }

        char hint[100];
        int len = 0;
        if (count > view)
            len = snprintf(hint, sizeof hint, "Rows %d-%d of %d | Up/Down: scroll | ", top + 1, top + view, count);
        snprintf(hint + len, sizeof hint - len, "%s[Q] Back", canFilter ? "[F] Filter by date | " : "");
        int pad = (boxW - (int)strlen(hint)) / 2;
        if (pad < 0) pad = 0;
        moveCursor(x, y + h + 5 + view);
        printf("%*s%-*s", pad, "", boxW - pad, hint);
        fflush(stdout);

        int c = _getch();
        if (c == 0 || c == 224) {                    
            c = _getch();
            if      (c == UP)   top--;
            else if (c == DOWN) top++;
            else if (c == 73)   top -= view;         
            else if (c == 81)   top += view;         
            if (top > count - view) top = count - view;
            if (top < 0) top = 0;
        } else {
            c = tolower(c);
            if (c == 'q' || c == ENTER) break;
            if (c == 'f' && canFilter) { result = 1; break; }
        }
    }

    free(m);
    return result;
}

MatchRow *parseMatches(const char *data, int *count){
    *count = 0;
    if (data == NULL) return NULL;

    int lines = 0;
    for (const char *q = data; *q; q++)
        if (*q == '\n') lines++;
    if (lines < 8) return NULL;                 // No Matches Found

    MatchRow *m = malloc((lines / 8) * sizeof *m);
    if (m == NULL) return NULL;

    const char *p = data;
    char l[8][300];
    for (int i = 0; i < lines / 8; i++) {
        for (int j = 0; j < 8; j++) takeLine(&p, l[j], sizeof l[j]);

        memset(&m[i], 0, sizeof m[i]);
        sscanf(l[0], "Game ID: %d", &m[i].id);
        sscanf(l[1], "TIMESTAMP: %23[^\n]", m[i].when);
        sscanf(l[2], "Mode: %7s", m[i].mode);
        sscanf(l[3], "Player_1_Name: %63[^\n]", m[i].p1);
        sscanf(l[4], "Player_1_Score: %d", &m[i].s1);
        sscanf(l[5], "Player_2_Name: %63[^\n]", m[i].p2);
        sscanf(l[6], "Player_2_Score: %d", &m[i].s2);
        if      (strstr(l[7], "Draw"))     strcpy(m[i].result, "Draw");
        else if (strstr(l[7], "Player 1")) strcpy(m[i].result, "Player 1 Win");
        else if (strstr(l[7], "Player 2")) strcpy(m[i].result, "Player 2 Win");
    }
    *count = lines / 8;
    return m;
}

void takeLine(const char **p, char *out, size_t size){
    size_t n = 0;
    while (**p && **p != '\n') {
        if (n + 1 < size) out[n++] = **p;
        (*p)++;
    }
    out[n] = '\0';
    if (**p == '\n') (*p)++;
}


int parseDate(const char *s, int *d, int *m, int *y)
{
    char extra;
    if (sscanf(s, "%d/%d/%d %c", d, m, y, &extra) != 3) return 0;   // exactly three numbers, nothing after
    return *y >= 1000 && *y <= 9999 && *m >= 1 && *m <= 12 && *d >= 1 && *d <= 31;
}

