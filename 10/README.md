# Semaine 10/16

- [x] Chaînes de caractères
- [x] Tableaux
- [x] Vendredi : labo test de rattrapage

## Chaînes de caractères

Une chaîne de caractères est une succession de caractères rangés les uns après les autres en mémoire. Chaque caractère occupe un octet (8 bits) et il est généralement encodé avec la table ASCII : `'a'` vaut 97, `'b'` vaut 98 et le caractère `'0'` vaut 48 (0x30).

Rien dans la mémoire n'indique où la chaîne s'arrête. Le C ajoute donc après le dernier caractère une valeur spéciale, le caractère nul `'\0'` (qui vaut 0), appelé sentinelle. Toute fonction qui parcourt une chaîne avance caractère par caractère jusqu'à rencontrer cette sentinelle.

```text
char *s = "ab";

           s     s+1   s+2
        ┌─────┬─────┬─────┐
        │ 'a' │ 'b' │'\0' │
        │  97 │  98 │   0 │
        └─────┴─────┴─────┘
```

Une chaîne se désigne par l'adresse de son premier caractère, c'est-à-dire par un pointeur sur `char` :

```c
char *s = "toto";
```

Il ne faut pas confondre ces quatre notations :

| Notation | Valeur | Ce que c'est |
|----------|--------|--------------|
| `'0'` | 0x30 | le caractère « zéro », celui qu'on tape au clavier |
| `'\0'` | 0x00 | la sentinelle de fin de chaîne |
| `0` | 0x00 | l'entier zéro |
| `NULL` | 0x00 | le pointeur nul, qui ne pointe sur rien |

Les trois dernières valent toutes zéro, mais on les emploie dans des contextes différents. L'exemple [null.c](null.c) réécrit `puts` et montre que la sentinelle arrête vraiment la lecture : la chaîne `"Je vais te révéler un secret\0La terre est ronde"` n'affiche que sa première moitié.

### La notation tableau

Pour lire le caractère en position `b` d'une chaîne `a`, on écrit `a[b]`. Ce n'est qu'une autre écriture de `*(a + b)` : on part de l'adresse `a`, on avance de `b` cases et on lit la valeur qui s'y trouve.

```c
a[b]       // est strictement équivalent à
*(a + b)
```

Les positions commencent à 0, donc `s[0]` est le premier caractère :

```c
char *s = "salut";
putchar(s[3]);   // affiche u
```

Comme l'addition est commutative, `3[s]` est également valide et donne le même résultat. Personne ne l'écrit ainsi, mais cela montre bien que les crochets ne sont qu'une addition déguisée.

### Modifiable ou pas ?

```c
char s[] = "salut";   // (a) tableau de 6 caractères, modifiable
char *p  = "salut";   // (b) pointeur vers une chaîne littérale, non modifiable
```

Dans le cas (a), le compilateur réserve un tableau de 6 caractères qui appartient au programme et y copie le texte. On peut donc en changer le contenu, par exemple avec `s[0] = 'S';`.

Dans le cas (b), `p` pointe directement sur la chaîne littérale, qui est rangée dans une zone de mémoire en lecture seule. L'instruction `p[0] = 'S';` compile, mais son comportement est indéfini et, en pratique, le programme s'arrête avec une erreur de segmentation (*segmentation fault*). Pour que le compilateur détecte l'erreur, on écrit plutôt `const char *p = "salut";` : toute tentative de modification est alors refusée à la compilation.

L'exemple [fun.c](fun.c) a besoin d'une chaîne modifiable, puisqu'il augmente chaque chiffre de 1 : `"Maman, j'ai 5 ans"` devient `"Maman, j'ai 6 ans"`. C'est pourquoi la chaîne y est déclarée avec `char s[]`. On y voit aussi la différence entre deux écritures proches : `(*s)++` augmente le caractère pointé, alors que `s++` avance le pointeur sur le caractère suivant.

### Pointer au milieu d'une chaîne

Puisqu'une chaîne n'est que l'adresse de son premier caractère, l'adresse de n'importe quel caractère est elle aussi une chaîne : celle qui commence à cet endroit et se termine à la sentinelle.

```c
char s[] = "abcdefghijklmnopqrstuvwxyz";
char *q = &s[3];   // ou, de manière équivalente, s + 3
puts(q);           // defghijklmnopqrstuvwxyz
```

Attention, `s[3]` est le caractère `'d'` lui-même, tandis que `&s[3]` est son adresse. Écrire `char *q = s[3];` est donc une erreur.

### La bibliothèque `<string.h>`

La fonction `strlen` renvoie la longueur d'une chaîne, sentinelle non comprise. Son principe est simple : compter les caractères jusqu'à rencontrer `'\0'`. On pourrait l'écrire ainsi :

```c
size_t strlen(const char *s) {
    size_t count = 0;
    while (*s != '\0') {
        count++;
        s++;
    }
    return count;
}
```

Le type `size_t` est un entier non signé que le C utilise pour les tailles et les longueurs. Le mot-clé `const` promet que la fonction ne modifiera pas la chaîne qu'on lui donne. Ainsi `strlen("salut")` vaut 5, alors que la chaîne occupe 6 octets en mémoire.

### La bibliothèque `<ctype.h>`

Ces fonctions testent la nature d'un caractère. Elles renvoient une valeur non nulle (vrai) si le caractère appartient à la catégorie, et 0 (faux) sinon.

| Fonction | Vrai pour |
|----------|-----------|
| `isalpha(c)` | une lettre, de `A` à `Z` ou de `a` à `z` |
| `isdigit(c)` | un chiffre, de `0` à `9` |
| `isalnum(c)` | une lettre ou un chiffre |
| `ispunct(c)` | un signe de ponctuation : `. , ; ! ?` etc. |
| `isspace(c)` | un blanc : `' '`, `'\n'`, `'\t'`, `'\v'`, `'\f'`, `'\r'` |
| `isupper(c)`, `islower(c)` | une majuscule, une minuscule |

La même bibliothèque fournit `toupper(c)` et `tolower(c)`, qui convertissent une lettre en majuscule ou en minuscule.

## Tableaux

### Une suite de valeurs en mémoire

On l'a compris avec les chaînes : une succession de valeurs en mémoire peut être lue séquentiellement, chaque valeur étant repérée par sa position (son indice) par rapport à l'adresse de base. Une chaîne n'est en fait qu'un cas particulier, un tableau de caractères. Rien n'empêche de ranger de la même manière des entiers ou des nombres réels.

Ainsi, `char s[] = "salut";` est en réalité un tableau de 6 caractères : les cinq lettres et la sentinelle.

```text
indice    0     1     2     3     4     5
       ┌─────┬─────┬─────┬─────┬─────┬─────┐
s      │ 's' │ 'a' │ 'l' │ 'u' │ 't' │'\0' │
       └─────┴─────┴─────┴─────┴─────┴─────┘
```

### La liste d'initialisation

Initialiser un tableau avec une chaîne littérale est une facilité d'écriture (on parle de sucre syntaxique). Le compilateur comprend la déclaration précédente comme :

```c
char s[] = {'s', 'a', 'l', 'u', 't', '\0'};
```

Cette notation avec des accolades s'appelle une liste d'initialisation : les valeurs sont séparées par des virgules et rangées dans le tableau dans l'ordre où on les écrit. Ici ce sont des caractères, mais on peut y mettre n'importe quel type, pourvu que tous les éléments soient du même type :

```c
int i[] = {4, 8, 15, 16, 23, 42};
double temperatures[] = {36.5, 37.2, 38.9};
```

Une liste d'initialisation peut aussi s'écrire en dehors d'une déclaration, à condition de préciser son type entre parenthèses : `(int[]){1, 2, 3, 4}` est un tableau anonyme de quatre entiers. Une chaîne littérale comme `"salut"` est d'ailleurs un tableau anonyme de ce genre, qu'on peut se représenter comme `(const char[]){'s', 'a', 'l', 'u', 't', '\0'}`, c'est-à-dire un tableau de 6 caractères qu'on n'a pas le droit de modifier.

### L'opérateur `sizeof`

Le C dispose d'un mot-clé particulier, `sizeof`, qui donne la taille en octets d'un type ou d'une valeur. Malgré les parenthèses, ce n'est pas une fonction : c'est un opérateur du langage, et sa valeur est calculée par le compilateur au moment de la compilation.

```c
assert(sizeof(char) == 1);
assert(sizeof(42) == 4);                     // 42 est un int
assert(sizeof((int[]){1, 2, 3, 4}) == 16);   // 4 int de 4 octets
assert(sizeof("abcd") == 5);                 // 4 lettres et la sentinelle
```

La fonction `assert`, déclarée dans `<assert.h>`, vérifie qu'une condition est vraie et arrête le programme en indiquant la ligne fautive si ce n'est pas le cas. C'est un bon moyen de vérifier ce qu'on affirme. Tous ces exemples se trouvent dans [sizeof.c](sizeof.c).

Il faut noter que `sizeof("abcd")` vaut 5 alors que `strlen("abcd")` vaut 4 : `sizeof` compte la place occupée en mémoire, sentinelle comprise, tandis que `strlen` compte les caractères visibles.

La taille d'un `int` dépend de la machine. Elle vaut 4 octets sur les ordinateurs actuels, mais la norme ne garantit que `sizeof(char) == 1`. C'est pourquoi on écrit `sizeof(int)` dans un programme plutôt que la valeur 4.

### La taille d'un tableau

Lors de la compilation, le compilateur doit réserver l'espace mémoire nécessaire pour stocker tous les éléments du tableau. Il doit donc en connaître la taille. Le tableau `i` ci-dessus contient 6 éléments de type `int`, il occupe donc `6 * 4 = 24` octets.

Il y a deux manières de fixer la taille d'un tableau :

1. Elle est déduite de la liste d'initialisation, comme dans `int i[] = {4, 8, 15, 16, 23, 42};`.
2. Elle est écrite entre crochets, comme dans `int k[42];`.

```c
int k[42];
assert(sizeof(k) == 42 * sizeof(int));
```

Sans l'une ni l'autre, le compilateur ne peut rien réserver, et `int u[];` provoque une erreur de compilation.

On peut aussi combiner les deux. C'est alors la taille écrite entre crochets qui fait foi, et la liste peut contenir moins d'éléments que le tableau (jamais plus : le compilateur signale les éléments en trop).

```c
int m[10] = {1, 2, 3};   // 10 entiers : 1 2 3 0 0 0 0 0 0 0
```

Cette déclaration réserve un tableau de 10 entiers, dont les trois premiers reçoivent les valeurs de la liste.

### Les éléments non initialisés valent 0

Voici la règle à retenir : dès qu'un tableau possède une liste d'initialisation, les éléments présents dans la liste reçoivent ces valeurs et tous les autres sont mis à 0. On en tire une convention très courante pour initialiser un tableau entier à zéro :

```c
int n[10] = {0};   // le premier élément vaut 0, les autres sont mis à 0
```

**Sans liste d'initialisation, en revanche, un tableau déclaré dans une fonction n'est pas initialisé.** Après `int k[42];` dans `main`, les éléments contiennent des valeurs quelconques, ce qui traînait à cet endroit de la mémoire. Seules les variables globales sont mises à zéro automatiquement. En cas de doute, on écrit `= {0}`.

Le cas des chaînes demande aussi un peu d'attention. La déclaration `char s[5] = "salut";` est acceptée par le compilateur (les versions récentes de `gcc` affichent au mieux un avertissement avec `-Wextra`), mais le tableau n'a de place que pour les cinq lettres : la sentinelle n'est pas copiée et `s` n'est donc plus une chaîne valide. Il faut toujours prévoir une case de plus que le nombre de lettres, ou laisser le compilateur compter avec `char s[] = "salut";`.

### Parcourir un tableau

On parcourt un tableau avec une boucle `for` dont l'indice va de 0 jusqu'au nombre d'éléments moins un. Ce nombre d'éléments s'obtient en divisant la taille totale du tableau par la taille d'un élément :

```c
int data[] = {12, 24, 56, 78, 108};
int n = sizeof(data) / sizeof(data[0]);   // 20 / 4 = 5 éléments

for (int i = 0; i < n; i++) {
    printf("%d: %d\n", i, data[i]);
}
```

```console
$ ./array
0: 12
1: 24
2: 56
3: 78
4: 108
```

L'avantage de cette écriture est que `n` suit automatiquement le contenu de la liste : si on ajoute une valeur, il n'y a rien d'autre à modifier. Lorsque la taille est fixée à l'avance, on peut aussi la définir une fois pour toutes avec une constante, par exemple `#define N 10`, et écrire `int u[N];` puis `i < N` dans la boucle.

On range le résultat de la division dans une variable `int` plutôt que de l'écrire directement dans la condition de la boucle. En effet, `sizeof` renvoie un `size_t`, qui est non signé, et le comparer à l'entier signé `i` provoque un avertissement du compilateur avec l'option `-Wextra`.

Le C ne vérifie jamais les indices. Écrire `data[5]` ou `data[-1]` compile sans erreur, mais lit en dehors du tableau, et le résultat est imprévisible (comportement indéfini). C'est au programmeur de garantir que l'indice reste entre 0 et `n - 1`. L'erreur la plus classique consiste à écrire `i <= n` au lieu de `i < n` dans la condition de la boucle.

### Tableaux et fonctions

Lorsqu'on passe un tableau à une fonction, le C ne le copie pas : il transmet seulement l'adresse de son premier élément, exactement comme pour une chaîne. Les deux écritures suivantes sont donc équivalentes :

```c
void print_array(const int values[], int size);
void print_array(const int *values, int size);
```

La fonction ne reçoit qu'une adresse, elle ne connaît donc pas la taille du tableau. Utiliser `sizeof` à l'intérieur de la fonction est un piège : on obtient la taille d'un pointeur (8 octets), et non celle du tableau. Le compilateur le signale d'ailleurs par un avertissement, qu'il ne faut pas ignorer.

```c
void f(int values[]) {
    printf("%zu\n", sizeof(values));   // affiche 8, la taille d'une adresse
}
```

Pour une chaîne, ce n'est pas un problème, puisque la sentinelle indique la fin. Un tableau de nombres, en revanche, n'a pas de sentinelle. On transmet donc toujours sa taille dans un paramètre supplémentaire, comme dans [array.c](array.c) :

```c
void print_array(const int values[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");
}

int main(void) {
    int data[] = {12, 24, 56, 78, 108};
    print_array(data, sizeof(data) / sizeof(data[0]));
}
```

Le `const` indique que la fonction ne modifie pas le tableau. Sans lui, elle pourrait le faire, puisqu'elle travaille directement sur le tableau de l'appelant et non sur une copie.

### Exercice : calculer la moyenne

Écrire un programme qui lit des nombres réels sur l'entrée standard et affiche leur moyenne. La saisie se fait nombre après nombre et s'arrête dès qu'une valeur invalide est entrée.

1. On réserve un tableau de 100 éléments de type `double`.
2. On boucle sur l'entrée standard : tant que `scanf("%lf", ...)` retourne 1, on range la valeur lue dans le tableau.
3. On mémorise le nombre d'éléments placés dans le tableau.
4. On calcule la moyenne des valeurs, de préférence dans une fonction.
5. On affiche la moyenne.

Pour tester, on peut taper les nombres un par un et terminer par une lettre, ou signaler la fin de l'entrée avec Ctrl+D (Linux et macOS). On peut aussi envoyer directement les valeurs au programme :

```console
$ echo "12 15.5 18" | ./mean
Moyenne de 3 valeurs : 15.17
```

#### Une solution : [mean.c](mean.c)

```c
#define MAX_VALUES 100

double mean(const double values[], int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += values[i];
    }
    return sum / size;
}

int main(void) {
    double values[MAX_VALUES];
    int count = 0;

    while (count < MAX_VALUES && scanf("%lf", &values[count]) == 1) {
        count++;
    }

    if (count == 0) {
        fprintf(stderr, "Aucune valeur saisie.\n");
        return 1;
    }

    printf("Moyenne de %d valeurs : %.2f\n", count, mean(values, count));
    return 0;
}
```

La variable `count` joue deux rôles : c'est à la fois le nombre de valeurs lues et l'indice de la prochaine case libre. La fonction `mean` reçoit le tableau et ce nombre de valeurs, pour la raison vue plus haut.

L'ordre des deux conditions de la boucle compte. L'opérateur `&&` évalue d'abord la condition de gauche et ne regarde celle de droite que si la première est vraie. Si le tableau est plein, `scanf` n'est donc jamais appelé et on n'écrit pas dans la case `values[100]`, qui n'existe pas.

Une version plus courte comme `while (scanf("%lf", &values[k++]) == 1);` est tentante, mais fausse. L'incrément `k++` a lieu à chaque appel de `scanf`, y compris le dernier, celui qui échoue. À la sortie de la boucle, `k` vaut donc une unité de trop, et la moyenne tient compte d'une case qui n'a jamais été remplie. De plus, rien n'empêche cette version de déborder du tableau.

Si l'utilisateur n'entre aucune valeur, `count` vaut 0 et la division `sum / size` donnerait `0 / 0`, ce qui n'a pas de sens. Le programme signale donc l'erreur sur la sortie d'erreur et se termine avec le code 1.

Enfin, `scanf` a besoin de `%lf` pour lire un `double`, alors que `printf` affiche un `double` avec `%f`. Le format `%.2f` limite l'affichage à deux décimales.

## Exemple : la suite de Collatz

Le programme [collatz.c](collatz.c) affiche la suite de Collatz de chaque nombre passé en argument : un nombre pair est divisé par 2, un nombre impair est remplacé par `3n + 1`, et on s'arrête en atteignant 1.

```console
$ ./collatz 12
12 -> 6 -> 3 -> 10 -> 5 -> 16 -> 8 -> 4 -> 2 -> 1 (9 steps)
```

Il réunit plusieurs notions des semaines précédentes : le calcul du terme suivant avec l'opérateur ternaire, le découpage en petites fonctions, la lecture d'un nombre quelconque d'arguments avec `argc` et `argv`, leur conversion avec `sscanf`, et l'arrêt du programme avec `exit` (déclarée dans `<stdlib.h>`) lorsqu'un argument est invalide.
