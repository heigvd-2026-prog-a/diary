#include <string.h>
#include <stdio.h>


int main() {
    char a[] = "chocolat";
    char b[64] = "xxxxxxxxxxxxxxxxxxx";

    //strcpy(b, a);
    strncpy(b, a, 3);

    for (int i = 0; i < 20; i++) 
        printf("%2hhx ", b[i]);

    puts("");
    printf("%s\n", b);
}