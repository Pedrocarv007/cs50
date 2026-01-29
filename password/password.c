// Check that a password has at least one lowercase letter, uppercase letter, number and symbol
// Practice iterating through a string
// Practice using the ctype library

#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

bool valid(string password);

int main(void)
{
    string password = get_string("Enter your password: ");
    if (valid(password))
    {
        printf("Your password is valid!\n");
    }
    else
    {
        printf("Your password needs at least one uppercase letter, lowercase letter, number and symbol\n");
    }
}

// TODO: Complete the Boolean function below
bool valid(string password)
{
    string p = password;
    int len = strlen(p);
    bool t;

    int a= 0;
    int b = 0;
    int c = 0;
    int d = 0;

    for(int i = 0; i < len; i++)
    {
        if(isupper(p[i]))
        {
            a++;
        }
        if(islower(p[i]))
        {
            b++;
        }
        if(isdigit(p[i]))
        {
            c++;
        }
        if(ispunct(p[i]))
        {
            d++;
        }
        if (a > 0 && b > 0 && c > 0 && d > 0)
        {
            t = true;
        }
        else
        {
            t = false;
        }
    }
    return t;
}
