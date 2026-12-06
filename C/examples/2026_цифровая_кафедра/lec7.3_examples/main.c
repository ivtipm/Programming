#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#define N 10

// Инициализировать массив, заполнив его члучайными числами
// Вывести массив на экран
// Преобразовать элементы массива по формуле: ai ^ 2
// Вывести массив на экран
// Найти сумму элементов массива


/// Функция для вывода массива на экран
/// a - массив
/// n - количество выводимых значений массива
void print_array(float a[N], unsigned n){
    // void - пустой тип данных
    for ( unsigned i = 0; i<n; i++){
        printf("%5.1f ", a[i]);
    }
}


/// Возводит в квадрат все элементы массива
/// a - обрабатываемый массив
/// n - количество элементов массива, которые нужно обработать
/// Функция ничего не возвращает, только меняет значения элементов массива
void sqr_array(float a[N], unsigned n){
    for ( unsigned i=0; i<n; i++){
        a[i] = a[i] * a[i];}
}


/// Находит сумму элементов массива
/// a - обрабатываемый массив
/// n - количество элементов массива, которые нужно обработать
/// Возвращает сумму элементов массива
float sum_array(float a[N], unsigned n){
    float s = 0.0;
    for ( unsigned i=0; i<n; i++){
        s += a[i];
    }
    return s;
}




int main(){

    float arr[N];           // массив из 10 элементов типа float
    float arr2[N];          // массив из 10 элементов типа float


    for ( unsigned i = 0; i<N; i++){
        arr[i] = 10.0* rand() / RAND_MAX;
    }

    for ( unsigned i = 0; i<N; i++){
        arr2[i] = 1000.0* rand() / RAND_MAX;
    }

    printf("Исходный массив arr\n");
 //   for ( unsigned i =0; i<N; i++){
 //     printf("%5.1f ", arr[i]);
 // }
    print_array(arr, N);
    puts("");

    printf("Исходный массив arr2\n");
    print_array(arr2, 5);
    puts("");


    // for ( unsigned i =0; i<N; i++){
    //    arr[i] = arr[i] * arr[i];}
    sqr_array(arr, N);


    for ( unsigned i =0; i<N; i++){
        arr2[i] = log( fabs(arr2[i]) );}


    printf("Массив arr после преобразования\n");
//    for ( unsigned i =0; i<N; i++){
//        printf("%5.1f ",arr[i]);
//    }
    print_array(arr, N);
    puts("");


    printf("Массив arr2 после преобразования\n");
    print_array(arr2, 5);
    puts("");



    float sum = sum_array(arr, N);
    printf("Сумма элементов массива arr: %.2f", sum);

}
