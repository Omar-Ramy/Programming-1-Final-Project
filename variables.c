#include "variables.h"

board bd[MAX_STEP]; // like book of 42 pages each page has move (max moves 42)
player pl[PLAYERS]; // declaring 2 players
POS turnPos;
POS chain[MAX_CHAIN];
int chainCount = 0;