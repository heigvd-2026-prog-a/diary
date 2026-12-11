# Semaine 11/16

- [x] Tableaux multidimensionnels
- [x] Exercice 1 : table de multiplication
- [x] Exercice 2 : carré magique
- [x] Exercice 3 : crible d'Eratosthène

## Tableaux multidimensionnels

### Rappel : un tableau, c'est une suite de cases identiques

Un tableau est une suite de données rangées les unes après les autres en mémoire, et **tous ses éléments ont exactement la même taille**. Un tableau d'`int` est donc une succession de paquets de 4 octets.

```text
int t[4] = {10, 20, 30, 40};

adresse :  t+0    t+1    t+2    t+3
         ┌──────┬──────┬──────┬──────┐
         │  10  │  20  │  30  │  40  │
         └──────┴──────┴──────┴──────┘
octets :  0..3   4..7   8..11  12..15
```

C'est cette régularité qui rend l'accès rapide : pour lire `t[i]`, le processeur n'a rien à chercher, il **calcule** l'adresse :

$$\text{adresse de } t[i] = \text{adresse de } t + i \cdot \texttt{sizeof(int)}$$

Lire `t[8]` revient donc à avancer de $8 \cdot 4 = 32$ octets depuis le début du tableau.

### Un tableau de tableaux

Et si chaque élément d'un tableau était lui-même un tableau ? C'est exactement ce qu'est un tableau à deux dimensions en C. Une matrice 3×3 s'écrit avec une liste d'initialisation imbriquée :

```c
char u[][3] = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9} };
//     ↑  ↑
//     │  └── chaque ligne contient 3 éléments
//     └───── nombre de lignes : déduit de l'initialisation (ici 3)

assert(u[1][2] == 6);   // ligne 1, colonne 2 (on compte à partir de 0)
```

Il faut lire `u[1][2]` de gauche à droite : `u[1]` est **la deuxième ligne** (un tableau de 3 `char`), puis `[2]` prend **le troisième élément** de cette ligne.

```text
             colonne 0  colonne 1  colonne 2
            ┌─────────┬──────────┬──────────┐
  ligne 0   │    1    │    2     │    3     │   ← u[0]
            ├─────────┼──────────┼──────────┤
  ligne 1   │    4    │    5     │   (6)    │   ← u[1]     u[1][2] == 6
            ├─────────┼──────────┼──────────┤
  ligne 2   │    7    │    8     │    9     │   ← u[2]
            └─────────┴──────────┴──────────┘
```

Deux règles à retenir :

1. **Seule la première dimension peut être omise** dans la déclaration. Le compilateur doit connaître la taille d'une ligne (ici 3) pour savoir de combien avancer quand on passe d'une ligne à la suivante. Le nombre de lignes, lui, peut être déduit de l'initialisation. `char u[][3]` est valide, `char u[3][]` ne l'est pas.
2. **Toutes les lignes ont la même taille.** Une ligne est un élément du tableau `u`, et tous les éléments d'un tableau ont la même taille. Il n'est pas possible d'avoir une première ligne de 3 éléments et une deuxième de 5.

### Comment la matrice est rangée en mémoire

La mémoire n'a qu'une seule dimension : c'est une longue suite d'octets. Le dessin en grille ci-dessus n'existe que dans notre tête. En réalité, le C range les lignes **les unes à la suite des autres** (on dit *row-major order*) :

```text
┌───────── u[0] ────────┬───────── u[1] ────────┬───────── u[2] ────────┐
│   1   │   2   │   3   │   4   │   5   │   6   │   7   │   8   │   9   │
└───────┴───────┴───────┴───────┴───────┴───────┴───────┴───────┴───────┘
    0       1       2       3       4       5       6       7       8
```

Pour une matrice de `C` colonnes, l'élément `u[ligne][colonne]` se trouve donc à la position :

$$\text{position} = \text{ligne} \cdot C + \text{colonne}$$

Par exemple `u[2][1]` est en position $2 \cdot 3 + 1 = 7$, et vaut bien 8.

### Calculer l'adresse soi-même

Pour bien comprendre ce que fait le compilateur, refaisons le calcul à la main. Prenons cette fois une matrice d'entiers 32 bits (4 octets par élément) et cherchons le **deuxième élément de la troisième ligne**, c'est-à-dire `u[2][1]`, qui vaut 8 :

```c
int u[][3] = { {1, 2, 3}, {4, 5, 6}, {7, 8, 9} };
```

#### Étape 1 : avec un pointeur sur des octets

On transforme l'adresse du tableau en une adresse « brute » qui avance d'un octet à la fois :

```c
char *p = (char *)u;   // p pointe sur le premier octet de la matrice

//                 ligne   colonnes  taille   colonne  taille
//                   │        │      d'un int    │     d'un int
//                   ▼        ▼        ▼         ▼        ▼
int *e = (int *)(p + 2   *    3   *    4    +    1   *    4);
assert(*e == 8);
```

- `2 * 3 * 4` : on saute 2 lignes complètes, de 3 entiers chacune, de 4 octets chacun, soit 24 octets ;
- `1 * 4` : on avance encore d'une colonne, soit 4 octets ;
- au total on est à l'octet 28, là où commence le 8.

Le cast `(int *)` à la fin est important : on a calculé l'adresse avec un `char *`, mais on veut lire un `int` complet (4 octets) et pas un seul octet.

#### Étape 2 : avec un pointeur sur des entiers

En C, **l'arithmétique des pointeurs tient compte de la taille du type pointé**. Ajouter 1 à un pointeur ne l'avance pas d'un octet, mais d'un élément :

| Expression | Avance de |
|------------|-----------|
| `(char *)p + 1` | 1 octet |
| `(int *)p + 1` | 4 octets (`sizeof(int)`) |
| `(double *)p + 1` | 8 octets (`sizeof(double)`) |

Avec un `int *`, la taille de l'entier disparaît donc du calcul. On retrouve exactement la formule `ligne * C + colonne` :

```c
int *p = (int *)u;

assert(*(p + 2 * 3 + 1) == 8);   // position 7
```

#### Étape 3 : en laissant le compilateur faire

`u` n'est pas un simple pointeur sur `int` : c'est un tableau de lignes. Dans une expression, `u` devient un pointeur **sur une ligne entière** (de type `int (*)[3]`, c'est-à-dire « pointeur sur un tableau de 3 `int` »). Ajouter 1 à `u` fait donc sauter une ligne complète, soit 12 octets.

```c
assert(*(*(u + 2) + 1) == 8);
//        └──┬──┘
//      u + 2      : adresse de la ligne 2         (saute 2 × 12 octets)
//    *(u + 2)     : la ligne 2 elle-même, vue comme un int *
//    *(u + 2) + 1 : adresse de la colonne 1 de cette ligne (saute 4 octets)
//  *(...)         : la valeur qui s'y trouve, 8
```

#### Étape 4 : la notation habituelle

Comme `a[i]` est par définition équivalent à `*(a + i)`, l'expression précédente s'écrit beaucoup plus simplement :

```c
assert(u[2][1] == 8);
```

Les quatre écritures font **exactement le même calcul**. La notation `u[2][1]` est simplement la plus lisible : c'est elle qu'on utilise en pratique.

### Passer une matrice à une fonction

Pour la même raison que la règle 1, une fonction qui reçoit une matrice doit connaître le nombre de colonnes. On l'indique dans le paramètre, le plus souvent avec une constante :

```c
#define N 3

void print_matrix(int m[][N], int rows) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < N; j++)
            printf("%3d ", m[i][j]);
        printf("\n");
    }
}
```

Comme pour un tableau simple, la matrice n'est pas copiée : la fonction reçoit l'adresse de la première ligne et travaille directement sur les données d'origine.

### Parcourir une matrice

Le parcours classique utilise deux boucles imbriquées : la boucle extérieure choisit la ligne, la boucle intérieure parcourt les colonnes de cette ligne.

```c
for (int i = 0; i < ROWS; i++)        // pour chaque ligne
    for (int j = 0; j < COLS; j++)    //   pour chaque colonne
        m[i][j] = 0;
```

Ce sens de parcours suit l'ordre des éléments en mémoire : on lit les cases les unes à la suite des autres.

## Exercice 1 : table de multiplication

Écrire un programme qui déclare un tableau de 5×5 entiers, y **stocke** la table de multiplication, puis l'**affiche**.

Sortie attendue :

```text
  1   2   3   4   5
  2   4   6   8  10
  3   6   9  12  15
  4   8  12  16  20
  5  10  15  20  25
```

Indices :

- Séparez bien les deux étapes : une première double boucle remplit le tableau, une seconde l'affiche.
- Attention au décalage : la case `[0][0]` contient $1 \times 1$, donc la case `[i][j]` contient $(i+1) \times (j+1)$.
- `printf("%3d ", ...)` aligne les nombres sur 3 caractères.

## Exercice 2 : carré magique

Un **carré magique** d'ordre $N$ est une grille $N \times N$ remplie avec les nombres de 1 à $N^2$, telle que la somme de chaque ligne, de chaque colonne et des deux diagonales soit la même. Cette somme, la *constante magique*, vaut :

$$S = \frac{N(N^2 + 1)}{2}$$

Par exemple, pour $N = 3$, $S = 15$ :

```text
  2  7  6    → 15
  9  5  1    → 15
  4  3  8    → 15
  ↓  ↓  ↓
 15 15 15    diagonales : 2+5+8 = 15 et 6+5+4 = 15
```

Écrire la fonction `is_magic` qui reçoit une matrice $N \times N$ (utilisez `#define N 3` par exemple) et qui retourne `true` si c'est un carré magique, `false` sinon :

```c
#include <stdbool.h>

bool is_magic(int m[N][N]);
```

Compléter ensuite le programme avec un `main` qui teste la fonction sur au moins un carré magique et un carré qui ne l'est pas.

Démarche conseillée :

1. Calculer la constante magique $S$.
2. Pour chaque ligne, calculer la somme et la comparer à $S$. Dès qu'une somme est différente, on peut retourner `false` immédiatement.
3. Faire de même pour chaque colonne. Astuce : dans la même boucle, `m[i][j]` parcourt la ligne `i` alors que `m[j][i]` parcourt la colonne `i`.
4. Vérifier les deux diagonales : `m[k][k]` pour la diagonale principale, et `m[k][N - 1 - k]` pour l'autre.
5. Si aucun test n'a échoué, retourner `true`.

Pour aller plus loin : vérifiez aussi que chaque nombre de 1 à $N^2$ apparaît exactement une fois.

## Exercice 3 : crible d'Eratosthène

Le **crible d'Eratosthène** est un algorithme pour trouver tous les nombres premiers inférieurs ou égaux à un entier $N$. Il fonctionne ainsi :

1. On crée un tableau de booléens `is_prime[0..N]` initialisé à `true`, sauf pour les indices 0 et 1 qui sont `false`.
2. On parcourt les entiers `p` de 2 à $\sqrt{N}$ :
   - Si `is_prime[p]` est `true`, alors `p` est premier. On marque tous ses multiples comme non premiers : pour chaque entier `k` tel que $p^2 \leq k \leq N$, on met `is_prime[k] = false`.
   - Si `is_prime[p]` est `false`, on passe à l'entier suivant.
3. Les entiers restants dans le tableau `is_prime` sont des nombres premiers.
4. On peut ensuite afficher tous les indices `i` tels que `is_prime[i]` est `true`.

La solution est disponible dans [crible.c](crible.c).
