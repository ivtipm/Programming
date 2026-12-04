#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "pbPlots/C/pbPlots.h"
#include "pbPlots/C/supportLib.h"


#define POINTS_COUNT 100

int main(void) {
    double xs[POINTS_COUNT];
    double ys[POINTS_COUNT];
    const double pi = 3.14159265358979323846;

    StartArenaAllocator();

    // 1. Заполняем массивы координат X и Y
    double step = (2.0 * pi) / (POINTS_COUNT - 1);
    for (int i = 0; i < POINTS_COUNT; i++) {
        xs[i] = i * step;
        ys[i] = sin(xs[i]);
    }

    // 2. Создаем контейнер (ссылку) для будущего изображения в памяти
    RGBABitmapImageReference *imageReference = CreateRGBABitmapImageReference();

    // 3. Выделяем структуру для сообщения об ошибке (на случай сбоя построения)
    StringReference *errorMessage = CreateStringReference(L"", 0);

    // 4. Строим график размером 800x600 пикселей по массивам xs и ys
    _Bool success = DrawScatterPlot(
        imageReference,
        800, 600,
        xs, POINTS_COUNT,
        ys, POINTS_COUNT,
        errorMessage
    );

    if (success) {
        // 5. Кодируем пиксельный буфер в формат PNG
        ByteArray *pngdata = ConvertToPNG(imageReference->image);

        // 6. Записываем данные PNG в файл на диске
        WriteToFile(pngdata, "sin_plot.png");

        // 7. Освобождаем выделенную динамическую память
        FreeByteArray(pngdata);
        DeleteImage(imageReference->image);
        printf("График сохранен в sin_plot.png\n");
    } else {
        // Текст ошибки в pbPlots хранится в формате широких символов (wchar_t)
        fprintf(stderr, "Ошибка построения: %ls\n", errorMessage->string);
    }

    FreeAllocations();
    return 0;
}
