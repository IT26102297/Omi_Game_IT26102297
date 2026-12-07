#include <stdio.h>
#include "omi.h"

int putPartnerCards(struct Game *game)
{
    FILE *file = fopen("partner_cards.txt", "w");
    int i;

    if (file == NULL)
        return 0;

    for (i = 0; i < game->people[2].cardTotal; i++)
    {
        fprintf(file, "%d %c\n",
                game->people[2].cards[i].number,
                game->people[2].cards[i].shape);
    }

    fclose(file);
    return 1;
}

int getPartnerCards(struct Card cards[])
{
    FILE *file = fopen("partner_cards.txt", "r");
    int amount = 0;
    int value;
    char suit;

    if (file == NULL)
        return 0;

    while (amount < 8 && fscanf(file, "%d %c", &value, &suit) == 2)
    {
        cards[amount].number = value;
        cards[amount].shape = suit;
        amount++;
    }

    fclose(file);
    return amount;
}

int takePartnerCard(struct Card card)
{
    struct Card oldCards[8];
 int oldAmount = getPartnerCards(oldCards);
    int removed = 0;
    int i;
    FILE *file = fopen("partner_cards.txt", "w");

    if (file == NULL)
        return 0;

    for (i = 0; i < oldAmount; i++)
    {
        if (removed == 0 &&
            oldCards[i].number == card.number &&
            oldCards[i].shape == card.shape)
        {
            removed = 1;
        }
        else
        {
            fprintf(file, "%d %c\n",
                    oldCards[i].number, oldCards[i].shape);
        }
    }

    fclose(file);
    return removed;
}

void saveMatch(struct Game *game)
{
    FILE *file = fopen("match_result.txt", "w");

    if (file == NULL)
    {
        printf("Cannot write match_result.txt\n");
        return;
    }

    fprintf(file, "OMI MATCH RESULT\n");
    fprintf(file, "Deals played: %d\n", game->dealCount);
    fprintf(file, "Team 1 score: %d\n", game->points[0]);
    fprintf(file, "Team 2 score: %d\n", game->points[1]);
  if (game->points[0] >= 10)
        fprintf(file, "Winner: Team 1\n");
    else
        fprintf(file, "Winner: Team 2\n");

    fclose(file);
}
