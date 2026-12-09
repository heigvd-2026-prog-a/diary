#include <stdio.h>
#include <string.h>

int main() {
    // strlen : longueur sans compter le '\0'
    {
        char s[32] = "bonjour";
        printf("strlen(s) = %zu, sizeof(s) = %zu\n", strlen(s), sizeof(s));
    }

    // strcmp et strncmp : comparaison selon la table ASCII
    {
        char a[] = "bonjour";
        char b[] = "hello";
        printf("strcmp(a, b) = %d\n", strcmp(a, b)); // négatif : 'b' < 'h'
        printf("strcmp(b, a) = %d\n", strcmp(b, a)); // positif
        printf("strcmp(a, a) = %d\n", strcmp(a, a)); // zéro : identiques

        if (strcmp(a, "bonjour") == 0)
            printf("a vaut bien \"bonjour\"\n");

        if (strncmp("hel", b, 3) == 0)
            printf("\"%s\" commence par \"hel\"\n", b);
    }

    // strcpy : la destination doit être assez grande
    {
        const char *src = "abcd";
        char dst[32];
        strcpy(dst, src);
        printf("Copie : %s\n", dst);
    }

    // strcat : ajoute à la fin, la destination doit avoir la place
    {
        char greeting[64] = "bonjour ";
        strcat(greeting, "ça va ?");
        printf("Concaténation : %s\n", greeting);

#if 0
        char too_small[] = "bonjour ";
        strcat(too_small, "ça va ?"); // Débordement : comportement indéfini
#endif
    }

    // strchr et strrchr : recherche d'un caractère
    {
        char path[] = "/home/alice/notes.txt";
        char *dot = strrchr(path, '.'); // dernière occurrence
        if (dot != NULL)
            printf("Extension : %s\n", dot + 1);
    }

    // strstr : recherche d'une sous-chaîne
    {
        char haystack[] = "les biscuits sont trop cuits";
        char needle[] = "trop";

        char *p = strstr(haystack, needle);
        printf("Adresse de haystack : %p\n", (void *)haystack);
        printf("Adresse de p        : %p\n", (void *)p);
        if (p != NULL) {
            printf("Trouvé : \"%s\"\n", p);
            printf("Position : %td\n", p - haystack);
        }
    }
}
