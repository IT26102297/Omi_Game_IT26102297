#include <stdio.h>
#include <stdlib.h>
#include "omi.h"

int getNumber(int low, int high)
{
    int answer;
    int result;
    int character;

    while (1)
    {
        printf("Enter a number (%d-%d): ", low, high);
        result = scanf("%d", &answer);

        if (result == EOF)
            exit(0);

        if (result != 1)
        {
            while ((character = getchar()) != '\n' && character != EOF)
            {
            }
        }
        else if (answer >= low && answer <= high)
        {
            return answer;
        }

        printf("Invalid choice. Try again.\n");
    }
}

void showMyCards(struct Game *game)
{
    int i;

    printf("\nYour cards:\n");
    for (i = 0; i < game->people[0].cardTotal; i++)
    {
        printf("%d. ", i + 1);
        printCard(stdout, game->people[0].cards[i]);
        printf("   ");
    }
    printf("\n");
}
char humanTrump(struct Game *game)
{
    showMyCards(game);

    printf("\nChoose trump suit:\n");
    printf("1. Clubs\n2. Diamonds\n3. Hearts\n4. Spades\n");

    switch (getNumber(1, 4))
    {
        case 1: return 'C';
        case 2: return 'D';
        case 3: return 'H';
        default: return 'S';
    }
}

char computerTrump(struct Game *game, int player)
{
    char suits[4] = {'C', 'D', 'H', 'S'};
    char selected = 'C';
    int biggest = -1;
    int s;
    int i;

    for (s = 0; s < 4; s++)
    {
        int count = 0;

        for (i = 0; i < game->people[player].cardTotal; i++)
        {
            if (game->people[player].cards[i].shape == suits[s])
                count++;
        }

        if (count > biggest)
        {
            biggest = count;
            selected = suits[s];
        }
    }

    return selected;
}
int askHumanCard(struct Game *game, char firstSuit)
{
    int allowed[8];
    int allowedCount;
    int choice;
    int i;

    while (1)
    {
        showMyCards(game);

        if (firstSuit != '\0')
        {
            printf("You must play ");
            printSuit(stdout, firstSuit);
            printf(" if you have that suit.\n");
        }

        allowedCount = findLegalCards(game->people[0].cards,
                                      game->people[0].cardTotal,
                                      firstSuit, allowed);

        choice = getNumber(1, game->people[0].cardTotal) - 1;

        for (i = 0; i < allowedCount; i++)
        {
            if (allowed[i] == choice)
                return choice;
        }

        printf("That card is not allowed. Choose again.\n");
    }
}

int playOneTrick(struct Game *game, int firstPlayer, int trickNumber)
{
    struct Card played[4];
    int players[4];
    int amount = 0;
    int i;
    int player;
    int chosen;
    char firstSuit = '\0';
    int winnerPlace;
    int winner;
 printf("\n--- Trick %d ---\n", trickNumber);
    fprintf(game->log, "Trick %d, leader: ", trickNumber);
    printPlayer(game->log, firstPlayer);
    fprintf(game->log, "\n");

    for (i = 0; i < 4; i++)
    {
        player = (firstPlayer + i) % 4;

        if (player == 0)
        {
            chosen = askHumanCard(game, firstSuit);
            played[amount] = game->people[0].cards[chosen];
            deleteCard(game->people[0].cards,
                       &game->people[0].cardTotal, chosen);
        }
        else if (player == 2)
        {
            played[amount] = computerPartner(game, played, players, amount);
        }
        else
        {
            played[amount] = computerOpponent(game, player,
                                               played, players, amount);
        }

        players[amount] = player;

        if (amount == 0)
            firstSuit = played[amount].shape;

        printf("Player %d played ", player + 1);
        printCard(stdout, played[amount]);
        printf("\n");

        fprintf(game->log, "  Player %d played ", player + 1);
        printCard(game->log, played[amount]);
        fprintf(game->log, "\n");

        amount++;
    }

    winnerPlace = findTrickWinner(game, played, 4);
    winner = players[winnerPlace];
  game->trickTotal[winner % 2]++;

    printf("Player %d wins this trick.\n", winner + 1);
    fprintf(game->log, "Trick winner: Player %d\n", winner + 1);

    return winner;
}

void finishDeal(struct Game *game)
{
    int winningTeam;
    int earnedPoints;
    int trumpTeam = game->trumpChooser % 2;

    printf("\nTricks won: Team 1 = %d, Team 2 = %d\n",
           game->trickTotal[0], game->trickTotal[1]);

    fprintf(game->log, "Deal %d tricks: Team 1 = %d, Team 2 = %d\n",
            game->dealCount, game->trickTotal[0], game->trickTotal[1]);

    if (game->trickTotal[0] == game->trickTotal[1])
    {
        game->nextDealIsSpecial = 1;
        printf("The deal is a draw. Next deal is special.\n");
        fprintf(game->log, "Draw. Next deal is special.\n");
        return;
    }

    if (game->trickTotal[0] > game->trickTotal[1])
        winningTeam = 0;
    else
        winningTeam = 1;

    if (game->nextDealIsSpecial == 1)
    {
        earnedPoints = 2;
        game->nextDealIsSpecial = 0;
    }
    else if (winningTeam == trumpTeam)
    {
        earnedPoints = 1;
    }
   else
    {
        earnedPoints = 2;
    }

    game->points[winningTeam] = game->points[winningTeam] + earnedPoints;

    printf("Team %d wins the deal and gets %d point(s).\n",
           winningTeam + 1, earnedPoints);
    printf("Score: Team 1 = %d | Team 2 = %d\n",
           game->points[0], game->points[1]);

    fprintf(game->log, "Team %d gets %d point(s). Score: %d - %d\n",
            winningTeam + 1, earnedPoints,
            game->points[0], game->points[1]);
}

void startMatch(struct Game *game)
{
    game->points[0] = 0;
    game->points[1] = 0;
    game->dealCount = 0;
    game->nextDealIsSpecial = 0;
    game->trumpChooser = 0;

    game->log = fopen("game_log.txt", "w");

    if (game->log == NULL)
    {
        printf("Cannot create game_log.txt\n");
        return;
    }

    fprintf(game->log, "OMI GAME LOG\n");

    while (game->points[0] < 10 && game->points[1] < 10)
    {
        struct Card pack[32];
        int i;
        int leader;

        game->dealCount++;
        game->trickTotal[0] = 0;
      game->trickTotal[1] = 0;

        for (i = 0; i < 4; i++)
            game->people[i].cardTotal = 0;

        printf("\n========== DEAL %d ==========\n", game->dealCount);
        if (game->nextDealIsSpecial)
            printf("Special deal: winner receives 2 points.\n");

        fprintf(game->log, "\n--- Deal %d ---\n", game->dealCount);

        makeCards(pack);
        mixCards(pack);

        /* Four cards are given first so the trump chooser can decide. */
        giveCards(game, pack, 0, 4);
        arrangeCards(game->people[game->trumpChooser].cards,
                     game->people[game->trumpChooser].cardTotal);

        if (game->trumpChooser == 0)
            game->trumpShape = humanTrump(game);
        else
            game->trumpShape = computerTrump(game, game->trumpChooser);

        printf("Player %d selected ", game->trumpChooser + 1);
        printSuit(stdout, game->trumpShape);
        printf(" as trump.\n");

        printPlayer(game->log, game->trumpChooser);
        fprintf(game->log, " selected trump: %c\n", game->trumpShape);

        /* The remaining four cards for each player are dealt. */
        giveCards(game, pack, 16, 4);

        for (i = 0; i < 4; i++)
            arrangeCards(game->people[i].cards,
                         game->people[i].cardTotal);

        if (!putPartnerCards(game))
        {
            printf("Cannot save partner cards.\n");
            fclose(game->log);
            return;
        }
    game->people[2].cardTotal = 0;
        leader = game->trumpChooser;

        for (i = 1; i <= 8; i++)
            leader = playOneTrick(game, leader, i);

        finishDeal(game);
        game->trumpChooser = (game->trumpChooser + 1) % 4;
    }

    printf("\n========== MATCH FINISHED ==========\n");
    printf("Team 1 score: %d\nTeam 2 score: %d\n",
           game->points[0], game->points[1]);

    if (game->points[0] >= 10)
        printf("Team 1 wins the match!\n");
    else
        printf("Team 2 wins the match!\n");

    fprintf(game->log, "\nMATCH FINISHED\n");
    fprintf(game->log, "Team 1 score: %d\nTeam 2 score: %d\n",
            game->points[0], game->points[1]);
    fprintf(game->log, "Winner: Team %d\n",
            game->points[0] >= 10 ? 1 : 2);

    fclose(game->log);
    saveMatch(game);
}
