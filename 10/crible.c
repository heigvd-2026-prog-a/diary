#include <stdio.h>
#include <math.h>

#define N 100
#define M (N - 1)

int main() {
    // Declare array 
    unsigned t[M] = {0};

    // Fill the array
    for (int i = 0; i < M; i++) t[i] = i + 2;

    // Sieve of Eratosthenes
    int k = sqrt(N);
    for (int start = 2; start < k; start++) 
        for (int i = start - 1; i < M; i++)
            if (t[i] % start == 0) t[i] = 0;

    // Display table
    for (int i = 0; i < M; i++) {
        if (t[i] == 0) 
            printf("  X ");
        else
            printf("%3d ", t[i]);
        if (i % k == k - 1) puts("");
    }
    puts("");

    // Display primes
    for (int i = 0; i < M; i++) {
        if (t[i] != 0)
            printf("%d ", t[i]);
    }
    puts("");
}