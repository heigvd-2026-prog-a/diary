#include <string.h>
#include <stdio.h>

int main(int argc, char * argv[]) {
    char a[] = "salut";
    char b[64];

    strncpy(b, a, 3);

    printf("%s\n", a);
    printf("%s\n", b);
}
