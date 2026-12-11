#ifndef MY_MATH_H_INCLUDED
#define MY_MATH_H_INCLUDED

/**
* @file my_math.h
* @brief Файл содержит математические функции, которых нет в стандартном файле math.h
* @author Ветров С. В.
*/


// Определение функции - это запись: заголовок функции + теле функции.
/**
* @brief вычисляет гипотенузу треугольника по катетам
*
* @param[in] a первый катет
* @param[in] b второй катет
*
* @return гипотенуза
*/
float hypotenuse( float a, float b ) ;


/// Тестирует функцию hypotenuse
void test_hypotenuse();

#endif // MY_MATH_H_INCLUDED
