/**
* @file main.h
* @brief Главный файл программы. Вычисляет длину гипотенузы по катетам.
* @author Ветров С. В.
*/


#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <assert.h>


#include "my_math.h"


int main()
{
    // Вызов автоматических тестов
    test_hypotenuse();


    float a, b, c;

    printf("a = "); scanf("%f", &a);
    printf("b = "); scanf("%f", &b);

    c = hypotenuse(a, b);

    printf("%f", c);

    puts("");
    return 0;
}
