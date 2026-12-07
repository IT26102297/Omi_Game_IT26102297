#include <stdlib.h>
#include "omi.h"

void makeCards(struct Card pack[])
{
    char suitList[4] = {'C', 'D', 'H', 'S'};
    int place = 0;
    int suit;
    int value;

    for (suit = 0; suit < 4; suit++)
    {
        for (value = 7; value <= 14; value++)
        {
            pack[place].number = value;
            pack[place].shape = suitList[suit];
            place++;
        }
    }
}

void mixCards(struct Card pack[])
{
    int i;
    for (i = 31; i > 0; i--)
    {
        int randomPlace = rand() % (i + 1);
        struct Card save = pack[i];
        pack[i] = pack[randomPlace];
        pack[randomPlace] = save;
    }
}

void giveCards(struct Game *game, struct Card pack[], int firstCard, int cardsEach)
{
    int cardPlace = firstCard;
    int round;
    int player;

    for (round = 0; round < cardsEach; round++)
    {
        for (player = 0; player < 4; player++)
        {
            int count = game->people[player].cardTotal;
            game->people[player].cards[count] = pack[cardPlace];
            game->people[player].cardTotal++;
            cardPlace++;
        }
    }
}

void arrangeCards(struct Card cards[], int amount)
{
    int i;
    int j;

    for (i = 0; i < amount - 1; i++)
    {
        for (j = 0; j < amount - i - 1; j++)
        {
            if (cards[j].shape > cards[j + 1].shape ||
                (cards[j].shape == cards[j + 1].shape &&
                 cards[j].number > cards[j + 1].number))
            {
                struct Card temp = cards[j];
                cards[j] = cards[j + 1];
                cards[j + 1] = temp;
            }
        }
    }
}

void deleteCard(struct Card cards[], int *amount, int position)
{
    int i;
    for (i = position; i < *amount - 1; i++)
    {
        cards[i] = cards[i + 1];
    }
    (*amount)--;
}

void printCard(FILE *where, struct Card card)
{
    if (card.number <= 10)
        fprintf(where, "%d", card.number);
    else
        fprintf(where, "%c", "JQKA"[card.number - 11]);

    fprintf(where, "%c", card.shape);
}
void printSuit(FILE *where, char suit)
{
    if (suit == 'C')
        fprintf(where, "Clubs");
    else if (suit == 'D')
        fprintf(where, "Diamonds");
    else if (suit == 'H')
        fprintf(where, "Hearts");
    else if (suit == 'S')
        fprintf(where, "Spades");
}

void printPlayer(FILE *where, int player)
{
    if (player == 0)
        fprintf(where, "Player 1 (You)");
    else if (player == 1)
        fprintf(where, "Player 2 (Opponent)");
    else if (player == 2)
        fprintf(where, "Player 3 (Partner)");
    else
        fprintf(where, "Player 4 (Opponent)");
}
