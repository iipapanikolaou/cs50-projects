#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool hasOnlyAlpha(string s);
string encryptText(string s, string key);
bool containsDuplicateCharacters(string inputText);

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Execution stopped. Inputs more/less than expected (1)!\n");
        return 1;
    }

    if ((!hasOnlyAlpha(argv[1])) || (strlen(argv[1]) != 26))
    {
        printf("Execution stopped. Input should be a 26-letter string!\n");
        return 1;
    }

    if (containsDuplicateCharacters(argv[1]))
    {
        printf("Execution stopped. Duplicate characters are not allowed!\n");
        return 1;
    }

    string key = argv[1];
    string text = get_string("plaintext:  ");
    string cipherText = encryptText(text, key);

    printf("ciphertext: %s", cipherText);
    printf("\n");

    return 0;
}

bool hasOnlyAlpha(string text)
{
    for (int i = 0; i < strlen(text); i++)
    {
        if (!isalpha(text[i]))
        {
            return 0;
        }
    }

    return 1;
}

string encryptText(string plaintext, string cipherKey)
{
    int letterIndex;
    int shiftAmount;
    char plainChar;
    char cipherChar;
    int shiftDistance;

    for (int i = 0; i < strlen(plaintext); i++)
    {
        if (isalpha(plaintext[i]))
        {
            plainChar = toupper(plaintext[i]);
            letterIndex = plainChar - 'A'; // Converts [A-Z] to [0-25]
            cipherChar = toupper(cipherKey[letterIndex]);
            shiftDistance = cipherChar - plainChar;

            plaintext[i] += shiftDistance; // Shift letter position (ASCII) by "shiftDistance" times
        }
    }

    return plaintext;
}

bool containsDuplicateCharacters(string inputText) {
    char characterCount[26];

    // Initialize each element in the array to '0'
    for (int i = 0; i < 26; i++) {
        characterCount[i] = '0';
    }

    char currentChar;
    int alphabetIndex;

    for (int i = 0; i < strlen(inputText); i++) {
        currentChar = toupper(inputText[i]);
        alphabetIndex = currentChar - 'A'; // Maps [A-Z] to [0-25]

        characterCount[alphabetIndex] = (char)(characterCount[alphabetIndex] + 1);

        if (characterCount[alphabetIndex] > '1') {
            return 1; // Duplicate character found
        }
    }
    return 0; // No duplicates
}

