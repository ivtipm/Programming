/**
 * @brief ncurses: меню со стрелками — аналог кнопки в текстовом интерфейсе
 * @date 2026-12-15
 *
 * Сборка (Linux):
 *   gcc 02_menu.c -o menu -std=c23 -Wall -Wextra $(pkg-config --cflags --libs ncursesw)
 */
#include <locale.h>
#include <ncurses.h>

static const char *const items[] = {
    "Первый пункт",
    "Второй пункт",
    "Третий пункт",
};

#define ITEM_COUNT ((int)(sizeof items / sizeof items[0]))

int main(void)
{
    setlocale(LC_ALL, "");

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    int selected = 0;
    int ch;

    // Цикл событий: нарисовать, дождаться клавиши, обработать
    do {
        erase();   // очистить экран перед новой отрисовкой

        mvaddstr(1, 2, "Стрелки — выбор, Enter — подтвердить, q — выход");

        for (int i = 0; i < ITEM_COUNT; i++) {
            if (i == selected)
                attron(A_REVERSE);          // подсветка выбранного пункта
            mvprintw(3 + i, 4, "%s", items[i]);
            if (i == selected)
                attroff(A_REVERSE);
        }

        refresh();
        ch = getch();

        if (ch == KEY_UP && selected > 0)
            selected--;
        else if (ch == KEY_DOWN && selected < ITEM_COUNT - 1)
            selected++;
    } while (ch != '\n' && ch != KEY_ENTER && ch != 'q');

    erase();
    if (ch == 'q')
        mvaddstr(1, 2, "Выход без выбора.");
    else
        mvprintw(1, 2, "Выбран пункт: %s", items[selected]);

    mvaddstr(3, 2, "Нажмите любую клавишу...");
    refresh();
    getch();

    endwin();
    return 0;
}
