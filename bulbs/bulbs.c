#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

const int BITS_IN_BYTE = 8;
void print_bulb(int bit);
int main(void)
{
    // aks for text
    string text = get_string("Text: ");

    // tranformar  decimal para binario
    int len = strlen(text);
    int bit = 0;
    int b[BITS_IN_BYTE];
    for (int i = 0; i < len; i++)
    {
        for (int j = BITS_IN_BYTE - 1; j >= 0; j--)
        {
            if (text[i] == 0)
            {
                bit = text[i];
                b[j] = bit;
            }
            else if (text[i] == 1)
            {
                bit = text[i];
                text[i]--;
                b[j] = bit;
            }
            else
            {
                bit = text[i] % 2;
                text[i] /= 2;
                b[j] = bit;
            }
        }
        for (int y = 0; y < BITS_IN_BYTE; y++)
        {
            bit = b[y];
            print_bulb(bit);
        }
        printf("\n");
    }
}

void print_bulb(int bit)
{
    if (bit == 0)
    {
        // Dark emoji
        printf("\U000026AB");
    }
    else if (bit == 1)
    {
        // Light emoji
        printf("\U0001F7E1");
    }
}
