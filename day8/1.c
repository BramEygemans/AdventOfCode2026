
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *bestand = fopen("input.txt", "r");

    if (bestand == NULL) {
        printf("Bestand niet gevonden!\n");
        return 1;
    }

    char regel[100] = {0};
    char seed[2000] = {0};

    int password_start = 0;
    int password_length = 0;

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Seed: %19s", seed);

    int seed_length = strlen(seed);

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Password start: %d", &password_start);

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Password length: %d", &password_length);

    fclose(bestand);

    int doel_lengte = password_start + password_length - 1;

    for (int i = 1; seed_length < doel_lengte; i++) {
        int aantal = i;
        for (int j = 2 * i - 2; j >= i - 1; j--) {
            seed[seed_length] = seed[j];
            seed_length++;
        }

        seed[seed_length] = '\0';
    }

    printf("Password: %.*s\n", password_length, seed + password_start - 1);

    return 0;
}
