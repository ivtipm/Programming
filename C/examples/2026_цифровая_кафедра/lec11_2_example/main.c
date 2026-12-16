#include <stdio.h>
#include <stdlib.h>



// Примеры работы с файлами

int main()
{
/*
    FILE * f;       // файловая переменная
    f = fopen( "data.txt", "w" );   // открываем файл для записи

    double pi = 3.14159265;
    fprintf( f, "%.15lf", pi);

    fclose(f);   // закрываем файл

*/


    FILE * f2;
    f2 = fopen( "file1.txt", "r" );   // открываем файл для чтения

    double a = 0.0;
    int k = fscanf(f2, "%lf", &a);
    fclose(f2);

    printf( "a = %.15lf\n", a);
    printf( "k = %d\n", k);

}
