#include <cs50.h>
#include <stdio.h>

int get_cents(void);
int calculate_quarters(int cents);
int calculate_dimes(int cents);
int calculate_nickels(int cents);
int calculate_pennies(int cents);

int main(void)
{
    // Ask how many cents the customer is owed
    int cents = get_cents();

    // Calculate the number of quarters to give the customer
    int quarters = calculate_quarters(cents);
    cents = cents - quarters * 25;

    // Calculate the number of dimes to give the customer
    int dimes = calculate_dimes(cents);
    cents = cents - dimes * 10;

    // Calculate the number of nickels to give the customer
    int nickels = calculate_nickels(cents);
    cents = cents - nickels * 5;

    // Calculate the number of pennies to give the customer
    int pennies = calculate_pennies(cents);
    cents = cents - pennies * 1;

    // Sum coins
    int coins = quarters + dimes + nickels + pennies;

    // Print total number of coins to give the customer
    printf("%i\n", coins);
}

int get_cents(void)
{
    int n;
    do
    {
        n = get_int("Change owed: ");
    }
    while (n < 0);
    return n;
}
int quarters = 25;
int dimes = 10;
int nickels = 5;
int pennies = 1;
int s;
int q = 0;
int d = 0;
int ni = 0;
int p = 0;
int calculate_quarters(int cents)
{
    // TODO
    while (quarters <= cents || quarters <= cents)
    {
        s = cents - quarters;
        quarters = quarters + 25;
        q++;
    }
    return q;
    quarters = quarters - (q * 25);
}

int calculate_dimes(int cents)
{
    // TODO
    while (dimes <= s || dimes <= cents)
    {
        s = s - dimes;
        dimes = dimes + 10;
        d++;
    }
    return d;
    dimes = dimes - (d * 10);
}

int calculate_nickels(int cents)
{
    // TODO
    while (nickels <= s || nickels <= cents)
    {
        s = s - nickels;
        nickels = nickels + 5;
        ni++;
    }
    return ni;
    nickels = nickels - (ni * 5);
}

int calculate_pennies(int cents)
{
    // TODO
    while (pennies <= s || pennies <= cents)
    {
        s = s - pennies;
        pennies = pennies + 1;
        p++;
    }
    return p;
    pennies = pennies - (p * 1);
}
