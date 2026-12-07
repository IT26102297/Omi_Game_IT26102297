#include <stdio.h>

struct Card
{
    int number;
    char shape;
};

struct Player
{
    struct Card cards[8];
    int cardTotal;
    char playerName[20];
};

struct Game
{
    struct Player people[4];
    int points[2];
    int trickTotal[2];
    char trumpShape;
    int trumpChooser;
    int nextDealIsSpecial;
    int dealCount;
    FILE *log;
};
