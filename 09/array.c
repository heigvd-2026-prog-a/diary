/**
 * Parcourir un tableau, dans main puis dans une fonction.
 *
 * $ ./array
 * 0: 12
 * 1: 24
 * 2: 56
 * 3: 78
 * 4: 108
 * 12 24 56 78 108
 */
#include <stdio.h>

// La fonction ne reçoit que l'adresse du premier élément :
// elle ne connaît pas la taille du tableau, il faut la lui donner.
void print_array(const int values[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");
}

int main(void) {
    int data[] = {12, 24, 56, 78, 108};
    int n = sizeof(data) / sizeof(data[0]);   // 20 / 4 = 5 éléments

    for (int i = 0; i < n; i++) {
        printf("%d: %d\n", i, data[i]);
    }

    print_array(data, n);
    return 0;
}
