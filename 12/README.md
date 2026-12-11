# Semaine 12/16

- [x] Booléens
- [x] Opérations sur les chaînes de caractères
- [x] Préprocesseur

## Booléens

Pendant longtemps, le C n'a pas eu de type booléen. On utilisait simplement des entiers, avec une convention qui reste valable aujourd'hui : `0` signifie « faux » et toute autre valeur signifie « vrai ». C'est cette règle qu'appliquent `if`, `while` et `for` lorsqu'ils évaluent leur condition.

Le standard C99 a ajouté le type `_Bool`, un entier qui ne peut valoir que `0` ou `1`. Son nom est volontairement peu engageant, pour ne pas entrer en conflit avec d'anciens programmes qui définissaient déjà leur propre `bool`. On utilise donc plutôt l'en-tête `<stdbool.h>`, qui est très sommaire puisqu'il contient pour l'essentiel :

```c
#define bool _Bool
#define true 1
#define false 0
```

Les mots `bool`, `true` et `false` ne sont donc que des macros du préprocesseur (on y revient plus bas) : `true` est remplacé par `1` avant même la compilation.

La particularité de `_Bool` tient dans sa conversion. Toute valeur non nulle qu'on lui affecte devient `1`, si bien que `bool b = 42;` donne `b == 1`. Un `int`, en revanche, garde sa valeur. C'est la source d'un piège classique :

```c
int x = 2;

if (x) { ... }          // vrai : x est non nul
if (x == true) { ... }  // faux : 2 n'est pas égal à 1
```

On n'écrit donc jamais `if (x == true)` ni `if (x == false)`, mais `if (x)` et `if (!x)`. C'est plus court et c'est toujours correct, quel que soit le type de `x`. Pour la même raison, une variable booléenne se nomme de façon à se lire naturellement dans une condition : `if (ready)`, `if (is_prime)`, `if (!found)`.

L'exemple [bool.c](bool.c) montre ces différents cas et affiche :

```text
true vaut 1, false vaut 0
Un bool occupe 1 octet
bool b = 42 donne 1
if (x)         : x est vrai
if (x == true) : faux, car 2 != 1
Prêt !
```

## Chaînes de caractères avec `<string.h>`

Nous avons vu en semaine 10 qu'une chaîne est une suite de caractères terminée par la sentinelle `'\0'`. Toutes les fonctions de `<string.h>` reposent sur cette convention : elles avancent caractère par caractère jusqu'à rencontrer la sentinelle. Si elle manque, elles continuent à lire (ou pire, à écrire) dans la mémoire qui suit, sans aucune vérification.

| Fonction | Rôle |
| --- | --- |
| `strlen(s)` | longueur de `s`, sans compter le `'\0'` |
| `strcmp(a, b)` | compare `a` et `b` |
| `strncmp(a, b, n)` | compare au plus les `n` premiers caractères |
| `strcpy(dst, src)` | copie `src` dans `dst` |
| `strncpy(dst, src, n)` | copie au plus `n` caractères |
| `strcat(dst, src)` | ajoute `src` à la fin de `dst` |
| `strchr(s, c)` | cherche la première occurrence du caractère `c` |
| `strrchr(s, c)` | cherche la dernière occurrence du caractère `c` |
| `strstr(s, sub)` | cherche la première occurrence de la sous-chaîne `sub` |
| `strtok(s, delim)` | découpe `s` en morceaux séparés par l'un des caractères de `delim` |

Tous les exemples de cette section se trouvent dans [string.c](string.c).

### Longueur : `strlen`

`strlen` compte les caractères jusqu'à la sentinelle, sans la compter. Il ne faut pas la confondre avec `sizeof`, qui donne la taille du tableau, c'est-à-dire la place réservée en mémoire :

```c
char s[32] = "bonjour";

strlen(s);  // 7  : le nombre de caractères avant '\0'
sizeof(s);  // 32 : la taille du tableau
```

Comme `strlen` doit parcourir toute la chaîne, son coût est proportionnel à la longueur de celle-ci. On évite donc de l'appeler à chaque tour de boucle, comme dans `for (int i = 0; i < strlen(s); i++)` : il vaut mieux mémoriser la longueur une fois pour toutes, ou s'arrêter sur `s[i] != '\0'`.

### Comparaison : `strcmp` et `strncmp`

On ne compare pas deux chaînes avec `==`. Une chaîne étant désignée par l'adresse de son premier caractère, `a == b` compare deux adresses et non deux contenus : deux chaînes identiques rangées à des endroits différents seraient jugées différentes. Le compilateur signale d'ailleurs cette erreur par un avertissement.

`strcmp(a, b)` compare les chaînes caractère par caractère, selon leur code ASCII, et s'arrête à la première différence. Elle retourne :

| Résultat | Signification |
| --- | --- |
| négatif | `a` vient avant `b` |
| zéro | `a` et `b` sont identiques |
| positif | `a` vient après `b` |

```c
char a[] = "bonjour";
char b[] = "hello";

strcmp(a, b);  // -6 : 'b' (98) vient avant 'h' (104)
strcmp(b, a);  //  6
strcmp(a, a);  //  0

if (strcmp(a, "bonjour") == 0)
    printf("a vaut bien \"bonjour\"\n");
```

La norme garantit uniquement le signe du résultat. Ici la bibliothèque renvoie la différence des deux caractères (`'b' - 'h' = -6`), mais une autre pourrait renvoyer `-1`. On teste donc toujours `< 0`, `== 0` ou `> 0`, jamais `== -1`.

Attention également au sens du test : `strcmp` renvoie `0` lorsque les chaînes sont égales, donc `if (strcmp(a, b))` signifie « si elles sont différentes ».

Puisque la comparaison suit la table ASCII, les majuscules (65 à 90) viennent toutes avant les minuscules (97 à 122) : `"Zorro"` est « plus petit » que `"abricot"`.

`strncmp` limite la comparaison aux `n` premiers caractères, ce qui permet par exemple de tester un préfixe :

```c
if (strncmp("hel", b, 3) == 0)
    printf("\"%s\" commence par \"hel\"\n", b);
```

### Copie : `strcpy` et `strncpy`

On ne peut pas non plus affecter une chaîne à un tableau avec `=` après sa déclaration : `dst = "abcd";` est refusé par le compilateur. Il faut copier les caractères un à un, ce que fait `strcpy`, sentinelle comprise :

```c
const char *src = "abcd";
char dst[32];
strcpy(dst, src);
```

`strcpy` ne connaît pas la taille de `dst`. Si la source est plus longue que la destination, elle écrit au-delà du tableau et écrase ce qui s'y trouve. C'est l'un des bugs les plus fréquents (et les plus dangereux) en C : c'est à vous de garantir que la destination est assez grande.

`strncpy` semble résoudre ce problème en limitant la copie à `n` caractères, mais son comportement est déroutant. Si la source contient au moins `n` caractères, elle en copie exactement `n` et n'ajoute pas de `'\0'`. Si elle est plus courte, elle copie la sentinelle puis remplit le reste de la destination avec des `'\0'`.

L'exemple [strncpy.c](strncpy.c) affiche le contenu du tableau octet par octet pour le rendre visible. Avec `strncpy(a, "chocolat", 3)` sur un tableau rempli de `x`, seuls les trois premiers octets changent, et la chaîne affichée continue donc jusqu'au `'\0'` qui terminait les `x` :

```text
63 68 6f 78 78 78 78 78 78 78 78 78 78 78 78 00
choxxxxxxxxxxxx
```

Avec un `n` plus grand que la source, en revanche, tout le reste est mis à zéro :

```text
63 68 6f 63 6f 6c 61 74 00 00 00 00 00 00 00 00
chocolat
```

La bonne pratique consiste donc à copier au plus `taille - 1` caractères, puis à poser soi-même la sentinelle dans la dernière case :

```c
char c[4];
strncpy(c, src, sizeof(c) - 1);
c[sizeof(c) - 1] = '\0';   // c contient "cho"
```

### Concaténation : `strcat`

`strcat(dst, src)` cherche la fin de `dst`, puis y recopie `src`. Comme pour `strcpy`, la destination doit avoir la place de contenir les deux chaînes et la sentinelle :

```c
char greeting[64] = "bonjour ";
strcat(greeting, "ça va ?");    // "bonjour ça va ?"
```

En revanche, le code suivant déborde :

```c
char too_small[] = "bonjour ";  // tableau de 9 octets exactement
strcat(too_small, "ça va ?");   // écrit au-delà du tableau
```

Le tableau `too_small` a été dimensionné par le compilateur pour contenir tout juste `"bonjour "`. Il n'y a aucune place pour la suite, et le résultat est un comportement indéfini : le programme peut planter, ou pire, sembler fonctionner en ayant corrompu d'autres variables.

### Recherche : `strchr`, `strrchr` et `strstr`

Ces trois fonctions ne retournent pas une position mais un pointeur vers l'endroit trouvé dans la chaîne, ou `NULL` si la recherche échoue. Il faut donc toujours tester le résultat avant de l'utiliser.

`strchr` cherche la première occurrence d'un caractère et `strrchr` la dernière. Cette dernière est pratique pour extraire l'extension d'un nom de fichier :

```c
char path[] = "/home/alice/notes.txt";
char *dot = strrchr(path, '.');
if (dot != NULL)
    printf("Extension : %s\n", dot + 1);   // "txt"
```

`strstr` cherche une sous-chaîne. Son prototype est le suivant :

```c
char *strstr(const char *haystack, const char *needle);
```

Les noms des paramètres viennent de l'expression anglaise « chercher une aiguille dans une botte de foin » : `haystack` (la botte de foin) est la chaîne dans laquelle on cherche, et `needle` (l'aiguille) est la sous-chaîne recherchée.

```c
char haystack[] = "les biscuits sont trop cuits";
char *p = strstr(haystack, "trop");

if (p != NULL) {
    printf("Trouvé : \"%s\"\n", p);            // "trop cuits"
    printf("Position : %td\n", p - haystack);  // 18
}
```

Comme `p` pointe à l'intérieur de `haystack`, l'afficher avec `%s` donne la fin de la chaîne à partir de l'endroit trouvé. La différence de deux pointeurs `p - haystack` donne quant à elle la position, sous la forme d'un entier de type `ptrdiff_t` qu'on affiche avec `%td`.

### Fonctions sur la mémoire : `memset` et `memcpy`

`<string.h>` contient aussi des fonctions qui travaillent sur des octets bruts, sans se soucier d'une sentinelle. On leur donne donc toujours le nombre d'octets à traiter :

```c
int t[100];
int u[100];

memset(t, 0, sizeof(t));    // met tous les octets de t à zéro
memcpy(u, t, sizeof(t));    // copie les octets de t dans u
```

Attention, `memset` remplit des octets et non des éléments : `memset(t, 1, sizeof(t))` ne met pas chaque entier à 1, mais chacun de ses quatre octets à `0x01`, ce qui donne `0x01010101`, soit 16843009. On l'utilise donc presque uniquement pour mettre une zone à zéro.

## Préprocesseur

Un fichier C contient en réalité deux langages. Le premier est le C lui-même, le second est celui du préprocesseur, reconnaissable aux lignes qui commencent par `#`. Le préprocesseur est un outil de traitement de texte : il lit le fichier source avant le compilateur, exécute ses directives et produit un nouveau texte, qui est le seul que le compilateur verra. Il ne connaît ni les types, ni les variables, ni les fonctions.

Vous avez l'habitude de compiler avec une seule commande :

```bash
gcc -o prog prog.c
```

En réalité, `gcc` enchaîne quatre étapes, qu'on peut aussi lancer séparément :

```bash
gcc -E prog.c -o prog.i   # préprocesseur : produit du C sans aucune directive
gcc -S prog.i -o prog.s   # compilation : traduit le C en assembleur
gcc -c prog.s -o prog.o   # assemblage : produit le code machine (fichier objet)
gcc prog.o -o prog        # édition de liens : assemble les objets en exécutable
```

La première étape est la plus utile à connaître, car elle permet de voir ce que le compilateur reçoit réellement. L'option `-P` supprime les indications de lignes que le préprocesseur ajoute, ce qui rend la sortie plus lisible :

```bash
gcc -E -P preproc.c
```

L'exemple [preproc.c](preproc.c) rassemble les directives présentées ci-dessous. La sortie de `gcc -E` est longue, car `<stdio.h>` y est entièrement recopié, mais la fonction `main` se trouve à la fin et on y constate que toutes les macros ont disparu, remplacées par leur valeur :

```c
int main() {
printf("Ce message vient de greetings.txt\n");
    printf("%s\n", "salut les amis");
    int t[10];
    printf("t contient %zu octets\n", sizeof(t));
    printf("SQUARE_BAD(1 + 2) = %d\n", 1 + 2 * 1 + 2);
    printf("SQUARE(1 + 2)     = %d\n", ((1 + 2) * (1 + 2)));
    printf("Bonjour !\n");
    printf("Fichier %s, ligne %d, compilé le %s\n", "preproc.c", 48, "Dec  7 2026");
}
```

### `#include`

La directive `#include` remplace la ligne par le contenu complet du fichier indiqué. C'est un simple copier-coller, qui fonctionne avec n'importe quel fichier texte et à n'importe quel endroit. Pour le montrer, [preproc.c](preproc.c) inclut le fichier [greetings.txt](greetings.txt) au milieu de la fonction `main`. Ce fichier ne contient qu'une ligne de C, qui se retrouve telle quelle dans le code compilé. Bien entendu, on ne procède jamais ainsi en pratique : on n'inclut que des fichiers d'en-tête (`.h`), en début de fichier.

Il existe deux syntaxes, qui ne diffèrent que par l'endroit où le fichier est cherché. Avec les chevrons, `#include <stdio.h>` cherche dans les répertoires du système, là où se trouvent les en-têtes de la bibliothèque standard. Avec les guillemets, `#include "greetings.txt"` cherche d'abord dans le répertoire du fichier source, puis dans ceux du système. On réserve donc les guillemets à ses propres fichiers.

### `#define`

La directive `#define` définit une macro, c'est-à-dire un nom que le préprocesseur remplacera par un texte partout où il apparaît ensuite. La forme la plus simple sert à nommer une constante :

```c
#define SIZE 10
#define GREETING "salut les amis"

int t[SIZE];   // devient int t[10];
```

Par convention, les noms de macros s'écrivent en majuscules, ce qui permet de les distinguer immédiatement des variables. Remarquez aussi qu'il n'y a ni `=` ni `;` : tout ce qui suit le nom, jusqu'à la fin de la ligne, fait partie du texte de remplacement. Un `;` ajouté par erreur serait recopié partout où la macro est utilisée.

Une macro peut aussi prendre des paramètres. Le préprocesseur remplace alors chaque paramètre par le texte de l'argument, sans rien calculer :

```c
#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))
```

C'est là que se cache le piège principal. `SQUARE_BAD(1 + 2)` devient `1 + 2 * 1 + 2` et, à cause de la priorité de la multiplication, vaut 5 et non 9. Il faut donc entourer de parenthèses chaque paramètre, ainsi que l'expression complète, comme dans `SQUARE`. Même ainsi, une macro reste du texte : `SQUARE(i++)` devient `((i++) * (i++))` et incrémente `i` deux fois. Lorsqu'un calcul devient plus élaboré, une fonction est préférable, car ses arguments sont évalués une seule fois et le compilateur vérifie leurs types.

On peut enfin définir une macro au moment de la compilation, sans modifier le fichier source, grâce à l'option `-D` :

```bash
gcc -DLANGUAGE=EN preproc.c
```

### `#if`, `#elif`, `#else` et `#endif`

Ces directives permettent de compiler une partie du code seulement si une condition est vraie. La condition est évaluée par le préprocesseur, donc avant la compilation : elle ne peut porter que sur des constantes et des macros, jamais sur des variables du programme. Le code écarté n'est pas simplement sauté à l'exécution, il est absent de l'exécutable.

```c
#define EN 1
#define FR 2
#define LANGUAGE FR

#if LANGUAGE == FR
    printf("Bonjour !\n");
#elif LANGUAGE == EN
    printf("Hello!\n");
#else
#error "Langue inconnue"
#endif
```

La directive `#error` arrête la compilation avec le message indiqué. Elle sert ici à signaler une configuration invalide dès la compilation, plutôt que de produire un programme incorrect.

Un usage très courant est `#if 0`, qui désactive un bloc de code entier, même s'il contient déjà des commentaires `/* */` (qu'on ne peut pas imbriquer). Le bloc doit néanmoins rester lisible par le préprocesseur : une apostrophe isolée, comme dans un texte en français, provoque un avertissement `missing terminating ' character`, car il la prend pour le début d'un caractère.

### `#ifdef`, `#ifndef` et `#undef`

`#ifdef NOM` est vrai si la macro `NOM` est définie, quelle que soit sa valeur, et `#ifndef NOM` est vrai si elle ne l'est pas. On peut aussi écrire `#if defined(NOM)` et `#if !defined(NOM)`, ce qui permet de combiner plusieurs conditions avec `&&` et `||`.

Dans [preproc.c](preproc.c), `#ifndef` permet de donner une valeur par défaut à `LANGUAGE`, tout en laissant la possibilité de la choisir avec `-D` :

```c
#ifndef LANGUAGE
#define LANGUAGE FR
#endif
```

`#undef NOM` supprime la définition d'une macro. On s'en sert surtout pour la redéfinir, car redéfinir une macro avec une valeur différente sans l'avoir supprimée produit un avertissement :

```c
#define PI 3.14159
#undef PI
#define PI 3.14
```

Vous rencontrerez enfin `#ifndef` dans tous les fichiers d'en-tête, sous la forme d'une garde d'inclusion. Elle garantit que le contenu du fichier n'est recopié qu'une seule fois, même s'il est inclus plusieurs fois, directement ou par l'intermédiaire d'autres en-têtes :

```c
// geometry.h
#ifndef GEOMETRY_H
#define GEOMETRY_H

double area(double width, double height);

#endif
```

À la première inclusion, `GEOMETRY_H` n'est pas définie : le contenu est recopié et la macro est définie au passage. Aux inclusions suivantes, la condition est fausse et le fichier est ignoré.

### Macros prédéfinies

Le préprocesseur fournit quelques macros dont la valeur dépend du contexte. Elles sont surtout utiles pour afficher des messages de diagnostic :

| Macro | Valeur |
| --- | --- |
| `__FILE__` | nom du fichier source |
| `__LINE__` | numéro de la ligne courante |
| `__DATE__` | date de la compilation |
| `__TIME__` | heure de la compilation |

C'est ainsi que fonctionne `assert`, vue en semaine 10 : c'est une macro qui utilise `__FILE__` et `__LINE__` pour indiquer précisément quelle ligne a échoué.
