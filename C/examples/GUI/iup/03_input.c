/**
 * @brief IUP: поле ввода и кнопка — читаем текст и показываем результат
 * @date 2026-12-15
 *
 * Сборка (Linux, IUP распакован в ~/iup):
 *   gcc 03_input.c -o input -std=c23 -Wall -Wextra -I$HOME/iup/include -L$HOME/iup -liup
 *   LD_LIBRARY_PATH=$HOME/iup ./input
 *
 * Если выполнен sudo ./install и sudo ./install_dev:
 *   gcc 03_input.c -o input -std=c23 -Wall -Wextra -I/usr/include/iup -liup
 */
#include <iup.h>
#include <stdio.h>

static Ihandle *txt;   // поле ввода
static Ihandle *lbl;   // метка с результатом

static int on_greet(Ihandle *self)
{
    (void)self;

    // Текущий текст поля ввода хранится в атрибуте VALUE
    const char *name = IupGetAttribute(txt, "VALUE");

    char buf[256];
    snprintf(buf, sizeof buf, "Привет, %s!",
             (name != NULL && name[0] != '\0') ? name : "незнакомец");

    IupStoreAttribute(lbl, "TITLE", buf);
    return IUP_DEFAULT;
}

static int on_close(Ihandle *self)
{
    (void)self;
    return IUP_CLOSE;
}

int main(int argc, char **argv)
{
    IupOpen(&argc, &argv);

    txt = IupText(NULL);                        // однострочное поле ввода
    IupSetAttribute(txt, "SIZE", "120x");       // ширина 120, высота по умолчанию
    IupSetAttribute(txt, "EXPAND", "HORIZONTAL");

    Ihandle *btn = IupButton("Поздороваться", NULL);
    IupSetCallback(btn, "ACTION", (Icallback)on_greet);

    Ihandle *close = IupButton("Закрыть", NULL);
    IupSetCallback(close, "ACTION", (Icallback)on_close);

    lbl = IupLabel("Введите имя и нажмите кнопку");

    // Поле и кнопка стоят в строку, метка — под ними
    Ihandle *row = IupHbox(txt, btn, NULL);
    IupSetAttribute(row, "GAP", "10");

    Ihandle *box = IupVbox(row, lbl, close, NULL);
    IupSetAttribute(box, "MARGIN", "20x20");
    IupSetAttribute(box, "GAP", "10");

    Ihandle *dlg = IupDialog(box);
    IupSetAttribute(dlg, "TITLE", "Ввод текста на IUP");

    IupShow(dlg);
    IupMainLoop();
    IupClose();

    return 0;
}
