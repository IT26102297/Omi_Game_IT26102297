#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "omi.h"

void showGameRules(void)
{
    printf("\n========== OMI RULES ==========\n");
    printf("There are four players and two teams.\n");
    printf("Players 1 and 3 are Team 1. Players 2 and 4 are Team 2.\n");
    printf("The deck has 32 cards: 7, 8, 9, 10, J, Q, K and A.\n");
    printf("Each player receives eight cards.\n");
    printf("The trump suit is selected after the first four cards.\n");
    printf("Players must follow the suit led if they have it.\n");
    printf("The highest card of the led suit wins, unless a trump is played.\n");
    printf("The winner of a trick leads the next trick.\n");
    printf("There are eight tricks in one deal.\n");
    printf("A drawn deal makes the next deal a special deal.\n");
    printf("The match ends when a team reaches 10 points.\n");
}

int main(void)
{
    struct Game game = {0};
    int menuChoice;

    srand((unsigned int)time(NULL));

    printf("===== OMI CARD GAME =====\n");

    do
    {
        printf("\n1. Start a match\n");
        printf("2. Read game rules\n");
        printf("3. Exit\n");

        menuChoice = getNumber(1, 3);

        if (menuChoice == 1)
            startMatch(&game);
        else if (menuChoice == 2)
            showGameRules();
        else
            printf("Thank you for playing!\n");

    } while (menuChoice != 3);
    return 0;
}
