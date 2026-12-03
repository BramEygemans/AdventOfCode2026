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
           fscanf(bestand, "%499s", lijnen[aantal_l]) == 1)
    {
        aantal_l++;
    }

    fclose(bestand);

    if (aantal_l == 0)
        return 1;

    aantal_k = strlen(lijnen[0]);

    int vierkant = 0;

    for (int i = 0; i < aantal_l; i++)
    {
        for (int j = 0; j < aantal_k; j++)
        {
            for (int dx = -aantal_k; dx < aantal_k; dx++)
            {
                for (int dy = -aantal_l; dy < aantal_l; dy++)
                {
                    if (dx == 0 && dy == 0)
                    {
                        continue;
                    }
                    int x1 = j;
                    int y1 = i;
                    int x2 = j + dx;
                    int y2 = i + dy;
                    int x3 = j - dy;
                    int y3 = i + dx;
                    int x4 = j + dx - dy;
                    int y4 = i + dx + dy;
                    if (x1 >= 0 && x1 < aantal_k && x2 >= 0 && x2 < aantal_k && x3 >= 0 && x3 < aantal_k && x4 >= 0 && x4 < aantal_k && y1 >= 0 && y1 < aantal_l && y2 >= 0 && y2 < aantal_l && y3 >= 0 && y3 < aantal_l && y4 >= 0 && y4 < aantal_l)
                    {
                        if (lijnen[y1][x1] == '#' && lijnen[y2][x2] == '#' && lijnen[y3][x3] == '#' && lijnen[y4][x4] == '#')
                        {
                            vierkant++;
                        }
                    }
                }
            }
        }
    }
    printf("%d\n", vierkant / 4);       // door dubbel tellen
    printf("%d\n", vierkant);
}