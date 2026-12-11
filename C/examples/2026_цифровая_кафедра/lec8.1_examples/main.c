#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// вставка исходного кода файла my_math.h в текущий файл
#include "my_math.h"


int arr1[N];



int main()
{
    int M = 0;

    printf("M = ");
    scanf("%d", &M);

    int arr2[M];


    int error = print_array(arr1, 0);
    if ( error == 1 ) {
        fprintf(stderr, "Функция print_array завершилась с ошибкой. Передан некорректный размер массива: n = 0\n", 1);
    }


    for ( unsigned i=0; i<M; i++){ arr2[i] = 1; }


    int s = sum_automatic_array(arr2, M);
    printf("S = %d\n\n", s);

    s = sum_automatic_array(arr2, 0);
    printf("S = %d\n\n", s);



/*
    // вызов функции, возвращающей значение
    float h = hypotenuse(1.0 + 2.0, 4.0);
    // фактические параметры: 1.0 + 2.0, 4.0

    printf("hypotenuse = %.3f\n", h);
    */

    return 0;
}




