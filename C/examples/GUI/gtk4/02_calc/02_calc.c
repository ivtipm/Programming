/**
 * @brief GTK 4: ввод коэффициентов, расчёт корней квадратного уравнения и журнал операций
 * @date 2026-12-15
 *
 * Сборка и запуск (Linux), из каталога 02_calc:
 *   gcc 02_calc.c -o calc -std=c23 -Wall -Wextra $(pkg-config --cflags --libs gtk4) -lm
 *   ./calc
 *
 * Устройство программы:
 *   main -> g_application_run -> on_activate (создание окна и виджетов)
 *   «Вычислить» или Enter в поле -> on_calc -> read_number -> log_line
 *   «Очистить журнал» -> on_clear
 *
 * main не завершается сразу: g_application_run запускает главный цикл событий
 * и ждёт действий пользователя.
 */
#include <gtk/gtk.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Виджеты, к которым обращаются обработчики. Хранятся в статических переменных,
// потому что обработчики вызываются позже, когда on_activate уже завершилась.
static GtkWidget *entry_a;
static GtkWidget *entry_b;
static GtkWidget *entry_c;
static GtkWidget *label_result;
static GtkWidget *view_log;
static GtkTextMark *log_end;   // метка в конце журнала, по ней выполняется прокрутка

// Дописывает строку в конец журнала и прокручивает поле к последней записи.
// GtkTextView сам текст не хранит: он показывает GtkTextBuffer,
// поэтому запись идёт в буфер, а не в виджет.
static void log_line(const char *text)
{
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view_log));
    GtkTextIter end;   // позиция в тексте буфера (итератор)

    // snprintf добавляет перевод строки; буфера line хватает для сообщений
    char line[512];
    snprintf(line, sizeof line, "%s\n", text);

    // end — позиция сразу после последнего символа буфера.
    // -1 означает: строка завершается нулём, вставляем её целиком.
    gtk_text_buffer_get_end_iter(buf, &end);
    gtk_text_buffer_insert(buf, &end, line, -1);

    // Прокручиваем поле к метке log_end. Метка — это сохранённая позиция
    // в тексте, которую можно переносить. Прокрутка по метке надёжнее,
    // чем по позиции: высота новых строк к этому моменту может быть ещё не вычислена.
    gtk_text_buffer_get_end_iter(buf, &end);
    gtk_text_buffer_move_mark(buf, log_end, &end);
    gtk_text_view_scroll_mark_onscreen(GTK_TEXT_VIEW(view_log), log_end);
}

// Читает число из поля ввода. Возвращает 1 при успехе и 0 при ошибке.
// value — выходной параметр: результат записывается по указателю
// (так в C функция может вернуть больше одного значения).
static int read_number(GtkWidget *entry, const char *name, double *value)
{
    // Строка принадлежит виджету; копировать её не нужно.
    const char *text = gtk_editable_get_text(GTK_EDITABLE(entry));
    char *end = NULL;   // сюда strtod запишет адрес первого неразобранного символа
    char msg[256];

    if (text[0] == '\0') {
        snprintf(msg, sizeof msg, "Ошибка: поле %s не заполнено", name);
        log_line(msg);
        return 0;
    }

    // strtod разбирает число с плавающей точкой с начала строки
    // и записывает в end адрес первого символа, который не удалось разобрать.
    // Если числа нет, end остаётся равным text.
    *value = strtod(text, &end);

    // strtod не выполнил преобразование: в строке нет числа
    if (end == text) {
        snprintf(msg, sizeof msg, "Ошибка: в поле %s не число (%s)", name, text);
        log_line(msg);
        return 0;
    }

    // Пробелы в конце строки ошибкой не считаются
    while (*end == ' ' || *end == '\t')
        end++;

    // После числа остались другие символы — строка разобрана не полностью.
    if (*end != '\0') {
        snprintf(msg, sizeof msg, "Ошибка: в поле %s лишние символы (%s)", name, text);
        log_line(msg);
        return 0;
    }

    return 1;
}

// Обработчик кнопки «Вычислить» и сигнала activate (Enter) в полях ввода.
static void on_calc(GtkWidget *src, gpointer user_data)
{
    // Параметры не используются, но убрать их нельзя: библиотека вызывает
    // обработчик с двумя аргументами. Приведение к void подавляет предупреждение
    // компилятора -Wunused-parameter (включается флагом -Wextra).
    (void)src;
    (void)user_data;

    // Читаем коэффициенты. При ошибке read_number уже записал сообщение
    // в журнал, поэтому расчёт прерывается.
    double a, b, c;
    if (!read_number(entry_a, "a", &a))
        return;
    if (!read_number(entry_b, "b", &b))
        return;
    if (!read_number(entry_c, "c", &c))
        return;

    char line[256];
    snprintf(line, sizeof line, "a = %g, b = %g, c = %g", a, b, c);
    log_line(line);

    // При a = 0 уравнение становится линейным, формула корней не подходит.
    if (a == 0.0) {
        log_line("a = 0, уравнение не является квадратным");
        gtk_label_set_text(GTK_LABEL(label_result), "Решения нет: a = 0");
        return;
    }

    // Дискриминант.
    double d = b * b - 4.0 * a * c;
    snprintf(line, sizeof line, "D = b*b - 4*a*c = %g", d);
    log_line(line);

    // Вещественные числа сравниваются с допуском, а не строгим равенством:
    // из-за погрешности вычислений D может оказаться не точно нулём.
    const double eps = 1e-12;

    if (d > eps) {
        // D > 0: два различных действительных корня.
        double x1 = (-b + sqrt(d)) / (2.0 * a);
        double x2 = (-b - sqrt(d)) / (2.0 * a);

        snprintf(line, sizeof line, "D > 0, два корня: x1 = %g, x2 = %g", x1, x2);
        log_line(line);

        snprintf(line, sizeof line, "x1 = %g, x2 = %g", x1, x2);
        gtk_label_set_text(GTK_LABEL(label_result), line);
    } else if (d < -eps) {
        // D < 0: действительных корней нет.
        log_line("D < 0, действительных корней нет");
        gtk_label_set_text(GTK_LABEL(label_result), "Действительных корней нет");
    } else {
        // |D| <= eps: один корень (двойной).
        double x = -b / (2.0 * a);

        snprintf(line, sizeof line, "D = 0, один корень: x = %g", x);
        log_line(line);

        snprintf(line, sizeof line, "x = %g", x);
        gtk_label_set_text(GTK_LABEL(label_result), line);
    }
}

// Очищает журнал и возвращает метку результата к исходному тексту.
static void on_clear(GtkWidget *src, gpointer user_data)
{
    (void)src;
    (void)user_data;

    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view_log));
    // Пустая строка, -1 — длина вычисляется по завершающему нулю.
    gtk_text_buffer_set_text(buf, "", -1);
    gtk_label_set_text(GTK_LABEL(label_result), "Результат появится здесь");
}

// Обработчик сигнала activate: создаёт окно и все виджеты.
static void on_activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;

    // Локаль — это настройки языка и формата чисел в системе.
    // Числа вводятся и выводятся с точкой, независимо от локали системы.
    // В русской локали strtod и printf ожидают запятую, поэтому локаль
    // для чисел принудительно переключается на "C".
    setlocale(LC_NUMERIC, "C");

    // Создаём окно, привязанное к приложению. Приложение знает о своих окнах
    // и завершает работу, когда закрыто последнее из них.
    // GTK_WINDOW(win) — приведение указателя к типу окна; такие макросы
    // есть для каждого виджета (GTK_BOX, GTK_LABEL, GTK_ENTRY и т. д.).
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "Квадратное уравнение");
    gtk_window_set_default_size(GTK_WINDOW(win), 520, 520);

    entry_a = gtk_entry_new();
    entry_b = gtk_entry_new();
    entry_c = gtk_entry_new();

    // Сетка: в первом столбце подписи, во втором поля ввода.
    // gtk_grid_attach(сетка, виджет, столбец, строка, ширина, высота).
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 8);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 8);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("a ="), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), entry_a, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("b ="), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), entry_b, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("c ="), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), entry_c, 1, 2, 1, 1);

    // Enter в любом поле запускает расчёт
    g_signal_connect(entry_a, "activate", G_CALLBACK(on_calc), NULL);
    g_signal_connect(entry_b, "activate", G_CALLBACK(on_calc), NULL);
    g_signal_connect(entry_c, "activate", G_CALLBACK(on_calc), NULL);

    GtkWidget *btn_calc = gtk_button_new_with_label("Вычислить");
    g_signal_connect(btn_calc, "clicked", G_CALLBACK(on_calc), NULL);

    GtkWidget *btn_clear = gtk_button_new_with_label("Очистить журнал");
    g_signal_connect(btn_clear, "clicked", G_CALLBACK(on_clear), NULL);

    GtkWidget *buttons = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_append(GTK_BOX(buttons), btn_calc);
    gtk_box_append(GTK_BOX(buttons), btn_clear);

    label_result = gtk_label_new("Результат появится здесь");
    gtk_widget_set_halign(label_result, GTK_ALIGN_START);   // выравнивание по левому краю

    // Многострочное поле для журнала: только для чтения, моноширинный шрифт.
    // GTK_WRAP_WORD_CHAR — переносить длинные строки по словам,
    // а если слово не помещается — по символам.
    view_log = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(view_log), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(view_log), TRUE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(view_log), GTK_WRAP_WORD_CHAR);

    // GtkTextView не прокручивается сам: его помещают в GtkScrolledWindow.
    // vexpand заставляет область прокрутки занять всё свободное место по высоте.
    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), view_log);
    gtk_widget_set_vexpand(scroll, TRUE);

    // Создаём метку log_end — сохранённую позицию в тексте журнала.
    // После каждой записи log_line переносит её в конец, чтобы прокрутить журнал.
    // NULL — имя метке не нужно, &end — начальная позиция, FALSE — текст,
    // вставленный в позицию метки, остаётся слева от неё.
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view_log));
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buf, &end);
    log_end = gtk_text_buffer_create_mark(buf, NULL, &end, FALSE);

    GtkWidget *title = gtk_label_new("Коэффициенты уравнения a*x^2 + b*x + c = 0");
    gtk_widget_set_halign(title, GTK_ALIGN_START);

    GtkWidget *log_title = gtk_label_new("Журнал");
    gtk_widget_set_halign(log_title, GTK_ALIGN_START);

    // Вертикальный контейнер собирает все части интерфейса сверху вниз.
    // Отступы 16 пикселей от краёв окна.
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 16);
    gtk_widget_set_margin_bottom(box, 16);
    gtk_widget_set_margin_start(box, 16);
    gtk_widget_set_margin_end(box, 16);
    gtk_box_append(GTK_BOX(box), title);
    gtk_box_append(GTK_BOX(box), grid);
    gtk_box_append(GTK_BOX(box), buttons);
    gtk_box_append(GTK_BOX(box), label_result);
    gtk_box_append(GTK_BOX(box), log_title);
    gtk_box_append(GTK_BOX(box), scroll);

    // Контейнер становится содержимым окна. Виджеты принадлежат окну,
    // поэтому отдельно освобождать их не нужно.
    gtk_window_set_child(GTK_WINDOW(win), box);
    // Показать окно. В GTK 4 виджеты видны сами, отдельного gtk_widget_show нет.
    gtk_window_present(GTK_WINDOW(win));
}

int main(int argc, char **argv)
{
    // Создаём объект приложения. Он хранит окна программы и запускает
    // главный цикл, в котором программа получает события от ОС:
    // нажатия клавиш, клики мышью, закрытие окна.
    //
    // "ru.example.gtk4.calc" — идентификатор приложения, его уникальное имя.
    // Его записывают как домен автора в обратном порядке: example.ru -> ru.example.
    // По этому имени GTK узнаёт, что программа уже запущена: повторный запуск
    // не создаёт второй процесс, а посылает сигнал activate уже работающей копии
    // (в нашем примере откроется ещё одно окно).
    //
    // G_APPLICATION_DEFAULT_FLAGS — флаги режима работы. Это ноль, то есть
    // особые режимы выключены: программа запускается обычным образом
    // по сигналу activate и не обрабатывает файлы из командной строки.
    // Другие флаги включают особые режимы (например, G_APPLICATION_NON_UNIQUE
    // разрешает несколько копий программы).
    GtkApplication *app = gtk_application_new("ru.example.gtk4.calc",
                                              G_APPLICATION_DEFAULT_FLAGS);
    // Сигнал activate испускается, когда приложение готово к работе.
    // Подключаем к нему on_activate — она создаст окно.
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    // G_APPLICATION(app) — приведение указателя к типу, который ждёт функция.
    // Запускаем главный цикл событий. Программа не завершится, пока открыто
    // хотя бы одно окно; после закрытия последнего окна функция вернёт
    // код завершения программы.
    int status = g_application_run(G_APPLICATION(app), argc, argv);

    // Освобождаем объект приложения (аналог free для объектов GTK).
    g_object_unref(app);
    return status;
}
