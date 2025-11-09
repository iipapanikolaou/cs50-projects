#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int getScore(string s);
int letterValue(char letter);

int main(void)
{

    string player1 = get_string("Player 1:");
    string player2 = get_string("Player 2:");

    int score1 = getScore(player1);
    int score2 = getScore(player2);

    if (score1 > score2)
    {
        printf("Player 1 wins!\n");
    }
    else if (score2 > score1)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }

    return 0;
}

int getScore(string s)
{
    int sum = 0;

    for (int i = 0; i < strlen(s); i++)
    {
        if (isalpha(s[i]))
        {
            sum += letterValue(toupper(s[i]));
        }
    }

    return sum;
}

int letterValue(char letter)
{
    int alphabetPoints[] = {1, 3, 3, 2,  1, 4, 2, 4, 1, 8, 5, 1, 3,
                            1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};
    int index = letter - 'A';

    return alphabetPoints[index];
}
