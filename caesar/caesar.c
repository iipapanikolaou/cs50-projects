#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int strToInt(string numberStr);
bool hasOnlyDigits(string s);
char rotate(char c, int k);

int main(int argc, string argv[])
{

    if (argc != 2)
    {
        printf("Program accepts at least and no more than one CL argument.\n");
        return 1;
    }

    if (!hasOnlyDigits(argv[1]))
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    int key = strToInt(argv[1]);

    string text = get_string("plaintext:  ");

    for (int i = 0; i < strlen(text); i++)
    {
        if (isalpha(text[i]))
        {
            text[i] = rotate(text[i], key);
        }
    }

    printf("ciphertext: %s", text);
    printf("\n");
    return 0;
}

int strToInt(string numberStr)
{
    int numLength = strlen(numberStr);
    int base10 = pow(10, numLength - 1);
    int numberInt = 0;
    char currentChar;
    for (int i = 0; i < numLength; i++)
    {
        currentChar = numberStr[i];
        numberInt += (currentChar % '0') * base10;
        base10 /= 10;
    }

    return numberInt;
}

bool hasOnlyDigits(string s)
{
    for (int i = 0; i < strlen(s); i++)
        if (!isdigit(s[i]))
        {
            return 0;
        }
    return 1;
}

char rotate(char c, int k)
{
    int distanceFromA = toupper(c) - 'A';
    int caesarAlgo = (distanceFromA + k) % 26;
    int steps = caesarAlgo - distanceFromA;

    return c + steps;
}
