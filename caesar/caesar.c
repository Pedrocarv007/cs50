#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_digits(string argv[1]);
string text;
int main(int argc, string argv[])
{
    // only run with 1 comand line
    if (argc == 1 || argc > 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
    // make sure that argv[1] is digit
    if (only_digits(argv) == 1)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
    else
    {
        // converter string argv to a int
        int key = atoi(argv[1]);
        // get plaintext
        text = get_string("plaintext: ");
        int j;
        int y;
        // for each character in the plaintext

        for (j = 0; j < strlen(text); j++)
        {
            if (isalpha(text[j]))
            {
                if (isupper(text[j]))
                {
                    y = 65;
                    text[j] = text[j] - y;
                    text[j] = (text[j] + key) % 26;
                    text[j] = text[j] + y;
                }
                if (islower(text[j]))
                {
                    y = 97;
                    text[j] = text[j] - y;
                    text[j] = (text[j] + key) % 26;
                    text[j] = text[j] + y;
                }
            }
            else
            {
                text[j] = text[j];
            }
        }
        printf("ciphertext: %s", text);

        printf("\n");

        // encrypt the plaintext to cyphertext
    }
}

bool only_digits(string argv[1])
{
    string w = argv[1];
    int len = strlen(w);
    int a = 0;
    int b = 0;
    bool x;

    for (int i = 0; i < len; i++)
    {
        if (isdigit(w[i]))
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
