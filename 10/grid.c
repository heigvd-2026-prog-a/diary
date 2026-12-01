/**
 * Afficher la table de multiplicaton jussqu'à 10x10
 */
#include <stdio.h>

#define N 10

int main() {

    int table[N][N];
    // Remplir le tableau
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            table[x][y] = (x+1) * (y+1);
        }
    }
    // Affiche les valeurs
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            printf("%4d ", table[x][y]);
        }
        puts("");
    }
}