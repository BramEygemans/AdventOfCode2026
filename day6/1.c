
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 3000

int main(void)
{
    FILE *bestand = fopen("input.txt", "r");

    if (bestand == NULL)
    {
        printf("Bestand niet gevonden!\n");
        return 1;
    }

    int (*verbindingen)[MAX] = calloc(MAX, sizeof(*verbindingen));

    if (verbindingen == NULL)
    {
        printf("Geheugen kon niet worden gereserveerd!\n");
        fclose(bestand);
        return 1;
    }

    char regel[100];

    while (fgets(regel, sizeof(regel), bestand) != NULL)
    {
        char *stuk = strtok(regel, "-\n");

        if (stuk == NULL)
            continue;

        int getal = atoi(stuk);

        while ((stuk = strtok(NULL, "-,\n")) != NULL)
        {
            int getal2 = atoi(stuk);

            if (getal < MAX && getal2 < MAX)
            {
                verbindingen[getal][getal2] = 1;
                verbindingen[getal2][getal] = 1;
            }
        }
    }

    fclose(bestand);

    int afstand[MAX];
    int wachtrij[MAX];
    int voor = 0;
    int achter = 0;

    for (int i = 1; i < MAX; i++)
    {
        afstand[i] = -1;
        for (int j = i + 1; j < MAX; j++)
        {
            if (verbindingen[i][j] == 1)
            {
                printf("%d en %d\n", i, j);
            }
        }
    }

    free(verbindingen);

    return 0;
}
