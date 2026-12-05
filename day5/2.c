
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_L 100
#define MAX_K 20
#define MAX_GETALLEN 10000

long long vermenigvuldig(int getal, int factor);
int deel(int getal, int deler);
long long berekening(int getal, int type, int waarde, int van, int naar);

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

    int bezocht[MAX_GETALLEN] = {0};

    int getallen[MAX_GETALLEN];

    int begin = 0;
    int einde = 0;

    getallen[einde] = 0;
    einde++;

    bezocht[0] = 1;

    while (begin < einde)
    {
        int getal = getallen[begin];
        begin++;

        for (int i = 0; i < aantal; i++)
        {
            long long resultaat = berekening(getal, knoptype[i], waarde[i], van[i], naar[i] );
            if (resultaat < 0 || resultaat > 9999)
            {
                resultaat = getal;
            }

            // Controleren of het getal al bereikt werd
            if (bezocht[resultaat] == 0)
            {
                bezocht[resultaat] = 1;

                getallen[einde] = (int)resultaat;
                einde++;
            }
        }
    }
    long long som = 0;

    for (int i = 0; i < MAX_GETALLEN; i++)
    {
        if (bezocht[i] == 1)
        {
            som += i;
        }
    }

    printf("Aantal verschillende getallen: %d\n", einde);
    printf("Som van alle getallen: %lld\n", som);

    return 0;
}
long long berekening(int getal, int type, int waarde, int van, int naar)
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