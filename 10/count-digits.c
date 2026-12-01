#include <stdio.h>
#include <ctype.h>


int main() {
    char s[] = "1 chien bleu aime manger 3 biscuits violets et 5 poissons";

    int counter = 0;
    for (int i = 0; s[i] != '\0'; i++) { 
        if (isdigit(s[i])) counter += 1;
    }

    counter = 0;
    char *p = s;
    while(*p != '\0') if (isdigit(*(p++))) counter += 1;
}

