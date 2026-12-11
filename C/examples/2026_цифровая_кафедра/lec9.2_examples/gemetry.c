#include <math.h>
#include <stdio.h>

#include "geometry.h"


/// Функция для создания и инициализации точки (переменной типа Point)
struct Point   create_point(float x, float y){
    struct Point p;
    p.x = x;
    p.y = y;
    return p;
}

/// Выводит на экран координаты точки p1 в формате: (x, y)
/// Кординаты округляются до 2 знаков после запятой
void print_point(struct Point  p){
    printf("(%.2f, %.2f)", p.x, p.y);
}


/// @brief Вычисляет расстоние между точками на плоскости
/// @param[in] start первая точка
/// @param[in] end   вторая точка
/// @return расстояние
float distance( struct Point  start, struct Point  end){
    float d;
    d = sqrt( powf( (end.x - start.x), 2.0) + powf(end.y - start.y, 2.0) );
    return d;
}

/// @brief Вычисляет длину пути по точкам из массива path_points
/// @param[in] path_points путь, представленный массивом из точек на плокости
/// @param[in] n           количество точек в пути
/// @return длина пути
float path_length(struct Point path_points[], unsigned n){

    float length = 0.0;

    for (unsigned i=0; i < n-1; i++){
        float d = distance( path_points[i], path_points[i+1] );
        length += d;}

    return length;
}
