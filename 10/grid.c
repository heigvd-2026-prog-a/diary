/**
 * Afficher la table de multiplicaton jussqu'à 10x10
 */
#include <stdio.h>

#define N 10

int main() {

    int table[N][N];
    // Remplir le tableau
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            table[y][x] = (x+1) * (y+1);
        }
    }
    // Affiche les valeurs
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            printf("%4d ", table[y][x]);
        }
        puts("");
    }
}