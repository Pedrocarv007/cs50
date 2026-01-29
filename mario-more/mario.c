#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // get grid size
    int height;
    do
    {
        height = get_int("height: ");
    }
    while (height > 8 || height < 1);

    // print the users prompt

    // print grid
    int s = height - 1;
    int h = 0;
    int d = 0;
    for (int i = 0; i < height; i++)
    {
        for (int g = s; g > 0; g--)
        {
            printf(" ");
        }
        for (int j = -1; j < i; j++)
        {
            printf("#");
        }
        do
        {
            printf(" ");
            d++;
        }
        while(d < 2);
        for (int j = -1; j < i; j++)
        {
            printf("#");
        }

        d = d - 2;
        s--;
        printf("\n");
    }
}
