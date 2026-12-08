
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned long long zoekPositie(unsigned long long positie, unsigned long long laatsteStap, unsigned long long seedLengte)
{
    for (unsigned long long stap = laatsteStap; stap > 0; stap--)
    {
        unsigned long long oudeLengte =
            seedLengte + (stap - 1) * stap / 2;

        if (positie >= oudeLengte)
        {
            positie = oudeLengte + 2 * stap - 2 - positie;
        }
    }

    return positie;
}

int main()
{
    FILE *bestand = fopen("input.txt", "r");

    if (bestand == NULL)
    {
        printf("Bestand niet gevonden!\n");
        return 1;
    }

    char regel[100] = {0};
    char seed[100] = {0};

    unsigned long long password_start = 0;
    int password_length = 0;

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Seed: %99s", seed);

    int seed_length = strlen(seed);

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Password start: %llu", &password_start);

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Password length: %d", &password_length);

    fclose(bestand);

    password_start += 100000000000000ULL;

    unsigned long long doel_lengte = password_start + password_length - 1;

    unsigned long long huidigeLengte = seed_length;
    unsigned long long laatsteStap = 0;

    while (huidigeLengte < doel_lengte)
    {
        laatsteStap++;
        huidigeLengte += laatsteStap;
    }

    //printf("Seed: %s\n", seed);
    //printf("Password start: %llu\n", password_start);
    //printf("Password length: %d\n", password_length);
    //printf("Laatste stap: %llu\n", laatsteStap);

    char *password = malloc(password_length + 1);

    if (password == NULL)
    {
        printf("Geheugen kon niet worden toegewezen!\n");
        return 1;
    }

    for (int i = 0; i < password_length; i++)
    {
        unsigned long long positie = zoekPositie(password_start - 1 + i, laatsteStap, seed_length);
        password[i] = seed[positie];
    }
    password[password_length] = '\0';
    printf("\nPassword: %s\n", password);

    free(password);

    return 0;
}