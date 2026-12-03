#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIJNEN 500
#define MAX_KOLOMMEN 500

int main(void)
{
    FILE *bestand = fopen("boom.txt", "r");

    if (bestand == NULL)
    {
        printf("Bestand niet gevonden!\n");
        return 1;
    }

    char lijnen[MAX_LIJNEN][MAX_KOLOMMEN];
    int aantal_l = 0;
    int aantal_k = 0;

    while (aantal_l < MAX_LIJNEN &&
           fscanf(bestand, "%199s", lijnen[aantal_l]) == 1)
    {
        aantal_l++;
    }

    fclose(bestand);

    aantal_k = strlen(lijnen[0]);

    int vierkant = 0;

    for (int i = 0; i < aantal_l; i++)
    {
        for (int j = 0; j < aantal_k; j++)
        {
            for (int zijde = 1; i + zijde < aantal_l && j + zijde < aantal_k; zijde++)
            {
                if (lijnen[i][j] == '#' && lijnen[i][j + zijde] == '#' && lijnen[i + zijde][j] == '#' && lijnen[i + zijde][j + zijde] == '#')
                {
                    vierkant++;
                }
            }
        }
    }

    printf("%d", vierkant);
}