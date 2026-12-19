/**
 * @brief IUP: первое окно — метка и кнопка «Закрыть»
 * @date 2026-12-15
 *
 * Сборка (Linux, IUP распакован в ~/iup):
 *   gcc 01_hello.c -o hello -std=c23 -Wall -Wextra -I$HOME/iup/include -L$HOME/iup -liup
 *   LD_LIBRARY_PATH=$HOME/iup ./hello
 *
 * Если выполнен sudo ./install и sudo ./install_dev:
 *   gcc 01_hello.c -o hello -std=c23 -Wall -Wextra -I/usr/include/iup -liup
 *
 * Сборка (Windows, IUP распакован в C:\iup):
 *   gcc 01_hello.c -o hello.exe -std=c23 -Wall -Wextra -I"C:/iup/include" -L"C:/iup/lib/Win64_mingw6" -liup -lcomctl32 -lgdi32 -luser32 -lole32
 */
#include <iup.h>
#include <stddef.h>   // NULL

// Обработчик нажатия на кнопку. Сигнатура задана библиотекой:
// int имя(Ihandle *виджет)
static int on_close(Ihandle *self)
{
    (void)self;        // параметр не нужен, но должен быть в сигнатуре
    return IUP_CLOSE;  // закрыть диалог и выйти из главного цикла
}

int main(int argc, char **argv)
{
    IupOpen(&argc, &argv);   // инициализация библиотеки, должна идти первой

    // Виджеты создаются функциями. Каждый виджет — это указатель Ihandle *.
    Ihandle *label = IupLabel("Привет, мир!");
    Ihandle *btn = IupButton("Закрыть", NULL);

    // Привязка обработчика к событию ACTION (нажатие на кнопку)
    IupSetCallback(btn, "ACTION", (Icallback)on_close);

    // Контейнер расставляет виджеты сверху вниз. Список заканчивается NULL.
    Ihandle *box = IupVbox(label, btn, NULL);
    IupSetAttribute(box, "MARGIN", "20x20");   // отступы внутри контейнера
    IupSetAttribute(box, "GAP", "10");         // промежуток между виджетами

    Ihandle *dlg = IupDialog(box);
    IupSetAttribute(dlg, "TITLE", "Первое окно на IUP");

    IupShow(dlg);      // показать окно
    IupMainLoop();     // цикл обработки событий, пока окно не закрыто
    IupClose();        // освободить ресурсы библиотеки

    return 0;
}
