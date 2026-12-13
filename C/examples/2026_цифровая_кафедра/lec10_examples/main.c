#include <stdio.h>
#include <stdlib.h>
#include <float.h>

#define N 10


/// Тип данных, описывающий датчик температуры и относительной влажности
struct TempHumSensor_{
    unsigned id;             // серийный номер
    float temp;         // температура, градусы цельсия
    float humidity;     // относительная влажность
};

// создаём синоним TempHumSensor для типа данных  struct TempHumSensor
typedef struct TempHumSensor_   TempHumSensor;


/// Выводит информацию о датчике s
void print_sensor_info( TempHumSensor s ){
    printf( "%10u  %6.2f °C  %4.0f %%",  s.id, s.temp, s.humidity );

}

/// Функция создаёт переменную типа TempHumSensor,
/// записывает в неё соответствующие значения полей: id, temp, humidity
TempHumSensor  create_sensor_info( unsigned id, float temp, float humidity ){
    TempHumSensor s;
    s.id = id;
    s.temp = temp;
    s.humidity = humidity;
    return s;
}

/// Массив из датчиков (показаний датчиков)
TempHumSensor Sensors[N];


int main(){
/*
    TempHumSensor s1;
    s1.id = 12345;
    s1.temp = 20.6;
    s1.humidity = 30.0;
*/

    // Заполнение массива случанйми значениями
    for ( unsigned i = 0; i<N; i++){
        Sensors[i] = create_sensor_info( rand()%100,  50.0*rand()/RAND_MAX-25.0, 100.0*rand()/RAND_MAX );
    }


    // Вывод массива на экран
    for ( unsigned i = 0; i<N; i++){
       print_sensor_info( Sensors[i] );
       puts("");
    }


    // Поиск датчика с мнимальной температурой
    float min_temp = Sensors[0].temp;
    unsigned min_temp_ind = 0;

    for ( unsigned i = 0; i<N; i++){
        if ( min_temp > Sensors[i].temp){
            min_temp  = Sensors[i].temp;
            min_temp_ind = i;               // запоминаем индекс элементам массива с мин. темп.
        }
    }
    // Вывод датчика с минимальной температурой ( среди вообще всех датчиков )
    puts("\nДатчик с минимальной температурой:");
    print_sensor_info( Sensors[min_temp_ind] );
    puts("");



    // ------------------------------------------------------ поиск по выбранным датчикам   ----------------- //
    int ids[N];         // массив для номеров датчиков
    unsigned ids_n;     // количество используемых элементов массива ids

    puts("Количество датчиков, которые нужно проверять:");
    scanf("%u", &ids_n);

    // Заполнение массива выбранных номеров
    puts("Введите номера датчиков:");
    for (unsigned i = 0; i < ids_n; i++){
        int id;
        scanf("%d", &id);
        ids[i] = id;
    }

    // Вывод информации про выбранные датчики
    puts("");
    puts("Выбраные номера датчиков:");
    for (unsigned i = 0; i < ids_n; i++){       // цикл по выбранным номерам датчиков
        printf("%d ", ids[i]);
    }
    puts("");


    // ---------------- Поиск нужного датчика
    int is_found = 0;       // найден ли номер датчика среди выбранных номеров

    float min_temp_selected = FLT_MAX;      // минимальная температура среди выбранных датчиков
    unsigned min_temp_ind_selected = 0;             // индекс в массиве датчиков, где датчик содержит минимальную температуру
                                                    // среди всех датчиков с выбранными номерами
    // FLT_MAX - максимально овзможное значение типа float

    // Поиск датчика c минимальной температурой среди выбранных датчиков
    for ( unsigned i = 0; i<N; i++){        // Цикл перебора всех датчиков
        unsigned id = Sensors[i].id;

        is_found = 0;
        for (unsigned j = 0; j < ids_n; j++){       // цикл по выбранным номерам датчиков: ищем там номер из перемееной id
            if ( ids[j] == id ){
                is_found = 1;
                break; }
        }

        // Если датчик нашёлся, то выводим его информацию и проверяем его температуру
        if (is_found == 1){
            if ( min_temp_selected > Sensors[i].temp ){
                min_temp_selected = Sensors[i].temp;
                min_temp_ind_selected = i;
                }
            print_sensor_info( Sensors[i] );
            puts("");
        }


        }


    puts("Датчик с минимальной температурой (среди выбранных датчиков)");
    print_sensor_info( Sensors[min_temp_ind_selected] );

}
