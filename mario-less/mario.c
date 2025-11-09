#include <cs50.h>
#include <stdio.h>

void printCharNTimes(char character, int NTimes);

int main(void)
{
    int pyramidHeight;
    int spacesToPrint;
    int hashestoPrint;
    do
    {
        pyramidHeight = get_int("Pyramid height: ");
    }
    while (pyramidHeight < 1);

    for (int row = 0; row < pyramidHeight; row++)
    {
        spacesToPrint = (pyramidHeight - (row + 1));
        hashestoPrint = (row + 1);

        printCharNTimes(' ', spacesToPrint);
        printCharNTimes('#', hashestoPrint);
        printf("\n");
        printCharNTimes(' ', hashestoPrint);
        printCharNTimes('#', spacesToPrint);

    }
}

// Outputs a specified character to the terminal a given number of times
void printCharNTimes(char character, int NTimes)
{
    for (int n = 0; n < NTimes; n++)
    {
        printf("%c", character);
    }
}
