
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 3000

void bfs(int start, int (*verbindingen)[MAX], int afstand[]);
int geldige_positie(int lamp, int px, int py, int (*verbindingen)[MAX], int x[], int y[], int geplaatst[], int afstand[][MAX], int anker_x[], int anker_y[]);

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

    int bestaat[MAX] = {0};
    char regel[100];

    while (fgets(regel, sizeof(regel), bestand) != NULL)
    {
        char *stuk = strtok(regel, "-,\r\n");

        if (stuk == NULL)
            continue;

        int getal = atoi(stuk);

        if (getal <= 0 || getal >= MAX)
            continue;

        bestaat[getal] = 1;

        while ((stuk = strtok(NULL, "-,\r\n")) != NULL)
        {
            int getal2 = atoi(stuk);

            if (getal2 > 0 && getal2 < MAX)
            {
                bestaat[getal2] = 1;
                verbindingen[getal][getal2] = 1;
                verbindingen[getal2][getal] = 1;
            }
        }
    }

    fclose(bestand);

    int x[MAX] = {0};
    int y[MAX] = {0};
    int geplaatst[MAX] = {0};

    int anker_x[3] = {47, 29, 56};
    int anker_y[3] = {30, 59, 35};

    int ankers[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++)
    {
        x[ankers[i]] = anker_x[i];
        y[ankers[i]] = anker_y[i];
        geplaatst[ankers[i]] = 1;
    }

    int afstand[3][MAX];

    for (int i = 0; i < 3; i++)
    {
        bfs(ankers[i], verbindingen, afstand[i]);
    }

    int verandering = 1;

    while (verandering)
    {
        verandering = 0;

        for (int lamp = 1; lamp < MAX; lamp++)
        {
            if (!bestaat[lamp] || geplaatst[lamp])
                continue;

            int mogelijke_x[16];
            int mogelijke_y[16];
            int aantal = 0;

            for (int buur = 1; buur < MAX; buur++)
            {
                if (verbindingen[lamp][buur] != 1 || !geplaatst[buur])
                    continue;

                    int dx[4] = {1, -1, 0, 0};
                    int dy[4] = {0, 0, 1, -1};

                for (int d = 0; d < 4; d++)
                {
                    int px = x[buur] + dx[d];
                    int py = y[buur] + dy[d];

                    if (!geldige_positie(
                        lamp, px, py,
                        verbindingen, x, y, geplaatst,
                        afstand, anker_x, anker_y))
                        continue;

                        int dubbel = 0;

                    for (int k = 0; k < aantal; k++)
                    {
                        if (mogelijke_x[k] == px &&
                            mogelijke_y[k] == py)
                        {
                            dubbel = 1;
                            break;
                        }
                    }

                    if (!dubbel && aantal < 16)
                    {
                        mogelijke_x[aantal] = px;
                        mogelijke_y[aantal] = py;
                        aantal++;
                    }
                }
            }

            if (aantal == 1)
            {
                x[lamp] = mogelijke_x[0];
                y[lamp] = mogelijke_y[0];

                geplaatst[lamp] = 1;
                verandering = 1;
            }
        }
    }
    if (geplaatst[2026])
    {
        printf("Lamp 2026 staat op: (%d, %d)\n", x[2026], y[2026]);
    }

    int totaal = 0;
    int onbekend = 0;

    for (int i = 1; i < MAX; i++)
    {
        if (bestaat[i])
        {
            totaal++;

            if (!geplaatst[i])
                onbekend++;
        }
    }

    printf("Totaal aantal lampen: %d\n", totaal);
    printf("Nog niet geplaatst: %d\n", onbekend);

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
    wachtrij[achter++] = start;

    while (voor < achter)
    {
        int huidige = wachtrij[voor++];

        for (int j = 1; j < MAX; j++)
        {
            if (verbindingen[huidige][j] == 1 && afstand[j] == -1)
            {
                afstand[j] = afstand[huidige] + 1;
                wachtrij[achter++] = j;
            }
        }
    }
}

int geldige_positie(int lamp, int px, int py, int (*verbindingen)[MAX], int x[], int y[], int geplaatst[], int afstand[][MAX], int anker_x[], int anker_y[]){

    for (int i = 0; i < 3; i++)
    {
        int dx = abs(px - anker_x[i]);
        int dy = abs(py - anker_y[i]);

        int verwachte_afstand = dx + dy;

        if (afstand[i][lamp] != verwachte_afstand)
            return 0;
    }
    for (int buur = 1; buur < MAX; buur++)
    {
        if (verbindingen[lamp][buur] == 1 &&
            geplaatst[buur])
        {
            int afstand_buur =
                abs(px - x[buur]) + abs(py - y[buur]);

            if (afstand_buur != 1)
                return 0;
        }
    }

    return 1;
}