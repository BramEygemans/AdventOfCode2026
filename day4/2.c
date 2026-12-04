
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_K 10000

int main(void)
{
    FILE *bestand = fopen("barcodes.txt", "r");

    if (bestand == NULL)
    {
        printf("Bestand niet gevonden!\n");
        return 1;
    }

    char barcode[MAX_K];
    int letter_aantal = 0;

    // De volledige barcode inlezen
    int positie = 0;
    int teken;

    while ((teken = fgetc(bestand)) != EOF && positie < MAX_K - 1)
    {
        if (teken != ' ' && teken != '\n' && teken != '\r' && teken != '\t')
        {
            barcode[positie] = (char)teken;
            positie++;
        }
    }

    barcode[positie] = '\0';

    fclose(bestand);

    int lengte = strlen(barcode);

    // Alle mogelijke lengtes van de instructiereeks testen
    for (int j = 1; j <= lengte; j++)
    {
        int geldig = 1;

        // Elke positie van de instructiereeks controleren
        for (int k = 0; k < j; k++)
        {
            char kleur = '?';

            // Alle overeenkomstige posities vergelijken
            for (int l = k; l < lengte; l += j)
            {
                if (barcode[l] != '?')
                {
                    if (kleur == '?')
                    {
                        kleur = barcode[l];
                    }
                    else if (kleur != barcode[l])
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

        // Eerste geldige lengte is de kortste
        if (geldig == 1)
        {
            letter_aantal = j;
            break;
        }
    }

    printf("%d\n", letter_aantal);

    return 0;
}
