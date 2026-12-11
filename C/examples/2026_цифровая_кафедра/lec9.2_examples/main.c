#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>

#include "geometry.h"

// Даны координаты точек пути x1...xn, y1...yn
// Вычислить длину пути из точки с номером 1 в точку c номером n


// Даны две точки (x1, y1) и (x2, y2)
// Найти длину отрезка, образованного этими точками



int main()
{

    {

        struct Point  p1 = {1.4, -8.23};
        struct Point  p2;

        p2 = p1;

        //printf("%f %f", p1.x, p1.y);
        print_point(p1);
        puts("");
    }

    // автоматические тесты для функции path_length
    {
        struct Point points_3[3];
        points_3[0] = create_point( 0.0, 0.0 );
        points_3[1] = create_point( 1.0, 0.0 );
        points_3[2] = create_point( 1.0, 1.0 );

        assert( fabs( path_length( points_3, 3) - 2.0) < 0.000001 );
    }



    {
        struct Point points_2[2];
        points_2[0] = create_point( 0.0, 0.0 );
        points_2[1] = create_point( 1.0, 1.0 );
        assert( fabs( path_length( points_2, 2) - sqrt(2.0) ) < 0.000001 );
    }


    {
        struct Point points_5[5];
        points_5[0] = create_point( 2.0,  0.0 );
        points_5[1] = create_point( 2.0, -1.0 );
        points_5[2] = create_point( 3.0, -1.0 );
        points_5[3] = create_point( 3.0,  0.0 );
        points_5[4] = create_point( 2.0,  0.0 );
        assert( fabs( path_length( points_5, 5) - 4.0 ) < 0.000001 );
    }



    unsigned n = 3;

    // float arr[n];

    // точки пути
    struct Point points[n];

    points[0].x = 0.0;
    points[0].y = 0.0;

    points[1] = create_point( 1.0, 0.0 );

    points[2] = create_point( 1.0, 1.0 );

    float Length = path_length(points, n);

    printf("Длина пути: %.4f", Length);


    /*
    // переменная p1 имеет тип Point
    struct Point p1;
    struct Point p2;

    p1.x = 0.0;
    p1.y = 0.0;

    p2.x = 10.0;
    p2.y = 10.0;


    float d = distance(p1, p2);


    printf("distance: %.4f", d);
*/

    printf("\n");
    return 0;
}
