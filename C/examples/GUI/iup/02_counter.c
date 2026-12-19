/**
 * @brief IUP: счётчик нажатий — обработчик события меняет текст метки
 * @date 2026-12-15
 *
 * Сборка (Linux, IUP распакован в ~/iup):
 *   gcc 02_counter.c -o counter -std=c23 -Wall -Wextra -I$HOME/iup/include -L$HOME/iup -liup
 *   LD_LIBRARY_PATH=$HOME/iup ./counter
 *
 * Если выполнен sudo ./install и sudo ./install_dev:
 *   gcc 02_counter.c -o counter -std=c23 -Wall -Wextra -I/usr/include/iup -liup
 */
#include <iup.h>
#include <stdio.h>

static Ihandle *lbl;   // метка, которую будем обновлять из обработчика
static int count = 0;

static int on_click(Ihandle *self)
{
    (void)self;

    count++;
    char buf[64];
    snprintf(buf, sizeof buf, "Нажатий: %d", count);

    // IupStoreAttribute копирует строку внутрь виджета.
    // IupSetAttribute только запоминает указатель, поэтому для buf он не подходит:
    // локальный массив исчезнет после выхода из функции.
    IupStoreAttribute(lbl, "TITLE", buf);

    return IUP_DEFAULT;   // событие обработано, продолжаем работу
}

static int on_close(Ihandle *self)
{
    (void)self;
    return IUP_CLOSE;
}

int main(int argc, char **argv)
{
    IupOpen(&argc, &argv);

    lbl = IupLabel("Нажатий: 0");

    Ihandle *btn = IupButton("Нажми меня", NULL);
    IupSetCallback(btn, "ACTION", (Icallback)on_click);

    Ihandle *close = IupButton("Закрыть", NULL);
    IupSetCallback(close, "ACTION", (Icallback)on_close);

    Ihandle *box = IupVbox(lbl, btn, close, NULL);
    IupSetAttribute(box, "MARGIN", "20x20");
    IupSetAttribute(box, "GAP", "10");

    Ihandle *dlg = IupDialog(box);
    IupSetAttribute(dlg, "TITLE", "Счётчик на IUP");

    IupShow(dlg);
    IupMainLoop();
    IupClose();

    return 0;
}
