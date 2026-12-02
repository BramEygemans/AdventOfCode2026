
#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

int main(void)
{
    FILE *bestand = fopen("letters.txt", "r");

    if (bestand == NULL)
    {
        printf("Bestand kon niet geopend worden.\n");
        return 1;
    }

    char letters[MAX];
    int aantal = 0;
    char letter;

    while (fscanf(bestand, "%c", &letter) == 1 && aantal < MAX)
    {
        letters[aantal] = letter;
        aantal++;
    }

    fclose(bestand);

    int huidigepositie = 0;
    int doelpositie;
    int totale_afstand = 0;

    char kleuren[] = "roygbv";
    int frequenties[6] = {0};

    // Frequenties berekenen
    for (int i = 0; i < aantal; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (kleuren[j] == letters[i])
            {
                frequenties[j]++;
            }
        }
    }

    // Beste beschikbare kleur kiezen
    int resterend = aantal;

    while (resterend > 0)
    {
        int beste_afstand = -1;
        int beste_kleur = -1;

        for (int i = 0; i < 6; i++)
        {
            if (frequenties[i] > 0)
            {
                doelpositie = i;

                int afstand = (doelpositie - huidigepositie + 6) % 6;

                if (afstand == 0)
                {
                    afstand = 6;
                }

                if (afstand > beste_afstand)
                {
                    beste_afstand = afstand;
                    beste_kleur = i;
                }
            }
        }

        totale_afstand += beste_afstand;
        huidigepositie = beste_kleur;

        frequenties[beste_kleur]--;
        resterend--;
    }

    printf("%d\n", totale_afstand);

    return 0;
}
