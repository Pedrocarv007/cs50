#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// Points assigned to each letter of the alphabet
int POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int compute_score(string word);

int main(void)
{
    // Get input words from both players
    string word1 = get_string("Player 1: ");
    string word2 = get_string("Player 2: ");

    // Score both words
    int score1 = compute_score(word1);
    int score2 = compute_score(word2);

    // TODO: Print the winner
    if (score2 < score1)
    {
        printf("Player 1 wins!\n");
    }
    if (score1 < score2)
    {
        printf("Player 2 wins!\n");
    }
    if (score1 == score2)
    {
        printf("Tie!\n");
    }
}

int compute_score(string word)
{
    // TODO: Compute and return score for string
    string w = word;
    int len = strlen(word);
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int e = 0;
    int f = 0;
    int g = 0;

    for (int i = 0; i < len; i++)
    {
        if (isupper(word[i]) || islower(word[i]))
        {
            if (word[i] == 'A' || word[i] == 'a' || word[i] == 'i' || word[i] == 'I' || word[i] == 'E' || word[i] == 'e' ||
                word[i] == 'l' || word[i] == 'L' || word[i] == 'n' || word[i] == 'N' || word[i] == 'o' || word[i] == 'O' ||
                word[i] == 'R' || word[i] == 'r' || word[i] == 'S' || word[i] == 's' || word[i] == 't' || word[i] == 'T' ||
                word[i] == 'u' || word[i] == 'U')
            {
                a = a + 1;
            }
            if (word[i] == 'd' || word[i] == 'D' || word[i] == 'g' || word[i] == 'G')
            {
                b = b + 2;
            }
            if (word[i] == 'b' || word[i] == 'B' || word[i] == 'c' || word[i] == 'C' || word[i] == 'm' || word[i] == 'M' ||
                word[i] == 'p' || word[i] == 'P')
            {
                c = c + 3;
            }
            if (word[i] == 'f' || word[i] == 'F' || word[i] == 'h' || word[i] == 'H' || word[i] == 'v' || word[i] == 'V' ||
                word[i] == 'w' || word[i] == 'W' || word[i] == 'y' || word[i] == 'Y')
            {
                d = d + 4;
            }
            if (word[i] == 'k' || word[i] == 'K')
            {
                e = e + 5;
            }
            if (word[i] == 'j' || word[i] == 'J' || word[i] == 'x' || word[i] == 'X')
            {
                f = f + 8;
            }
            if (word[i] == 'q' || word[i] == 'Q' || word[i] == 'z' || word[i] == 'Z')
            {
                g = g + 10;
            }
        }
    }
    int h = a + b + c + d + e + f + g;
    return h;
}
