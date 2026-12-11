#include <stdio.h>
#include <stdlib.h>
#define N 128

// создаём синоним для типа "unsigned long long" - "ull"
typedef unsigned long long    ull;

//
typedef double  number;


int main()
{
    ull n;
    n = 1234567890;
    printf("n = %llu", n);


    number a[N];
    number S = 0.0;

    for (unsigned i = 0; i<N; i++)
        a[i] = rand() % 100;

    number min_a = a[0];
    for (unsigned i = 1; i<N; i++)
        if ( a[i] < min_a) min_a = a[i];

    for (unsigned i = 0; i<N; i++)
        S = S + a[i];


    return 0;
}
