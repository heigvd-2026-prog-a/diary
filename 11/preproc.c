// Pour voir le résultat du préprocesseur :
//     gcc -E -P preproc.c
// La sortie est longue à cause de <stdio.h> : le code de main est à la fin.
#include <stdio.h>

// Macro sans paramètre : simple remplacement de texte
#define GREETING "salut les amis"
#define SIZE 10

// Macro avec paramètres : le texte des arguments est recopié tel quel
#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))

// Configuration à la compilation
#define EN 1
#define FR 2
#ifndef LANGUAGE
#define LANGUAGE FR // Changez ici, ou compilez avec -DLANGUAGE=EN
#endif

int main() {
    // #include recopie le contenu du fichier à cet endroit précis
#include "greetings.txt"

    printf("%s\n", GREETING);

    int t[SIZE];
    printf("t contient %zu octets\n", sizeof(t));

    // SQUARE_BAD(1 + 2) devient 1 + 2 * 1 + 2, soit 5
    printf("SQUARE_BAD(1 + 2) = %d\n", SQUARE_BAD(1 + 2));
    printf("SQUARE(1 + 2)     = %d\n", SQUARE(1 + 2));

#if LANGUAGE == FR
    printf("Bonjour !\n");
#elif LANGUAGE == EN
    printf("Hello!\n");
#else
#error "Langue inconnue"
#endif

#if 0
    Ce bloc est ignoré par le compilateur, mais pas par le préprocesseur.
    printf("Jamais affiché\n");
#endif

    // Macros prédéfinies
    printf("Fichier %s, ligne %d, compilé le %s\n", __FILE__, __LINE__, __DATE__);
}
