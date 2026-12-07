#include <stdio.h>
#include <string.h>

#define MAX_REGELS 1000

typedef enum {
    CMD_ONBEKEND = 0,
    CMD_AT = 1,
    CMD_FROM = 2,
    CMD_BETWEEN = 3
} Commando;

typedef struct {
    char naam[32];
    Commando cmd;
    int x;
    int y;
    char p1[32];
    char p2[32];
} Regel;

typedef struct {
    char naam[32];
    int x;
    int y;
    int bekend;
} Locatie;

int zoekLocatie(Locatie locaties[], int aantal, char naam[]) {
    for (int i = 0; i < aantal; i++) {
        if (strcmp(locaties[i].naam, naam) == 0) {
            return i;
        }
    }
    return -1;
}

int main(void) {
    FILE *bestand = fopen("input.txt", "r");
    if (bestand == NULL) {
        printf("Kan bestand niet openen.\n");
        return 1;
    }
    Regel regels[MAX_REGELS];
    int aantal = 0;
    char lijn[256];
    Regel r;
    while (fgets(lijn, sizeof(lijn), bestand) != NULL && aantal < MAX_REGELS) {
        if (sscanf(lijn, "%31s is between %31s and %31s", r.naam, r.p1, r.p2) == 3) {
            r.cmd = CMD_BETWEEN;
            regels[aantal++] = r;
        }

        else if (sscanf(lijn, "%31s is %d,%d from %31s", r.naam, &r.x, &r.y, r.p1) == 4) {
            r.cmd = CMD_FROM;
            regels[aantal++] = r;
        }

        else if (sscanf(lijn, "%31s is at %d,%d", r.naam, &r.x, &r.y) == 3) {
            r.cmd = CMD_AT;
            regels[aantal++] = r;
        }
    }

    fclose(bestand);

    Locatie locaties[MAX_REGELS * 2];
    int aantalLocaties = 0;

    for (int i = 0; i < aantal; i++) {

        char *namen[] = {
            regels[i].naam,
            regels[i].p1,
            regels[i].p2
        };

        int aantalNamen = (regels[i].cmd == CMD_BETWEEN) ? 3 : (regels[i].cmd == CMD_FROM) ? 2 : 1;

        for (int j = 0; j < aantalNamen; j++) {

            if (zoekLocatie(locaties, aantalLocaties, namen[j]) == -1) {

                strcpy(locaties[aantalLocaties].naam, namen[j]);
                locaties[aantalLocaties].bekend = 0;
                aantalLocaties++;
            }
        }
    }
    for (int i = 0; i < aantal; i++) {
        if (regels[i].cmd == CMD_AT) {
            int index = zoekLocatie(locaties, aantalLocaties, regels[i].naam);

            locaties[index].x = regels[i].x;
            locaties[index].y = regels[i].y;
            locaties[index].bekend = 1;
        }
    }
    int shovelGevonden = 0;
    int verandering = 1;
    while (verandering && !shovelGevonden) {
        verandering = 0;
        for (int i = 0; i < aantal; i++) {
            Regel r = regels[i];
            int doel = zoekLocatie(locaties, aantalLocaties, r.naam);
            if (locaties[doel].bekend) {
                continue;
            }
            if (r.cmd == CMD_FROM) {
                int bron = zoekLocatie(locaties, aantalLocaties, r.p1);
                if (locaties[bron].bekend) {
                    locaties[doel].x = locaties[bron].x + r.x;
                    locaties[doel].y = locaties[bron].y + r.y;
                    locaties[doel].bekend = 1;
                    verandering = 1;
                }
            }
            else if (r.cmd == CMD_BETWEEN) {
                int punt1 = zoekLocatie(locaties, aantalLocaties, r.p1);

                int punt2 = zoekLocatie(locaties, aantalLocaties, r.p2);

                if (locaties[punt1].bekend && locaties[punt2].bekend) {

                    locaties[doel].x = (locaties[punt1].x + locaties[punt2].x) / 2;

                    locaties[doel].y = (locaties[punt1].y + locaties[punt2].y) / 2;

                    locaties[doel].bekend = 1;
                    verandering = 1;
                }
            }

            if (strcmp(locaties[doel].naam, "SHOVEL") == 0 &&
                locaties[doel].bekend) {

                shovelGevonden = 1;
            }
        }
    }

    int shovel = zoekLocatie(locaties, aantalLocaties, "SHOVEL");

    if (shovel != -1 && locaties[shovel].bekend) {

        printf("SHOVEL bevindt zich op: %d,%d\n", locaties[shovel].x, locaties[shovel].y);
    }
    else {
        printf("SHOVEL kon niet gevonden worden.\n");
    }
    return 0;
}
