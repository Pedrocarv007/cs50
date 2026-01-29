// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26;

int number_of_words = 0;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    node *w;
    int index = hash(word);
    w = table[index];
    while (w != NULL)
    {
        if (strcasecmp(word, w->word) == 0)
        {
            return true;
        }
        w = w->next;
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    int len = strlen(word);
    int table_size = N;
    int hash_value = 2;
    for (int i = 0; i < len; i++)
    {
        hash_value = (hash_value * 13 + tolower(word[i])) % table_size;
    }

    return hash_value;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    FILE *dicionary = fopen(dictionary, "r");
    if (dicionary == NULL)
    {
        printf("Could not open file.\n");
        return false;
    }

    node *new = malloc(sizeof(node));
    if (new == NULL)
    {
        return false;
    }

    while (fscanf(dicionary, "%s", new->word) != EOF)
    {
        int index = hash(new->word);
        new->next = table[index];
        table[index] = new;
        new = malloc(sizeof(node));
        number_of_words++;
        if (new == NULL)
        {
            fclose(dicionary);
            free(new);
            return false;
        }
    }
    if (new != NULL)
    {
        free(new);
    }

    fclose(dicionary);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return number_of_words;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    node *cursor;
    node *temp;
    for (int i = 0; i < N; i++)
    {
        cursor = table[i];
        while (cursor != NULL)
        {
            temp = cursor;
            cursor = cursor->next;
            free(temp);
        }
    }
    return true;
}
