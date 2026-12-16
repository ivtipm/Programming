#include <stdio.h>
#include <stdlib.h>
#define N 100000000000

// Нельзя создать массив размером 100'000'000'000 элементов типа double
//
// double temp[N];

int main()
{
/*
    unsigned long long n = 8*100*1000*1000;

    FILE * f = fopen("temp.txt", "w");

    for ( unsigned long long i = 0; i<n; i++ ){
        double t = 100.0 * rand() / RAND_MAX;
        fprintf(f, "%lf ", t);
    }

    fclose(f);
*/




    double a = 0.0;
    double S = 0.0;
    unsigned long long n = 0;

    FILE * f2 = fopen( "temp.txt", "r" );
    if ( f2 == NULL )        // если не удлось открыт файл
    {
        puts("не удалось открыть файл");
        exit( 1 );
    }


    while ( fscanf(f2, "%lf", &a) == 1 ){
        S = S + a;
        n++;
    }
    fclose(f2);

    printf( "S/n = %.15lf\n", S/n);
    printf( "n = %d\n", n);
    return 0;

}
