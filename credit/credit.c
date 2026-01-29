#include <cs50.h>
#include <math.h>
#include <stdio.h>

int main()
{
    long cn;
    int d = 0;
    int sum = 0;

    // prompt user for card number

    do
    {
        printf("Number: ");
        scanf("%ld", &cn);
    }
    while (cn < 1);

    // store de first digits of the cards
    int amex = cn / pow(10, 13);
    int master = cn / pow(10, 14);
    int visa[2];
    visa[0] = cn / pow(10, 12);
    visa[1] = cn / pow(10, 15);

    // checksum
    while (cn > 0)
    {
        int y = cn % 10;
        cn /= 10;
        d++;

        if (d % 2 == 0)
        {
            y *= 2;
            if (y > 9)
            {
                y -= 9;
            }
        }
        sum += y;
    }

    // check if card is AMEX MASTERCARD VISA or INVALID
    if (sum % 10 == 0)
    {
        if (amex == 34 || amex == 37)
        {
            printf("AMEX\n");
        }
        else if (master == 51 || master == 52 || master == 53 || master == 54 || master == 55)
        {
            printf("MASTERCARD\n");
        }
        else if (visa[0] == 4 || visa[1] == 4)
        {
            printf("VISA\n");
        }
        else
        {
            printf("INVALID\n");
        }
    }
    else
    {
        printf("INVALID\n");
    }
}