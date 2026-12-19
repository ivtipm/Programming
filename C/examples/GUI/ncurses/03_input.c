/**
 * @brief ncurses: ввод строки с клавиатуры и вывод результата
 * @date 2026-12-15
 *
 * Сборка (Linux):
 *   gcc 03_input.c -o input -std=c23 -Wall -Wextra $(pkg-config --cflags --libs ncursesw)
 */
#include <locale.h>
#include <ncurses.h>

int main(void)
{
    setlocale(LC_ALL, "");

    initscr();
    cbreak();
    echo();        // при вводе показывать символы на экране
    curs_set(1);   // курсор нужен, чтобы видеть место ввода

    char name[64] = {0};

    mvaddstr(2, 2, "Как вас зовут?");
    move(3, 2);                              // курсор на строку ниже
    getnstr(name, (int)sizeof name - 1);     // прочитать строку, не длиннее буфера
    noecho();

    erase();
    mvprintw(2, 2, "Привет, %s!",
             (name[0] != '\0') ? name : "незнакомец");
    mvaddstr(4, 2, "Нажмите любую клавишу...");
    refresh();
    getch();

    endwin();
    return 0;
}
