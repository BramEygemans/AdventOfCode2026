
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_L 100
#define MAX_K 20
#define MAX_RESULTATEN 1000

int vermenigvuldig(int getal, int factor);
int deel(int getal, int deler);
int berekening(int getal, int type, int waarde, int van, int naar);
void toevoegen(int getal, int resultaten[], int *aantal);
int bestaat(int getal, int resultaten[], int aantal);

int main(void)
{
    FILE *bestand = fopen("input.txt", "r");

    if (bestand == NULL)
    {
        printf("Bestand niet gevonden!\n");
        return 1;
    }

    char inputs[MAX_L][MAX_K];
    int aantal = 0;
    char input[MAX_K];

    int knoptype[MAX_L] = {0};
    int waarde[MAX_L] = {0};
    int van[MAX_L] = {0};
    int naar[MAX_L] = {0};

    while (aantal < MAX_L && fscanf(bestand, "%19s", input) == 1)
    {
        strcpy(inputs[aantal], input);
        aantal++;
    }

    fclose(bestand);

    for (int i = 0; i < aantal; i++)
    {
        if (strcmp(inputs[i], "[bksp]") == 0)
        {
            knoptype[i] = 6;
        }
        else if (strcmp(inputs[i], "[oct]") == 0)
        {
            knoptype[i] = 5;
        }
        else if (strncmp(inputs[i], "[/", 2) == 0)
        {
            knoptype[i] = 3;
            sscanf(inputs[i], "[/%d]", &waarde[i]);
        }
        else if (strncmp(inputs[i], "[*", 2) == 0)
        {
            knoptype[i] = 2;
            sscanf(inputs[i], "[*%d]", &waarde[i]);
        }
        else if (strstr(inputs[i], "->") != NULL)
        {
            knoptype[i] = 4;
            sscanf(inputs[i], "[%d->%d]", &van[i], &naar[i]);
        }
        else
        {
            knoptype[i] = 1;
            sscanf(inputs[i], "[%d]", &waarde[i]);
        }
    }

    int resultaten[MAX_RESULTATEN];
    int aantal_resultaten = 0;

    toevoegen(0, resultaten, &aantal_resultaten);

    for (int i = 0; i < aantal; i++)
    {
        int resultaat = berekening(0, knoptype[i], waarde[i], van[i], naar[i]);

        toevoegen(resultaat, resultaten, &aantal_resultaten);
    }

    for (int i = 0; i < aantal; i++)
    {
        for (int j = 0; j < aantal; j++)
        {
            int resultaat = 0;

            resultaat = berekening(resultaat, knoptype[i], waarde[i], van[i], naar[i]);
            resultaat = berekening(resultaat, knoptype[j], waarde[j], van[j], naar[j]);

            toevoegen(resultaat, resultaten, &aantal_resultaten);
        }
    }

    for (int i = 0; i < aantal; i++)
    {
        for (int j = 0; j < aantal; j++)
        {
            for (int k = 0; k < aantal; k++)
            {
                int resultaat = 0;

                resultaat = berekening(resultaat, knoptype[i], waarde[i], van[i], naar[i]);
                resultaat = berekening(resultaat, knoptype[j], waarde[j], van[j], naar[j]);
                resultaat = berekening(resultaat, knoptype[k], waarde[k], van[k], naar[k]);

                toevoegen(resultaat, resultaten, &aantal_resultaten);
            }
        }
    }
    long long som = 0;

    for (int i = 0; i < aantal_resultaten; i++)
    {
        som += resultaten[i];
    }

    printf("Aantal verschillende getallen: %d\n", aantal_resultaten);
    printf("Som van alle getallen: %lld\n", som);

    return 0;
}
int bestaat(int getal, int resultaten[], int aantal)
{
    for (int i = 0; i < aantal; i++)
    {
        if (resultaten[i] == getal)
        {
            return 1;
        }
    }

    return 0;
}
void toevoegen(int getal, int resultaten[], int *aantal)
{
    if (!bestaat(getal, resultaten, *aantal))
    {
        if (*aantal < MAX_RESULTATEN)
        {
            resultaten[*aantal] = getal;
            (*aantal)++;
        }
    }
}
int berekening(int getal, int type, int waarde, int van, int naar)
{
    if (type == 1)
    {
        if (getal == 0)
        {
            getal = waarde;
        }
        else
        {
            getal = getal * 10 + waarde;
        }
    }
    else if (type == 2)
    {
        getal = getal * waarde;
    }
    else if (type == 3)
    {
        getal = getal / waarde;
    }
    else if (type == 4)
    {
        int origineel = getal;
        int positie = 1;

        if (origineel == 0 && van == 0)
        {
            getal = naar;
        }
        else
        {
            while (origineel / positie > 0)
            {
                int cijfer = (origineel / positie) % 10;

                if (cijfer == van)
                {
                    getal = getal + ((naar - van) * positie);
                }

                positie = positie * 10;
            }
        }
    }
    else if (type == 5)
    {
        char buffer[30];

        sprintf(buffer, "%o", getal);
        getal = atoi(buffer);
    }
    else if (type == 6)
    {
        getal = getal / 10;
    }

    return getal;
}