/**
* @file my_math.c
* @brief Файл содержит математические функции, которых нет в стандартном файле math.h
* @author Ветров С. В.
*/

#include <math.h>
#include <assert.h>

#include "my_math.h"

// Определение функции - это запись: заголовок функции + теле функции.
/**
* @brief вычисляет гипотенузу треугольника по катетам
*
* @param[in] a первый катет
* @param[in] b второй катет
*
* @return гипотенуза
*/
float hypotenuse( float a, float b )        // заголовок функции
// формальные параметры: a, b
// тело функции
{
    float c;        // локальная переменная

    c = sqrt( a*a + b*b );

    return c;       // возврат значения из функции
}


/// Тестирует функцию hypotenuse
void test_hypotenuse(){
{
        // автоматическое тестировани функции hypotenuse
        float fact = hypotenuse(4.0, 3.0);
        float expected = 5.0;
        assert ( fact == expected );
        // assert - проверяет логичекое выражение. Если оно инстинно, то assert ничего не делает
        // Если логическое выражение ложно, то assert выводит сообщение об ошибке с указанием строки кода и файла,
        // Аварийно завершает программу
    }

    {
        float fact = hypotenuse(3.0, 4.0);
        float expected = 5.0;
        assert ( fact == expected );
    }


    /*{
        float fact = hypotenuse(4.0, 4.0);
        float expected = 5.656854249;
        assert ( fact == expected );
    }*/


     assert ( fabs( hypotenuse(4.0, 4.0) - 5.656854249) < 0.00001 );


    {
        float fact = hypotenuse(14.2323, 6.123);
        float expected = 15.493530659;
        assert ( fabs(fact - expected) < 0.00001 );         // проверка равенства значений с точностью 0.00001
    }

    }
