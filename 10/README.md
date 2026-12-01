# Semaine 10/16

## Tableau multidimensionnels 

```c

int n[] = {1,2,3,4};
short s[] = {1,2,3,4};
double d[] = {1.23, 2.44, 3.141592};
char c[] = { 0x30, '4', 48 }; 

char u[][3] = { {1,2,3}, {4,5,6}, {7,8,9} };
assert(u[1][2] == 6);

"salut" == (char[]){'s', 'a', 'l', 'u', 't', '\0'}

```

## Exercice 1

Écrire un programme qui déclare un tableau de 5x5 entiers et qui stocke la table de 
multiplication. On stock et on affiche la table. 

## Exercice 2

Soit un tableau à deux dimensions de NxN éléments (utilisez `#define N 5` par exemple pour 5 éléments), écrire la fonction `is_magic` qui retourne vrai si le tableau est un carré magique. 

(voir la définition de carré magique sur Wikipedia)

Compléter ensuite le programme avec un `main` pour tester votre fonction. 
