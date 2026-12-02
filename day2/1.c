#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

int main(void)
{
    FILE *bestand = fopen("letters.txt", "r");

    char letters[MAX];
    int aantal = 0;
    char letter;
    while (fscanf(bestand, "%c", &letter) == 1 && aantal < MAX)
    {
        letters[aantal] = letter;
        aantal++;
    }

    int huidigepositie = 0;
    int doelpositie;
    int totale_afstand = 0;
    char kleuren[] = "roygbv";
    for (int i = 0; i < aantal; i++){
        for (int j = 0; j < 6 ; j++){
            if (kleuren[j] == letters[i]){
                doelpositie = j;
                int afstand = (doelpositie - huidigepositie + 6) % 6;
                    if (afstand == 0){
                    afstand = 6;
                    }
                    totale_afstand += afstand;
                    huidigepositie = doelpositie;
            }
        }
    }
    printf("%d",totale_afstand);
}