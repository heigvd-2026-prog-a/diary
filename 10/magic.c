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

bool is_magic(int m[N][N]) {
    // 1. Check each lines
    
    // 2. Check each columns
    return false;
}

int main() {
    int m[N][N] = {
        {2,7,6},
        {9,5,1},
        {4,3,8}
    };
    bool value = is_magic(m);
}