#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);

int main(void)
{
    string text = get_string("Text: ");

    int letters = count_letters(text);
    int words = count_words(text);
    int sentence = count_sentences(text);

    float cal = 0.0588 * letters / words * 100 - 0.296 * sentence / words * 100 - 15.8;
    int in = round(cal);

    if (in < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (in >= 16)
    {
        printf("Grade 16+\n");
    }
    else if (in > 1)
    {
        printf("Grade %d\n", in);
    }
}
int count_letters(string text)
{
    string w = text;
    int len = strlen(w);
    int a = 0;
    for (int i = 0; i < len; i++)
    {
        if ((w[i] >= 'a' && w[i] <= 'z') || (w[i] >= 'A' && w[i] <= 'Z'))
        {
            a++;
        }
    }

    return a;
}
int count_words(string text)
{
    string p = text;
    int leng = strlen(text);
    int b = 1;

    for (int i = 0; i < leng; i++)
    {
        if (p[i] == ' ')
        {
            b++;
        }
    }
    return b;
}
int count_sentences(string text)
{
    string o = text;
    int l = strlen(o);
    int c = 0;

    for (int i = 0; i < l; i++)
    {
        if (o[i] == '.' || o[i] == '!' || o[i] == '?')
        {
            c++;
        }
    }

    return c;
}