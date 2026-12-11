#ifndef GEOMETRY_H_INCLUDED
#define GEOMETRY_H_INCLUDED


// Объявленеи (создание) составного типа данных Point
// Тип Point состит из двух полей
// - x
// - y
struct Point{
    float x;
    float y;
};
// Поле - переменная, объявленная внутри составного типа (struct)


/// Функция для создания и инициализации точки (переменной типа Point)
struct Point   create_point(float x, float y);

/// Выводит на экран координаты точки p1 в формате: (x, y)
/// Кординаты округляются до 2 знаков после запятой
void print_point(struct Point  p);


/// @brief Вычисляет расстоние между точками на плоскости
/// @param[in] start первая точка
/// @param[in] end   вторая точка
/// @return расстояние
float distance( struct Point  start, struct Point  end);


/// @brief Вычисляет длину пути по точкам из массива path_points
/// @param[in] path_points путь, представленный массивом из точек на плокости
/// @param[in] n           количество точек в пути
/// @return длина пути
float path_length(struct Point path_points[], unsigned n);

#endif // GEOMETRY_H_INCLUDED
