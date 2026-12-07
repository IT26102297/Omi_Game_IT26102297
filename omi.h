#include "structures.h"

void makeCards(struct Card pack[]);
void mixCards(struct Card pack[]);
void giveCards(struct Game *game, struct Card pack[], int firstCard, int cardsEach);
void arrangeCards(struct Card cards[], int amount);
void deleteCard(struct Card cards[], int *amount, int position);
void printCard(FILE *where, struct Card card);
void printSuit(FILE *where, char suit);
void printPlayer(FILE *where, int player);

int getNumber(int low, int high);
void showMyCards(struct Game *game);
char humanTrump(struct Game *game);
char computerTrump(struct Game *game, int player);
int findLegalCards(struct Card cards[], int amount, char firstSuit, int options[]);
int askHumanCard(struct Game *game, char firstSuit);
int cardIsBetter(struct Game *game, struct Card newCard, struct Card oldCard);
int findTrickWinner(struct Game *game, struct Card played[], int amount);
struct Card computerPartner(struct Game *game, struct Card played[], int players[], int amount);
struct Card computerOpponent(struct Game *game, int player, struct Card played[], int players[], int amount);
int chooseComputerCard(struct Game *game, int player, struct Card played[], int players[], int amount);

int putPartnerCards(struct Game *game);
int getPartnerCards(struct Card cards[]);
int takePartnerCard(struct Card card);
void saveMatch(struct Game *game);

int playOneTrick(struct Game *game, int firstPlayer, int trickNumber);
void finishDeal(struct Game *game);
void startMatch(struct Game *game);
void showGameRules(void);
