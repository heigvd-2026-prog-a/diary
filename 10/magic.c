/**
 * Soit un tableau à deux dimensions de NxN éléments 
 * (utilisez `#define N 5` par exemple pour 5 éléments), 
 * écrire la fonction `is_magic` qui retourne vrai si le tableau est un carré magique. 
 * (voir la définition de carré magique sur Wikipedia)
 * Compléter ensuite le programme avec un `main` pour tester votre fonction. 
 */
#include <stdio.h>
#include <stdbool.h>

#define N 3
#define ROW_SUM (N*N*(N*N+1)/(2*N))

bool is_magic(int m[N][N]) {
    // 1. Check each lines
    // 2. Check each columns
    for (int row = 0; row < N; row++) {
        int sum_row = 0, sum_col = 0;
        for (int col = 0; col < N; col++) {
            sum_row += m[row][col];
            sum_col += m[col][row];
        }
        if (sum_row != ROW_SUM || sum_col != ROW_SUM) {
            return false;
        }
    }
    // 3. Check diagonals
    int sum1 = 0, sum2 = 0;
    for (int k = 0; k < N; k++) {
        sum1 += m[k][k];
        sum2 += m[N-k-1][k];
    }
    if (sum1 != ROW_SUM || sum2 != ROW_SUM) {
        return false;
    }
    return true;
}

int main() {
    int m[N][N] = {
        {2,7,6},
        {9,5,1},
        {4,3,8}
    };
    bool value = is_magic(m);
    printf("%s", value ? "valid" : "invalid");
    return 0;
}