#include <stdbool.h>
#include <stdio.h>

int main() {
    printf("true vaut %d, false vaut %d\n", true, false);
    printf("Un bool occupe %zu octet\n", sizeof(bool));

    // Toute valeur non nulle convertie en bool devient 1
    bool b = 42;
    printf("bool b = 42 donne %d\n", b);

    // Le piège : un entier non nul n'est pas forcément égal à true
    int x = 2;
    if (x)
        printf("if (x)         : x est vrai\n");
    if (x == true)
        printf("if (x == true) : x est vrai\n");
    else
        printf("if (x == true) : faux, car 2 != 1\n");

    // La bonne écriture
    bool ready = true;
    if (ready)
        printf("Prêt !\n");
    if (!ready)
        printf("Pas prêt...\n");
}
