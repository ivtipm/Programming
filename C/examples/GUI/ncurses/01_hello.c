/**
 * @brief ncurses: текст в терминале и ожидание нажатия клавиши
 * @date 2026-12-15
 *
 * Сборка (Linux):
 *   gcc 01_hello.c -o hello -std=c23 -Wall -Wextra $(pkg-config --cflags --libs ncursesw)
 *
 * Без pkg-config:
 *   gcc 01_hello.c -o hello -std=c23 -Wall -Wextra -lncursesw
 */
#include <locale.h>
#include <ncurses.h>

int main(void)
{
    // Без этой строки русский текст превратится в кракозябры:
    // ncurses должен знать, что терминал работает в UTF-8.
    setlocale(LC_ALL, "");

    initscr();             // перейти в полноэкранный режим
    cbreak();              // читать символы сразу, не дожидаясь Enter
    noecho();              // не показывать нажатые клавиши
    keypad(stdscr, TRUE);  // включить стрелки и функциональные клавиши
    curs_set(0);           // спрятать курсор

    int rows, cols;
    getmaxyx(stdscr, rows, cols);   // размер терминала в строках и столбцах
    (void)cols;

    mvaddstr(rows / 2, 2, "Привет, мир!");
    mvaddstr(rows / 2 + 2, 2, "Нажмите любую клавишу...");
    refresh();             // показать нарисованное на экране

    getch();               // ждать нажатия клавиши

    endwin();              // вернуть терминал в обычный режим
    return 0;
}
