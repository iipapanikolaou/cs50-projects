#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int changeOwned;
    do
    {
        changeOwned = get_int("Enter the customers change: ");
    }
    while (changeOwned < 1);

    int changeAmount[] = {25, 10, 5, 1};
    int totalCoins = 0;
    int coinsToGive = 0;
    int index = 0;

    do
    {
        coinsToGive = changeOwned / changeAmount[index];
        totalCoins += coinsToGive;
        changeOwned -= coinsToGive * changeAmount[index];
        index += 1;
    }
    while (changeOwned > 0);

    printf("%i\n", totalCoins);
}
