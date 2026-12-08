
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

    unsigned long long password_start = 0;
    int password_length = 0;

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Seed: %19s", seed);

    int seed_length = strlen(seed);

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Password start: %llu", &password_start);
    password_start += 100000000000000ULL;

    fgets(regel, sizeof(regel), bestand);
    sscanf(regel, "Password length: %d", &password_length);

    fclose(bestand);

    int doel_lengte = password_start + password_length - 1;

    return 0;
}
