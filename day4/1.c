#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_L 10000
#define MAX_K 30

int main(void)
{
    FILE *bestand = fopen("barcodes.txt", "r");

    if (bestand == NULL)
    {
        printf("Bestand niet gevonden!\n");
        return 1;
    }

    char barcodes[MAX_L][MAX_K];
    int aantal = 0;
    char barcode[MAX_K];
    int letter_aantal = 0;

    while (fscanf(bestand, "%29s", barcode) == 1 && aantal < MAX_L)
    {
        strcpy(barcodes[aantal], barcode);
        aantal++;
    }

    fclose(bestand);

    for (int i = 0; i < aantal; i++)
    {
        int lengte = strlen(barcodes[i]);

        for (int j = 1; j <= lengte; j++)
        {
            int geldig = 1;

            for (int k = 0; k < j; k++)
            {
                char kleur = '?';

                for (int l = k; l < lengte; l += j)
                {
                    if (barcodes[i][l] != '?')
                    {
                        if (kleur == '?')
                        {
                            kleur = barcodes[i][l];
                        }
                        else if (kleur != barcodes[i][l])
                        {
                        geldig = 0;
                        break;
                        }
                    }
                }

                if (geldig == 0)
                {
                    break;
                }
            }
            if (geldig == 1)
            {
                letter_aantal += j;
                break;
            }
        }
    }

    printf("%d\n", letter_aantal);

    return 0;
}