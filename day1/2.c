
#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

int main(void)
{
    FILE *bestand = fopen("getallen.txt", "r");

    int getallen[MAX];
    int aantal = 0;
    int getal;

    while (fscanf(bestand, "%d", &getal) == 1 && aantal < MAX)
    {
        getallen[aantal] = getal;
        aantal++;
    }

    fclose(bestand);

    int frequenties[MAX] = {0};

    for (int i = 0; i < aantal; i++)
    {
        frequenties[i] = 1;

        for (int j = 0; j < i; j++)
        {
            if (getallen[i] == getallen[j])
            {
                frequenties[i]++;
                frequenties[j] = 0;
            }
        }
    }

    int topGetallen[3] = {0};
    int topAantal[3] = {MAX};

    for (int i = 0; i < aantal; i++)
    {
        if (frequenties[i] == 0){
            continue;
        }
        if (frequenties[i] < topAantal[0])
        {
            topAantal[2] = topAantal[1];
            topGetallen[2] = topGetallen[1];

            topAantal[1] = topAantal[0];
            topGetallen[1] = topGetallen[0];

            topAantal[0] = frequenties[i];
            topGetallen[0] = getallen[i];
        }
        else if (frequenties[i] < topAantal[1])
        {
            topAantal[2] = topAantal[1];
            topGetallen[2] = topGetallen[1];

            topAantal[1] = frequenties[i];
            topGetallen[1] = getallen[i];
        }
        else if (frequenties[i] < topAantal[2])
        {
            topAantal[2] = frequenties[i];
            topGetallen[2] = getallen[i];
        }
    }

    long long resultaat = 1;
    for (int i = 0; i < 3; i++)
    {
        printf("ID %d komt %d keer voor.\n",
               topGetallen[i], topAantal[i]);

        resultaat *= topGetallen[i];
    }

    printf("Vermenigvuldiging: %lld\n", resultaat);

    return 0;
}
