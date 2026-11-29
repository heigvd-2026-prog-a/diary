/**
 * L'opérateur sizeof et la taille des tableaux.
 *
 * Si une assertion est fausse, le programme s'arrête en indiquant la ligne.
 */
#include <assert.h>
#include <stdio.h>

int main(void) {
    // Taille de quelques valeurs, en octets
    assert(sizeof(char) == 1);    // garanti par la norme
    assert(sizeof(42) == 4);      // un int, sur un PC actuel
    assert(sizeof(42.0) == 8);    // un double

    // Tableaux
    assert(sizeof((int[]){1, 2, 3, 4}) == 16);  // 4 int de 4 octets
    assert(sizeof("abcd") == 5);                // 4 lettres et '\0'

    int k[42];
    assert(sizeof(k) == 42 * sizeof(int));

    // La taille entre crochets fait foi, le reste est mis à 0
    int m[10] = {1, 2, 3};
    assert(sizeof(m) == 10 * sizeof(int));
    assert(m[0] == 1 && m[2] == 3);
    assert(m[3] == 0 && m[9] == 0);

    // Nombre d'éléments d'un tableau
    int data[] = {12, 24, 56, 78, 108};
    assert(sizeof(data) / sizeof(data[0]) == 5);

    puts("Toutes les assertions sont vérifiées.");
    return 0;
}
