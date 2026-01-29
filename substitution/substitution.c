#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_alpha(string argv[1]);
int check_repeat(string argv[1]);

int main(int argc, string argv[])
{
    // 1 comand line and get the key
    if (argc == 1 || argc > 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }
    int len = strlen(argv[1]);
    if (len != 26)
    {
        printf("Key must contain 26 characters\n");
        return 1;
    }
    if (only_alpha(argv) == 1)
    {
        printf("Key must be all alpha\n");
        return 1;
    }
    if (check_repeat(argv) == 1)
    {
        printf("The key must not repeat!!\n");
        return 1;
    }
    else
    {
        string text = get_string("plaintext: ");
        int l = strlen(text);

        string key = argv[1];

        for (int i = 0; i < len; i++)
        {
            if (islower(key[i]))
            {
                key[i] = key[i] - 32;
            }
        }
        for (int j = 0; j < l; j++)
        {
            if (isupper(text[j]))
            {
                int letter = text[j] - 65;
                text[j] = key[letter];
            }
            if (islower(text[j]))
            {
                int letter = text[j] - 97;
                text[j] = key[letter] + 32;
            }
            else
            {
                text[j] = text[j];
            }
        }
        printf("ciphertext: %s\n", text);
    }
}

bool only_alpha(string argv[1])
{
    string w = argv[1];
    int l = strlen(w);
    int a = 0;
    int b = 0;
    bool x;

    for (int i = 0; i < l; i++)
    {
        if (isalpha(w[i]))
        {
            a++;
        }
        else
        {
            b++;
        }
    }
    if (a > 0 && b == 0)
    {
        x = 0;
    }
    else
    {
        x = 1;
    }
    return x;
}
int check_repeat(string argv[1])
{
    string w = argv[1];
    int len = strlen(w);
    int a = 0;
    int b = 0;
    bool x;

    for (int i = 0; i < len; i++)
    {
        for (int j = 0; j < i; j++)
        {
            if (w[i] == w[j])
            {
                a++;
            }
            else
            {
                b++;
            }
        }
    }

    if (a > 0)
    {
        x = 1;
    }
    else
    {
        x = 0;
    }
    return x;
}
