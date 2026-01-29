#include <cs50.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define LISTSIZE 1000

#define EXACT 2
#define CLOSE 1
#define WRONG 0

#define GREEN "\e[38;2;255;255;255;1m\e[48;2;106;170;100;1m"
#define YELLOW "\e[38;2;255;255;255;1m\e[48;2;201;180;88;1m"
#define RED "\e[38;2;255;255;255;1m\e[48;2;220;20;60;1m"
#define RESET "\e[0;39m"

// Prototypes
string get_guess(int wordsize);
void load_words(char options[][9], int wordsize);
string choose_word(char options[][9]);
void init_status(int status[], int wordsize);
int check_word(string guess, int wordsize, int status[], string choice);
void print_word(string guess, int wordsize, int status[]);

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./wordle wordsize\n");
        return 1;
    }

    int wordsize = atoi(argv[1]);
    if (wordsize < 5 || wordsize > 8)
    {
        printf("Error: wordsize must be between 5 and 8\n");
        return 1;
    }

    char options[LISTSIZE][9];  // 8 letras + '\0'
    load_words(options, wordsize);
    string choice = choose_word(options);
    int guesses = wordsize + 1;
    bool won = false;

    printf(GREEN "WORDLE \n" RESET);
    printf("Tenta adivinhar a palavra de %i letras em %i tentativas!\n\n", wordsize, guesses);

    for (int i = 0; i < guesses; i++)
    {
        string guess = get_guess(wordsize);
        int status[wordsize];
        init_status(status, wordsize);

        int score = check_word(guess, wordsize, status, choice);
        printf("Tentativa %i: ", i + 1);
        print_word(guess, wordsize, status);

        if (score == EXACT * wordsize)
        {
            won = true;
            break;
        }
    }

    if (won)
    {
        printf(GREEN "\nParabéns, acertaste!\n" RESET);
    }
    else
    {
        printf(RED "\nPerdeste! A palavra era: %s\n" RESET, choice);
    }

    return 0;
}

// --------------------------- FUNÇÕES AUXILIARES ---------------------------

void load_words(char options[][9], int wordsize)
{
    char filename[10];
    sprintf(filename, "%i.txt", wordsize);
    FILE *file = fopen(filename, "r");

    if (!file)
    {
        printf("Erro ao abrir o ficheiro %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < LISTSIZE; i++)
    {
        fscanf(file, "%s", options[i]);
    }

    fclose(file);
}

string choose_word(char options[][9])
{
    srand(time(NULL));
    return options[rand() % LISTSIZE];
}

void init_status(int status[], int wordsize)
{
    for (int i = 0; i < wordsize; i++)
    {
        status[i] = WRONG;
    }
}

string get_guess(int wordsize)
{
    string guess;
    do
    {
        guess = get_string("Adivinha (%i letras): ", wordsize);
    }
    while (strlen(guess) != wordsize);

    return guess;
}

int check_word(string guess, int wordsize, int status[], string choice)
{
    bool used_in_choice[wordsize];
    bool used_in_guess[wordsize];
    int score = 0;

    for (int i = 0; i < wordsize; i++)
    {
        used_in_choice[i] = false;
        used_in_guess[i] = false;
    }

    // Verifica EXACT
    for (int i = 0; i < wordsize; i++)
    {
        if (guess[i] == choice[i])
        {
            status[i] = EXACT;
            used_in_choice[i] = true;
            used_in_guess[i] = true;
            score += EXACT;
        }
    }

    // Verifica CLOSE
    for (int i = 0; i < wordsize; i++)
    {
        if (!used_in_guess[i])
        {
            for (int j = 0; j < wordsize; j++)
            {
                if (!used_in_choice[j] && guess[i] == choice[j])
                {
                    status[i] = CLOSE;
                    used_in_choice[j] = true;
                    score += CLOSE;
                    break;
                }
            }
        }
    }

    return score;
}

void print_word(string guess, int wordsize, int status[])
{
    for (int i = 0; i < wordsize; i++)
    {
        if (status[i] == EXACT)
        {
            printf(GREEN "%c" RESET, guess[i]);
        }
        else if (status[i] == CLOSE)
        {
            printf(YELLOW "%c" RESET, guess[i]);
        }
        else
        {
            printf(RED "%c" RESET, guess[i]);
        }
    }
    printf("\n");
}
