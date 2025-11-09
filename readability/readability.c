#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

void printGrade(float grade);

int main(void)
{
    string text = get_string("Text: ");

    int letters = 0;
    int sentences = 1;
    int words = 1;
    char currentChar;
    for (int i = 0; i < strlen(text); i++)
    {
        currentChar = text[i];

        if (isalpha(currentChar))
        {
            letters++;
        }

        if (isspace(currentChar))
        {
            words++;
        }

        if (((currentChar) == '.' || (currentChar) == '!' || (currentChar) == '?') &&
            (isspace(text[i + 1])) && (isupper(text[i + 2])))
        {
            sentences++;
        }
    }

    float avgLetters = (letters / (float) words) * 100;
    float avgSentences = (sentences / (float) words) * 100;
    float index = (0.0588 * avgLetters) - (0.296 * avgSentences) - 15.8;

    printGrade(index);

    return 0;
}

void printGrade(float grade)
{
    if (grade < 1)
    {
        printf("Before Grade 1\n");
        return;
    }

    if (grade >= 16)
    {
        printf("Grade 16+\n");
        return;
    }

    int roundGrade = round(grade);
    printf("Grade %i\n", roundGrade);
}
