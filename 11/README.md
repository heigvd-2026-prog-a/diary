# Semaine 11/16

- [ ] Préprocesseur
- [x] Booleen
- [x] Opérations sur les chaînes de caractères

## `<string.h>`

La bibliothèque `<string.h>` fournit des fonctions pour manipuler les chaînes de caractères. Voici quelques fonctions utiles :

- `strlen` : retourne la longueur d'une chaîne de caractères (sans compter le caractère nul `\0`).
- `strcpy` : copie une chaîne de caractères dans une autre.
- `strncpy` : copie un nombre spécifié de caractères d'une chaîne de caractères dans une autre.
- `strcat` : concatène deux chaînes de caractères.
- `strcmp` : compare deux chaînes de caractères.
- `strncmp` : compare un nombre spécifié de caractères de deux chaînes de caractères.
- `strstr` : recherche une sous-chaîne dans une chaîne de caractères.
- `strchr` : recherche un caractère dans une chaîne de caractères.
- `strtok` : divise une chaîne de caractères en sous-chaînes (tokens) en utilisant un délimiteur.

De plus, il existe des fonctions pour manipuler la mémoire :

- `memset` : remplit une zone mémoire avec un octet spécifié.
- `memcpy` : copie une zone mémoire dans une autre.
  
### strstr

La fonction `strstr` est utilisée pour rechercher la première occurrence d'une sous-chaîne dans une chaîne de caractères. Elle retourne un pointeur vers le début de la sous-chaîne trouvée, ou `NULL` si la sous-chaîne n'est pas trouvée.

Son prototype est le suivant :

```c
char *strstr(const char *haystack, const char *needle);
```

Haystack veut dire "meule de foin" et représente la chaîne dans laquelle on recherche, tandis que needle signifie "aiguille" et représente la sous-chaîne que l'on cherche.

```c
int main() {
    const char *str = "Bonjour le monde";
    const char *sub = "le";
    
    char *result = strstr(str, sub);
    
    if (result != NULL)
        printf("Sous-chaîne trouvée : %s\n", result);
    else
        printf("Sous-chaîne non trouvée.\n");
}
```