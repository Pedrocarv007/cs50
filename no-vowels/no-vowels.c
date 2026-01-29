// Write a function to replace vowels with numbers
// Get practice with strings
// Get practice with command line
// Get practice with switch

#include <cs50.h>
#include <stdio.h>
#include <string.h>

string replace(string argv[]);

int main(int argc, string argv[])
{
    if (argc == 2)
    {
        printf("%s\n", replace(argv));
    }
    else
    {
        printf("1\n");
    }
}

string replace(string argv[1])
{
    string w = argv[1];
    int len = strlen(w);
    for (int i = 0; i < len; i++)
    {
        switch (w[i])
        {
            case 'a':
                w[i] = '6';
                break;
            case 'e':
                w[i] = '3';
                break;
            case 'i':
                w[i] = '1';
                break;
            case 'o':
                w[i] = '0';
                break;
        }
    }

    return w;
}
