#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// макрос - правило замены: везде в программе имя N будет заменено на 3600
#define N 3600

// Статический массив из 1024 элементов типа double
double mas_static[1024];


double mas_static2[N];


int main()
{

/*
    // const int N = 5;
    int N;

    printf("N = ");
    scanf("%d", &N);
    // Объявление (создание) массивов
    // Автоматический Массив - набор однотипных значений
    double mas[N];        // массив из 100 значений типа double


    // Динамические массивы
    double *mas12 = malloc( N * sizeof(double) );       // malloc - функция выделения памяти
                                                        // N * sizeof(double) - вычисление размера массива в байтах
    // Освобождение памяти, которую занимает массив
    free(mas12);


    //int    mas2[100];        // массив из 100 значений типа int
    //bool   mas3[100];        // массив из 100 значений типа bool


    // Обращение к элементам массива
    mas[0] =  123.0;       // обращение к элементу с индексом 0, запись числа 123 в элемент
    mas[1] =  124.0;       // обращение к элементу с индексом 1, запись числа 124 в элемент
    mas[N-1] = 999.0;
   // mas[99] = 223.0;       // обращение к последнему элементу, запись числа 223 в элемент

// Ошибочное обращение к элементам массива: выход за границы массива
  //  mas[N] = 999.0;
   // mas[N+1] = 999.0;
   //  mas[100] = 999.0;
   // mas[1000] = 999.0;
/*
    printf("%lf\n", mas[0]);
    printf("%lf\n", mas[1]);
    printf("%lf\n", mas[2]);
    printf("%lf\n", mas[99]);
*/

    // вывод массива
    /* for ( int i = 0; i<N; i++){
        printf("%lf\n", mas[i]);
    }*/
















    /*
    const int N = 57;
    float mas100[ N ];

/* Вывод элементов массива в столбец, с индексами
    for ( int i = 0; i<N; i++){
        printf("%3d: %lf\n", i, mas100[i]);
    }
*/

/*
    // Заполнение массива случайными числами
    for ( int i = 0; i<N; i++ ){
        mas100[i] = 1.0 * rand() / RAND_MAX * 100;      // Создание случайного числа на отрезке [0.0, 100.0]

    }


    // Вывод массива, по 10 элементов в строку
    for ( int i = 0; i<N; i++){
        printf("%6.2lf ", mas100[i]);
        if ( i % 10 == 9 )
            printf("\n");
    }
    */




/*
    // Пример использование части статического массива
    int n;
    printf("Введите n (n <= 1024): ");
    scanf("%d", &n);

    for ( int i = 0; i<n; i++){
        printf("%6.2lf ", mas_static[i]);
        if ( i % 10 == 9 )
            printf("\n");
    }
*/



/*
     // Пример использование всего статического массива
    for ( int i = 0; i<N; i++){
        printf("%6.2lf ", mas_static2[i]);
        if ( i % 10 == 9 )
            printf("\n");
    }
*/




    // Алгоритм поиска значения в массиве
    // Дан массив, определить есть ли число X в массиве
/*
    int n = 100;

    int mass[n];

    int x;

    printf("x = ");
    scanf("%d", &x);

    // Заполнение массива случайными числами
    for ( int i = 0; i<n; i++){
        mass[i] = rand() % 5001;
    }

    // Вывод массива
    for ( int i = 0; i<n; i++){
        printf("%6d ", mass[i]);
        if ( i % 10 == 9 )
            printf("\n");
     }

     int x_ind = -1;
     // Поиск значения в массиве
     for ( int i = 0; i<n; i++){

        if ( mass[i] == x ){     //если наши совпадение с ичкомым значением
            x_ind = i;          // запоминаем индекс элемента массива, с которым совпало сикомое значенние
            break;              // завершаем цикл
            }
     }

     if ( x_ind == -1){
        printf("Элемент НЕ найден");
     } else {
        printf("Элемент найден по индексу: %d", x_ind);
     }

*/




/*
Даны n измерений температуры: t1,..., tn.
определить:
- минимальную температуру
- максимальную температуру
- среднюю температуру;
*/
/*
    srand( time(0) );

    int n = 0;

    printf("n = ");
    scanf("%d", &n);

    float t[n];

    // Заполнение массива случайными числами
    for ( int i = 0; i<n; i++){
        t[i] = 1.0 * rand() / RAND_MAX * 200.0 - 100;   // [-100, 100];
    }

    // Вывод массива
    for ( int i = 0; i<n; i++ ){
        printf("%6.2f ", t[i]);
        if ( i % 10 == 9 )
            printf("\n");
     }

    // Вычисление суммы модулей элементов массива
    float t_average = 0.0;
    float t_min = 10000.0, t_max = -275.0;

    for ( int i = 0; i<n; i++ ){
        t_average = t_average + t[i];

        if ( t[i] < t_min ) t_min = t[i];

        if ( t[i] > t_max ) t_max = t[i];
     }

    t_average = t_average / n;

    puts("\n");
    printf("T сред = %6.2f\n", t_average);
    printf("T min =  %6.2f\n", t_min);
    printf("T max =  %6.2f\n", t_max);

*/








/* Отфильтровать значения в массиве t:
    записать в новый массив, только значения из диапазона [-100.0, +100]
*/

/*
    srand( time(0) );

    int n = 0;

    const float T_MIN = -100.0;
    const float T_MAX =  100.0;

    printf("n = ");
    scanf("%d", &n);

    float t[n];
    float t_filtered[n];

    int n_filtered = 0; // фактическое количество заполененых элементов в массиве t_filtered;

    // Заполнение массива случайными числами
    for ( int i = 0; i<n; i++){
        t[i] = 1.0 * rand() / RAND_MAX * 220.0 - 100;
    }


    printf("Значения температур:\n");
    // Вывод массива
    for ( int i = 0; i<n; i++ ){
        printf("%6.2f ", t[i]);
        if ( i % 10 == 9 )
            printf("\n");
     }

     puts("");



    // Отбор значения из массива t в массив n_filtered
    for ( int i = 0; i<n; i++ ){
        if ( t[i] >= T_MIN  && t[i] <= T_MAX ){
            t_filtered[ n_filtered ] = t[i];
            n_filtered = n_filtered + 1;
        }
    }

    puts("");
    printf("После отбрасывания ошибочных значений:\n");

       // Вывод массива
    for ( int i = 0; i<n_filtered; i++ ){
        printf("%6.2f ", t_filtered[i]);
        if ( i % 10 == 9 )
            printf("\n");
     }

     puts("");
     printf("Количество значений: %d", n_filtered);

     puts("");

*/





    /* Создать смассив сглаженных значений:

    t_smooth[i] = ( t[i-1] + t[i] + t[i+1] ) / 3.0


    */

/*
    srand( time(0) );

    int n = 0;

    printf("n = ");
    scanf("%d", &n);

    float t[n];
    float t_smooth[n-2];

    // Заполнение массива случайными числами
    for ( int i = 0; i<n; i++){
        t[i] = 1.0 * rand() / RAND_MAX * 220.0 - 100;
    }


    printf("Значения температур:\n");
    // Вывод массива
    for ( int i = 0; i<n; i++ ){
        printf("%6.2f ", t[i]);
        if ( i % 10 == 9 )
            printf("\n");
     }

     puts("");


    // Сглаживание
     for ( int i = 1; i < n-1; i++ ){
        t_smooth[ i-1 ] = ( t[i-1] + t[i] + t[i+1] ) / 3.0 ;
     }



    puts("");
    printf("После отбрасывания ошибочных значений:\n");


    // Вывод массива
    for ( int i = 0; i<n-2; i++ ){
        printf("%6.2f ", t_smooth[i]);
        if ( i % 10 == 9 )
            printf("\n");
     }

     puts("");
*/










     /* скалярное произведение векторов */
    srand( time(0) );

    int n = 0;

    printf("n = ");
    scanf("%d", &n);

    float x[n];
    float y[n];

    float p = 0.0;

    // Заполнение массива случайными числами
    for ( int i = 0; i<n; i++){
        x[i] = 1.0 * rand() / RAND_MAX * 220.0 - 100;
        y[i] = 1.0 * rand() / RAND_MAX * 220.0 - 100;
    }

    puts("X: ");
    for ( int i = 0; i<n; i++ ){
        printf("%6.2f ", x[i]);
        if ( i % 10 == 9 )
            printf("\n");
     }


    puts("");
    puts("Y: ");
    for ( int i = 0; i<n; i++ ){
        printf("%6.2f ", y[i]);
        if ( i % 10 == 9 )
            printf("\n");
     }

    // Вычисление скалярных произведений
    for ( int i = 0; i<n; i++ ){
        p = p + x[i] * y[i];
    }


    puts("");
    printf("Скалярное проивзедение векторов x и y: %6.2f", p);


}
