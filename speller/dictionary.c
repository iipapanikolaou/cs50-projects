// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26;

// Hash table
node *table[N];

// Keep track of dictionary words
unsigned int dictWordCount = 0;

char *strToLower(const char *word);

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    int hashIndex = hash(word);
    node *checkPtr = table[hashIndex];
    if (checkPtr == NULL)
    {
        return false;
    }

    char *lcaseWord = strToLower(word);
    if (lcaseWord == NULL)
    {
        printf("Could not create memory for lower case string");
        free(lcaseWord);
        return false;
    }

    while (checkPtr != NULL)
    {
        if (strcmp(lcaseWord, checkPtr->word) == 0)
        {
            free(lcaseWord);
            return true;
        }
        checkPtr = checkPtr->next;
    }

    free(lcaseWord);
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    return tolower(word[0]) - 'a';
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{

    for (int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }

    // Read dictionary txt file
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        printf("Could not open dictionary file %s.\n", dictionary);
        return false;
    }

    char *strBuffer = malloc(sizeof(char) * (LENGTH + 1));
    int index = 0;
    int hashIndex = 0;
    char c;
    while (fread(&c, sizeof(char), 1, file))
    {
        if (isalpha(c) || (c == '\''))
        {
            strBuffer[index] = c;
            index++;
        }
        else
        {
            strBuffer[index] = '\0';

            node *wordNode = malloc(sizeof(node));
            if (wordNode == NULL)
            {
                printf("Could not allocate memory for word node\n");
                free(strBuffer);
                free(wordNode);
                return false;
            }

            memset(wordNode->word, '\0', LENGTH + 1); // Clears the buffer
            strcpy(wordNode->word, strBuffer);

            hashIndex = hash(wordNode->word);
            wordNode->next = table[hashIndex];
            table[hashIndex] = wordNode;

            dictWordCount++;
            index = 0;
        }
    }

    fclose(file);
    free(strBuffer);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    return dictWordCount;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    node *checkPtr;

    for (int i = 0; i < N; i++)
    {
        checkPtr = table[i];

        while (checkPtr != NULL)
        {
            node *deletePtr = checkPtr;
            checkPtr = checkPtr->next;
            free(deletePtr);
        }

        table[i] = NULL;
    }

    return true;
}

char *strToLower(const char *word)
{
    // Allocate memory for the new string (including space for null terminator)
    char *copiedString = malloc((strlen(word) + 1) * sizeof(char));

    if (copiedString == NULL)
    {
        // Handle memory allocation failure
        return NULL;
    }

    // Copy the original string to copiedString
    memset(copiedString, '\0', strlen(word) + 1);
    strcpy(copiedString, word);

    // Get the length of the word once, to avoid multiple strlen() calls
    int copyLength = strlen(copiedString);

    // Convert each character to lowercase
    for (int i = 0; i < copyLength; i++)
    {
        copiedString[i] = tolower(copiedString[i]);
    }

    return copiedString; // Corrected missing semicolon
}
