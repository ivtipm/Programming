#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

/* Циклический массив */
/*
#define N 10

float Temp[ N ];        // Массив для температур

int main(){

    unsigned i = 0;     // Индекс текущего элемента массива

    // Инициализация массива (заполнение начальным значением)
    for(unsigned j=0; j<N; j++ )
       Temp[j] = 0.0;


    while ( 1 ){
        //puts("cycle started");
        float t = 1.0 * rand() / RAND_MAX * 100.0 - 50.0;       // имитация измерения темп.

        // Запись в циклический массив
        Temp[i] = t;
        // i++;
        // if ( i == N ) i = 0;
        i = (i + 1) % N;

        printf("t = %.2f\n", t);
        for(unsigned j=0; j<N; j++ )
            printf("%5.2f ", Temp[j]);
        puts("");

        sleep( 1 );     // Приостановка программы на 1 секунду
    }

}
*/


/*
int main(){


    srand(time(0));


    unsigned n = 3;
    unsigned m = 4;

    int matr[n][m];

    int xi = -1, xj =-1;
    bool cycle_break = false;

    for(unsigned i=0; i<n; i++ )
        for(unsigned j=0; j<m; j++ )
            matr[i][j] = rand() % 91;


    for(unsigned i=0; i<n; i++ )
    {
        for(unsigned j=0; j<m; j++ )
            printf( "%3d ", matr[i][j] );
        puts("");
    }

    puts("");


    // Задача: найти первое вхождение числа X в матрицу matr
    // Запомнить индекс строки и столбца

    int x = 0;
    printf("x = ");
    scanf("%d", &x);


    // Алгоритм поиска значения X в матрице matr
    for(unsigned i=0; i<n; i++ )            // внешний цикл
    {
        for(unsigned j=0; j<m; j++ ){       // вложенный цикл
            if ( matr[i][j] == x ){
                xi = i; xj = j;         // запомним строку и столбец
                cycle_break = true;     // меняем флаговую переменную: нужно прервать внешний цикл
                break;                  // завершаем вложенный цикл
                }
         }
         if ( cycle_break == true )
            break;      // завершаем внешний цикл
    }


    if ( xi != -1 ){
        printf("Значене %d найдено по индексам: %d, %d", x, xi, xj);
    }
    else{
        printf("Значене %d НЕ найдено");
        }


}
*/



/*

int main(){

    // Найти средние значения температуры в каждый день недели
    // Найти средние температуры для каждого часа

    unsigned n = 7;
    unsigned m = 24;

    // Матрица хранящая температуры
    // Строки - дни недели, столбцы - часы
    float temp[n][m];

    float temp_day_avg[n];      // массив средних дневных температур
    float temp_hour_avg[m];      // массив средних температур для каждого часа

    // Заполняем массив температур
    for(unsigned i=0; i<n; i++ )
        for(unsigned j=0; j<m; j++ )
            temp[i][j] = rand() % 91;


    // Вывод массива температуры
    for(unsigned i=0; i<n; i++ )
    {
        for(unsigned j=0; j<m; j++ )
            printf( "%5.1f ", temp[i][j] );
        puts("");
    }
    puts("");


    // вычислене средних дневных значений ( агрегация значений внутри строк )
    for(unsigned i=0; i<n; i++ )     // цикл по строкам
    {
        float s = 0.0;

        for(unsigned j=0; j<m; j++ )     // цикл внутри строки ( по столбцам )
            s += temp[i][j];

        s = s / m;
        temp_day_avg[i] = s;
    }


    puts("Средние дневные температуры:");
    for(unsigned i=0; i<n; i++ ){
        printf( "%5.1f ", temp_day_avg[i] );
    }
    puts("");


    // вычислене средних значений для каждого часа ( агрегация значений внутри столбцов )
    for(unsigned j=0; j<m; j++ )        // цикл по столбцам
    {
        float s = 0.0;
        for(unsigned i=0; i<n; i++ )        // цикл внутри столбца ( по строкам )
            s += temp[i][j];

        s = s / n;
        temp_hour_avg[j] = s;
    }



    puts("Средние часовые температуры:");
    for(unsigned j=0; j<m; j++ ){
        printf( "%5.1f ", temp_hour_avg[j] );
    }

}

*/









// Главная программа (главная функция) - main
int main()
{
    // объявление переменных
    float mass = 0.0;               // масса тела человека, в кг.
    float height = 0.0;             // рост человека, в метрах
    float I = 0.0;                  // Индекс массы тела

    // считывание значений вводимых пользователем
    printf("масса (кг) = ");
    scanf("%f", &mass);

    printf("рост (м) = ");
    scanf("%f", &height);


    // вычисления
    I = mass / powf(height, 2.0);

    printf("ИМТ = %.1f", I);

    printf("\n");

    // 18.5 <= I <= 25.5
    if ( (I >= 18.5) && ( I <= 25.0 ) ){
        printf("ИМТ в норме");
    }
    else{
        printf("ИМТ НЕ в норме");
    }

}
