/**
 * Calcule la moyenne des nombres réels lus sur l'entrée standard.
 *
 * La saisie s'arrête à la première valeur invalide, à la fin de l'entrée
 * (Ctrl+D sous Linux et macOS) ou lorsque le tableau est plein.
 *
 * $ echo "12 15.5 18" | ./mean
 * Moyenne de 3 valeurs : 15.17
 */
#include <stdio.h>

#define MAX_VALUES 100

double mean(const double values[], int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += values[i];
    }
    return sum / size;
}

int main(void) {
    double values[MAX_VALUES];
    int count = 0;

    // On vérifie d'abord qu'il reste de la place, puis on lit la valeur.
    // count n'augmente que si scanf a réussi.
    while (count < MAX_VALUES && scanf("%lf", &values[count]) == 1) {
        count++;
    }

    if (count == 0) {
        fprintf(stderr, "Aucune valeur saisie.\n");
        return 1;
    }

    printf("Moyenne de %d valeurs : %.2f\n", count, mean(values, count));
    return 0;
}
