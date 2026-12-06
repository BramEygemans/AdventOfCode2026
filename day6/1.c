
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 3000

void bfs(int start, int (*verbindingen)[MAX], int afstand[]);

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
    int bestaat[MAX] = {0};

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
                bestaat[getal] = 1;
                bestaat[getal2] = 1;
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
    int grootste_afstand = 0;
    int kleinste_afstand = MAX;
    int middelste_lamp = 0;
    for (int i = 1; i < MAX; i++)
    {
        if (bestaat[i] == 1)
        {
            bfs(i, verbindingen, afstand);

            int grootste_afstand = 0;

            for (int j = 1; j < MAX; j++)
            {
                if (bestaat[j] == 1)
                {
                    if (afstand[j] > grootste_afstand)
                    {
                        grootste_afstand = afstand[j];
                    }
                }
            }
            if (grootste_afstand < kleinste_afstand)
            {
                kleinste_afstand = grootste_afstand;
                middelste_lamp = i;
            }
        }
    }
    printf("Middelste lamp: %d\n", middelste_lamp);
    
    free(verbindingen);

    return 0;
}

void bfs(int start, int (*verbindingen)[MAX], int afstand[])
{
    int wachtrij[MAX];
    int voor = 0;
    int achter = 0;

    for (int i = 0; i < MAX; i++)
    {
        afstand[i] = -1;
    }

    afstand[start] = 0;
    wachtrij[achter] = start;
    achter++;

    while (voor < achter)
    {
        int huidige = wachtrij[voor];
        voor++;

        for (int j = 1; j < MAX; j++)
        {
            if (verbindingen[huidige][j] == 1 && afstand[j] == -1){
                afstand[j] = afstand[huidige] + 1;
                wachtrij[achter] = j;
                achter++;
            }

        }
    }
}

