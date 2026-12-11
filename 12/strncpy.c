#include <stdio.h>
#include <string.h>

// Affiche les n premiers octets d'un tableau en hexadécimal
void dump(const char *s, int n) {
    for (int i = 0; i < n; i++)
        printf("%02hhx ", s[i]);
    printf("\n");
}

int main() {
    char src[] = "chocolat";

    // Cas 1 : n plus petit que la source, aucun '\0' n'est copié
    char a[16] = "xxxxxxxxxxxxxxx";
    strncpy(a, src, 3);
    dump(a, 16);
    printf("%s\n", a); // "choxxxxxxxxxxxx" : la suite n'a pas été effacée

    // Cas 2 : n plus grand que la source, le reste est rempli de '\0'
    char b[16] = "xxxxxxxxxxxxxxx";
    strncpy(b, src, sizeof(b));
    dump(b, 16);
    printf("%s\n", b);

    // La bonne pratique : poser soi-même la sentinelle
    char c[4];
    strncpy(c, src, sizeof(c) - 1);
    c[sizeof(c) - 1] = '\0';
    printf("%s\n", c); // "cho"
}
