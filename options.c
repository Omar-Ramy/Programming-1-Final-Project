#include <stdio.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>
#include <string.h>

#include "connect4board.h"
#include "game_logic.h"
#include "save.h"
#include "variables.h"
#include "Leaderboard_Query.h"
#include "display_functions.h"
#include "options.h"

void optionPvP(int id, int isLoaded)//if the player chooses option 1 (pvp) in the main menu
{
    clearScreen();

    char name1[INPUT_MAX + 1], name2[INPUT_MAX + 1];

    int move, round, hasAMoveBeenPlayed = 0;

    if (!isLoaded)
    {
        initBoard(&bd[0]);
        id = generateID();
        askName(name1, "Enter Name 1: ", NULL);
        askName(name2, "Enter Name 2: ", name1);
        int age1 = askAge("Enter Age 1: ");
        int age2 = askAge("Enter Age 2: ");
        clearScreen();

        pl[0] = (player){"", age1, 0, 0, 0, 'X'};
        snprintf(pl[0].name, sizeof pl[0].name, "%s", name1);

        pl[1] = (player){"", age2, 0, 0, 0, 'O'};
        snprintf(pl[1].name, sizeof pl[1].name, "%s", name2);

        bd[0].turn = 0;
        round = 0;
    }
    else
    {
        round = bd[0].turn;
        pl[0].symbol = 'X';
        pl[1].symbol = 'O';
    }

    printFullBoard(bd[0], id, pl[0], pl[1], 0);
    int status;
    while ((move = tolower(_getch())) != 'q')
    {
        switch (move)
        {
        case 'u':
            if (!undoMove())
                round--;
            break;
        case 'r':
            if (!redoMove())
                round++;
            break;
        case 'n':
            restart_game();
            round = 0;
            isLoaded = 0;
            hasAMoveBeenPlayed = 0;
            break;
        case 's':
            
            status = saveGame(id);
            if (status != -1)
            {
                prof buff;
                buff.matchHistory = NULL;
                char temp[200];
                strcpy(temp , pl[0].name);
                if (searchPlayer( temp , &buff) == -1)
                {
                    saveEmptyPlayer(0);
                    
                }
                free(buff.matchHistory);
                strcpy(temp , pl[1].name);
                if (searchPlayer(temp  , &buff) == -1)
                {
                    saveEmptyPlayer(1);
                    
                }
                free(buff.matchHistory);
            }
            break;
        default:
            if (!makeMove((round % 2) ? pl[1] : pl[0], &bd[turnPos.currMove], move)){
                round++;
                hasAMoveBeenPlayed++;
            }
            break;
        }
        clearScreen();
        bd[turnPos.currMove].turn = round;
        printFullBoard(bd[turnPos.currMove], id, pl[0], pl[1], 0);

        if(hasAMoveBeenPlayed == 1) saveID(id);

        if(round==42){
            checkwin();
            saveMatch(id);
            deleteGame(id);
            savePlayer();
            int s1 = bd[turnPos.currMove].scoreP1, s2 = bd[turnPos.currMove].scoreP2;
            char msg[2 * INPUT_MAX + 80];
            if (s1 > s2)
                snprintf(msg, sizeof msg, "GAME OVER! Player 1 (%s) Wins!\n%d - %d", pl[0].name, s1, s2);
            else if (s2 > s1)
                snprintf(msg, sizeof msg, "GAME OVER! Player 2 (%s) Wins!\n%d - %d", pl[1].name, s1, s2);
            else
                snprintf(msg, sizeof msg, "GAME OVER! It's a Draw!\n%d - %d", s1, s2);
            Alert(msg);

            break;
        }
    }
    restart_game();
    return;
}
void optionPvC(int id, int isLoaded) //if the player chooses option 2 (pvc) in the main menu
{
    clearScreen();

    int move, round, hasAMoveBeenPlayed = 0;
    if (!isLoaded)
    {
        char name1[INPUT_MAX + 1];
        askName(name1, "Enter Name 1: ", NULL);
        int age1 = askAge("Enter Age 1: ");
        clearScreen();

        pl[0] = (player){"", age1, 0, 0, 0, 'X'};
        snprintf(pl[0].name, sizeof pl[0].name, "%s", name1);
        pl[1] = (player){"Computer", 999, 1, 0, 0, 'O'};

        initBoard(&bd[0]);
        id = generateID();
        bd[0].turn = 0;
        round = 0;
    }
    else
    {
        round = bd[0].turn;
        pl[0].symbol = 'X';
        pl[1].symbol = 'O';
    }

    printFullBoard(bd[0], id, pl[0], pl[1], pl[1].playerType);
    int status;
    while ((move = tolower(_getch())) != 'q')
    {
        switch (move)
        {
        case 'u':
            if (!undoMove())
                round -= 2;
            break;
        case 'r':
            if (!redoMove())
                round += 2;
            break;
        case 'n':
            restart_game();
            round = 0;
            isLoaded = 0;
            hasAMoveBeenPlayed = 0;
            break;
        case 's':
            status = saveGame(id);
            if (status != -1)
            {
                prof buff;
                buff.matchHistory = NULL;
                char temp[200];
                strcpy(temp , pl[0].name);
                if (searchPlayer( temp , &buff) == -1)
                {
                    saveEmptyPlayer(0);
                   
                }
                free(buff.matchHistory);
                strcpy(temp , pl[1].name);
                if (searchPlayer(temp  , &buff) == -1)
                {
                    saveEmptyPlayer(1);
                    
                }
                free(buff.matchHistory);
            }
            
            
            break;
        default:
            if (!makeMove(pl[0], &bd[turnPos.currMove], move))
            {
                round += 2;
                hasAMoveBeenPlayed++;
                computer_move(pl[1], &bd[turnPos.currMove]);
            }
            break;
        }
        clearScreen();
        bd[turnPos.currMove].turn = round;
        printFullBoard(bd[turnPos.currMove], id, pl[0], pl[1], pl[1].playerType);

        if(hasAMoveBeenPlayed == 1) saveID(id);

        if(round==42){
            checkwin();
            saveMatch(id);
            deleteGame(id);
            savePlayer();

            int s1 = bd[turnPos.currMove].scoreP1, s2 = bd[turnPos.currMove].scoreP2;
            char msg[2 * INPUT_MAX + 80];
            if (s1 > s2)
                snprintf(msg, sizeof msg, "GAME OVER! Player 1 (%s) Wins!\n%d - %d", pl[0].name, s1, s2);
            else if (s2 > s1)
                snprintf(msg, sizeof msg, "GAME OVER! Player 2 (%s) Wins!\n%d - %d", pl[1].name, s1, s2);
            else
                snprintf(msg, sizeof msg, "GAME OVER! It's a Draw!\n%d - %d", s1, s2);
            Alert(msg);

            break;
        }
    }
    restart_game();
    return;
}
void optionLoadGame() //if the player chooses option 3 (load a game) in the main menu
{
    clearScreen();

    char *str = loadgameMenuData();
    if (str == NULL) {
        Alert("Cannot access saved games!");
        return;
    }
    if (strcmp(str, "No saved games found!") == 0) {
        free(str);
        Alert("No saved games found!");
        return;
    }
    // Making Array of IDs
    int *Ids = NULL;
    int count = 0;
    int capacity = 0;

    char *token = strtok(str, ",");
    while (token != NULL)
    {
        if (count == capacity)
        {
            int new_cap = capacity == 0 ? 8 : capacity * 2;
            int *tmp = realloc(Ids, new_cap * sizeof(*Ids));
            if (tmp == NULL)
            {
                Alert("realloc Error");
                free(Ids);
                free(str);
                return;
            }
            Ids = tmp;
            capacity = new_cap;
        }
        Ids[count++] = atoi(token);
        token = strtok(NULL, ",");
    }

    // keep only the IDs that still have a save file
    int saved = 0;
    for (int i = 0; i < count; i++) {
        char filename[200];
        snprintf(filename, sizeof filename, "players/%d.txt", Ids[i]);
        FILE *f = fopen(filename, "r");
        if (f != NULL) {
            fclose(f);
            Ids[saved++] = Ids[i];
        }
    }
    count = saved;

    if (count == 0) {
        free(str);
        free(Ids);
        Alert("No saved games found!");
        return;
    }

    // list the IDs below where uniInput draws its box
    int cols, rows;
    getScreenSize(&cols, &rows);

    // Centering Stuff
    int y = (rows - 4) / 2 + 1;          
    int perLine = 8;

    moveCursor((cols - 15) / 2 + 1, y + 5);
    printf(YELLOW "Saved Game IDs:" RESET);

    //puts Ids Neately and nicely :)
    for (int i = 0; i < count && y + 6 + i / perLine <= rows; i++) {
        int inLine = count - (i / perLine) * perLine;    // IDs on this line
        if (inLine > perLine) inLine = perLine;
        int x = (cols - (inLine * 7 - 3)) / 2 + 1;       // 4 digits + 3 spaces each
        moveCursor(x + (i % perLine) * 7, y + 6 + i / perLine);
        printf("%d", Ids[i]);
    }

    char input[INPUT_MAX + 1];
    uniInput(input, "Enter Game ID");

    int valid = strlen(input) > 0 && strlen(input) <= 9; // 9 digits max, so atoi can't overflow
    for (int i = 0; valid && input[i]; i++)
        if (!isdigit((unsigned char)input[i]))
            valid = 0;

    int target = valid ? atoi(input) : -1;
    int found = 0;
    for (int i = 0; i < (int)count; i++)
        if (Ids[i] == target)
            found = 1;

    free(str);
    free(Ids);

    if (!valid)
    {
        Alert("Enter a valid number!");
        return;
    }
    if (!found)
    {
        Alert("Game ID not found!");
        return;
    }

    int status = loadGame(target);
    if (status == -1)
    {
        restart_game();
    }
    else
    {
        if (pl[1].playerType == 1)
            optionPvC(target, 1);
        else
            optionPvP(target, 1);
    }

    return;
}
void optionLeaderboard() //if the player chooses option 4 (leaderboard) in the main menu
{
    int numofplayer = 0;
    prof *recie = NULL;

    int flag = 0;

    while ((flag = chooseLeaderboard()) != 0)
    {
        switch (flag)
        {
        case 1: // Top Players Leaderboard Display
            recie = highScore(&numofplayer);
            printLeaderboard(recie, numofplayer);
            // freeing stuff
            for (int i = 0; i < numofplayer; i++)
                free(recie[i].matchHistory);
            free(recie);
            break;
        case 2: // Search by Player Name (Profile & Match History)
            optionSearchPlayer();
            break;
        case 3: // Highest Score Record Lookup
            optionHighestScore();
            break;
        case 4: // Recent Matches & Filter by Date:
            optionRecentMatches();
            break;
        default:
            break;
        }
    }

    return;
}
void optionRules() //if the player chooses option 5 (show rules) in the main menu
{
    const char *lines[] = {
        "#GAMEPLAY",
        "Two players take turns dropping their pieces into one of the seven",
        "columns. X is Player 1 and O is Player 2 or the Computer. Gravity",
        "pulls each piece down to the lowest empty cell in that column.",
        "",
        "#THE MATCH",
        "The game does not stop at the first four-in-a-row. It continues",
        "until all 42 cells are filled (or until you save, restart or quit).",
        "The player with the highest total score wins, and the result is",
        "recorded on the Leaderboard.",
        "",
        "#SCORING",
        "Connect 4, 5 or 6 identical pieces in a row (horizontal, vertical",
        "or diagonal) to earn points:",
        "  4 in a row = 100 pts   5 in a row = 150 pts   6 in a row = 200 pts",
        "",
        "#CONTROLS",
        "[1-7] Drop | [U] Undo | [R] Redo | [N] Restart | [S] Save | [Q] Quit"};
    int n = sizeof lines / sizeof lines[0];
    int textW = 70;
    int boxW = textW + 4;

    int cols, rows;
    getScreenSize(&cols, &rows);

    // Centering Stuff AGAIN
    int x = (cols - boxW) / 2 + 1;
    int y = (rows - (n + 5)) / 2 + 1;
    if (x < 1)
        x = 1;
    if (y < 1)
        y = 1;

    hideCursor();
    clearScreen();

    // title
    moveCursor((cols - 23) / 2 + 1, y);
    printf(YELLOW "CONNECT 4 - HOW TO PLAY" RESET);

    // top border
    printf(RED);
    drawBorder(x, y + 1, boxW);
    printf(RESET);

    // text rows
    for (int i = 0; i < n; i++)
    {
        moveCursor(x, y + 2 + i);
        printf(RED "|" RESET " ");
        if (lines[i][0] == '#')
            printf(YELLOW "%-*s" RESET, textW, lines[i] + 1);
        else
            printf("%-*s", textW, lines[i]);
        printf(" " RED "|" RESET);
    }

    // bottom border
    printf(RED);
    drawBorder(x, y + 2 + n, boxW);
    printf(RESET);

    // prompt
    moveCursor((cols - 24) / 2 + 1, y + 4 + n);
    printf(GREEN "Press any key to go back" RESET);
    fflush(stdout);

    _getch();

    return;
}

//Functions for choices in the leaderboard screen:

// Search by Player Name (Profile & Match History)
void optionSearchPlayer()
{
    char name[INPUT_MAX + 1];
    clearScreen();
    uniInput(name, "Enter player name:");

    if (!isValidName(name))
    {
        clearScreen();
        Alert("Invalid name!\nUse letters and spaces only.");
        return;
    }

    prof p;
    if (searchPlayer(name, &p) != 0)
    {
        clearScreen();
        Alert("Player not found!");
        return;
    }

    char header[400];
    snprintf(header, sizeof header, "%s (Age: %d)\nHighest Score: %d | Matches: %d | W-L-D: %d-%d-%d",
             p.playerName, p.age, p.highestScore, p.MatchesPlayed, p.win, p.lose, p.draw);

    printMatches(header, p.matchHistory, 0);
    free(p.matchHistory);
}
// Highest Score Record Lookup
void optionHighestScore()
{

    int n = 0;
    prof *all = highScore(&n);
    HighestData **res = (all != NULL && n > 0) ? calloc(n, sizeof *res) : NULL;
    if (res == NULL)
    {
        free(all);
        clearScreen();
        Alert("No players found!");
        return;
    }

    char msg[1500];
    int len = snprintf(msg, sizeof msg, "HIGHEST SCORE: %d", all[0].highestScore);
    int ties = 0;
    for (int i = 0; i < n && all[i].highestScore == all[0].highestScore; i++)
    {
        char name[200];
        snprintf(name, sizeof name, "%s", all[i].playerName); // highestGame changes the name it is given
        HighestData *h = highestGame(name);
        if (h == NULL)
            continue;

        if (++ties <= 3) // a long tie list would not fit on screen
            len += snprintf(msg + len, sizeof msg - len, "\n\nPlayer:   %.30s\nGame ID:  #%d\nOpponent: %.30s\nDate:     %s", all[i].playerName, h->maxGameId, h->op, h->timstamp);
        free(h->op);
        free(h->timstamp);
        free(h);
    }
    if (ties > 3)
        snprintf(msg + len, sizeof msg - len, "\n\n...and %d more", ties - 3);

    clearScreen();
    Alert(ties > 0 ? msg : "No matches recorded yet!");

    for (int i = 0; i < n; i++)
        free(all[i].matchHistory);
    free(res);
    free(all);
}
// Recent Matches & Filter by Date:
void optionRecentMatches()
{
    char title[64] = "LAST 5 MATCHES";
    char *data = fetchGamesSorted(-1, 0, 0);
    if (data == NULL)
    {
        clearScreen();
        Alert("Match history file not found!");
        return;
    }

    while (printMatches(title, data, 1))
    { // returns 1 when the user pressed F
        free(data);

        char in[INPUT_MAX + 1];
        int d, m, y;
        clearScreen();
        uniInput(in, "Enter date (DD/MM/YYYY):");

        if (parseDate(in, &d, &m, &y))
        {
            snprintf(title, sizeof title, "MATCHES ON %02d/%02d/%04d", d, m, y);
            data = fetchGamesSorted(y, m, d);
        }
        else
        {
            clearScreen();
            Alert("Invalid date!\nUse DD/MM/YYYY, for example 26/06/2008");
            snprintf(title, sizeof title, "LAST 5 MATCHES");
            data = fetchGamesSorted(-1, 0, 0);
        }
        if (data == NULL)
            return;
    }
    free(data);
}