#include <stdio.h>
#include <stdlib.h>
#include "omi.h"

int findLegalCards(struct Card cards[], int amount, char firstSuit, int options[])
{
    int found = 0;
    int i;

    for (i = 0; i < amount; i++)
    {
        if (firstSuit == '\0' || cards[i].shape == firstSuit)
        {
            options[found] = i;
            found++;
        }
    }

    if (found == 0)
    {
        for (i = 0; i < amount; i++)
        {
            options[found] = i;
            found++;
        }
    }

    return found;
}

int cardIsBetter(struct Game *game, struct Card newCard, struct Card oldCard)
{
    if (newCard.shape == oldCard.shape)
        return newCard.number > oldCard.number;

    if (newCard.shape == game->trumpShape)
        return 1;

    return 0;
}

int findTrickWinner(struct Game *game, struct Card played[], int amount)
{
    int best = 0;
    int i;
  for (i = 1; i < amount; i++)
    {
        if (cardIsBetter(game, played[i], played[best]))
            best = i;
    }

    return best;
}

static int valueOf(struct Game *game, struct Card card)
{
    int value = card.number;
    if (card.shape == game->trumpShape)
        value = value + 100;
    return value;
}

static int smallestLegal(struct Game *game, struct Card cards[],
                         int options[], int optionCount)
{
    int best = options[0];
    int i;

    for (i = 1; i < optionCount; i++)
    {
        int place = options[i];
        if (valueOf(game, cards[place]) < valueOf(game, cards[best]))
            best = place;
    }

    return best;
}

int chooseComputerCard(struct Game *game, int player,
                       struct Card played[], int players[], int amount)
{
    struct Card *hand = game->people[player].cards;
    int handSize = game->people[player].cardTotal;
    int legal[8];
    int legalCount = findLegalCards(hand, handSize,
                                    amount == 0 ? '\0' : played[0].shape,
                                    legal);
    int i;

    if (amount == 0)
    {
 int best = -1;

        for (i = 0; i < handSize; i++)
        {
            if (hand[i].shape != game->trumpShape &&
                (best == -1 || hand[i].number > hand[best].number))
                best = i;
        }

        if (best == -1)
            best = 0;

        return best;
    }
    else
    {
        int currentWinner = findTrickWinner(game, played, amount);
        int winnerPlayer = players[currentWinner];
        int best = -1;

        /* A computer player tries not to waste a high card
           when its own team is already winning. */
        if (winnerPlayer % 2 == player % 2)
            return smallestLegal(game, hand, legal, legalCount);

        for (i = 0; i < legalCount; i++)
        {
            int place = legal[i];

            if (cardIsBetter(game, hand[place], played[currentWinner]))
            {
                if (best == -1 ||
                    valueOf(game, hand[place]) < valueOf(game, hand[best]))
                    best = place;
            }
        }

        if (best == -1)
            best = smallestLegal(game, hand, legal, legalCount);

        return best;
    }
}
struct Card computerPartner(struct Game *game, struct Card played[],
                            int players[], int amount)
{
    struct Card hand[8];
    struct Card chosen;
    int size = getPartnerCards(hand);
    int position;

    if (size < 1)
    {
        printf("Partner card file is empty.\n");
        exit(1);
    }

    /* Use the same simple computer choice rule as the opponents. */
    {
        struct Player saved = game->people[2];
        int i;

        game->people[2].cardTotal = size;
        for (i = 0; i < size; i++)
            game->people[2].cards[i] = hand[i];

        position = chooseComputerCard(game, 2, played, players, amount);
        chosen = game->people[2].cards[position];

        game->people[2] = saved;
    }

    if (!takePartnerCard(chosen))
    {
        printf("Could not update partner_cards.txt\n");
        exit(1);
    }

    return chosen;
}

struct Card computerOpponent(struct Game *game, int player,
                             struct Card played[], int players[], int amount)
{
    int position = chooseComputerCard(game, player, played, players, amount);
    struct Card chosen = game->people[player].cards[position];

    deleteCard(game->people[player].cards,
   &game->people[player].cardTotal, position);

    return chosen;
}
