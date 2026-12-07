#include <stdio.h>
#include <string.h>
#if 0
    - [x] Recherche d'une sous-chaîne dans une chaîne de caractères
    - [x] Comparaison de chaînes de caractères
    - [x] Concaténation de chaînes de caractères
    - [x] Copie de chaînes de caractères
    - [x] Longueur d'une chaîne de caractères
#endif
int main() {
    // strcmp
    {
        char a[] = "bonjour";
        char b[] = "hello";
        printf("a,b %d\n", strcmp(a, b));
        printf("b,a %d\n", strcmp(b, a));
        printf("a,a %d\n", strcmp(a, a));

        if (strcmp("ola", a) == 0) {
            printf("spanish\n");
        }

        if (strncmp("hel", b, 3) == 0) {
            printf("Commence par hel\n");
        }
    }

    // strcat
    {
        char a[] = "bonjour ";
        char b[] = "ça va?\n";

        #if 0
        strcat(a, b); // Segmentation fault car a n'est pas assez grand
        #else 
        char c[64] = "bonjour ";
        strcat(c, b);
        #endif 
    }

    // strcpy
    {
        char *a = "abcd";
        char b[32];
        strcpy(b, a);

        // Dans ce cas strncpy n'ajoute pas de \0
        strncpy(b, a, 3);
    }

    // strstr
    {
        char haystack[] = "les biscuits sont trop cuits";
        char needle[] = "trop";

        char *p = strstr(haystack, needle);
        printf("%p\n", haystack); 
        printf("%p\n", p); 
        if (p != NULL) printf("%s\n", p);
        printf("Offset from start: %d\n", p - haystack);
    }
}