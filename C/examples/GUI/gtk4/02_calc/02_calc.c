/**
 * @brief GTK 4: ввод коэффициентов, расчёт корней квадратного уравнения и журнал операций
 * @date 2026-12-15
 *
 * Сборка и запуск (Linux), из каталога 02_calc:
 *   gcc 02_calc.c -o calc -std=c23 -Wall -Wextra $(pkg-config --cflags --libs gtk4) -lm
 *   ./calc
 */
#include <gtk/gtk.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static GtkWidget *entry_a;
static GtkWidget *entry_b;
static GtkWidget *entry_c;
static GtkWidget *label_result;
static GtkWidget *view_log;
static GtkTextMark *log_end;   // метка в конце журнала, по ней выполняется прокрутка

// Дописывает строку в конец журнала и прокручивает поле к последней записи
static void log_line(const char *text)
{
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view_log));
    GtkTextIter end;

    char line[512];
    snprintf(line, sizeof line, "%s\n", text);

    gtk_text_buffer_get_end_iter(buf, &end);
    gtk_text_buffer_insert(buf, &end, line, -1);

    // Прокрутка по метке надёжнее, чем по итератору: к моменту вызова
    // высота новых строк может быть ещё не вычислена
    gtk_text_buffer_get_end_iter(buf, &end);
    gtk_text_buffer_move_mark(buf, log_end, &end);
    gtk_text_view_scroll_mark_onscreen(GTK_TEXT_VIEW(view_log), log_end);
}

// Читает число из поля ввода. Возвращает 1 при успехе и 0 при ошибке.
static int read_number(GtkWidget *entry, const char *name, double *value)
{
    const char *text = gtk_editable_get_text(GTK_EDITABLE(entry));
    char *end = NULL;
    char msg[256];

    if (text[0] == '\0') {
        snprintf(msg, sizeof msg, "Ошибка: поле %s не заполнено", name);
        log_line(msg);
        return 0;
    }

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

    if (*end != '\0') {
        snprintf(msg, sizeof msg, "Ошибка: в поле %s лишние символы (%s)", name, text);
        log_line(msg);
        return 0;
    }

    return 1;
}

static void on_calc(GtkWidget *src, gpointer user_data)
{
    (void)src;
    (void)user_data;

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

    if (a == 0.0) {
        log_line("a = 0, уравнение не является квадратным");
        gtk_label_set_text(GTK_LABEL(label_result), "Решения нет: a = 0");
        return;
    }

    double d = b * b - 4.0 * a * c;
    snprintf(line, sizeof line, "D = b*b - 4*a*c = %g", d);
    log_line(line);

    // Вещественные числа сравниваются с допуском, а не строгим равенством
    const double eps = 1e-12;

    if (d > eps) {
        double x1 = (-b + sqrt(d)) / (2.0 * a);
        double x2 = (-b - sqrt(d)) / (2.0 * a);

        snprintf(line, sizeof line, "D > 0, два корня: x1 = %g, x2 = %g", x1, x2);
        log_line(line);

        snprintf(line, sizeof line, "x1 = %g, x2 = %g", x1, x2);
        gtk_label_set_text(GTK_LABEL(label_result), line);
    } else if (d < -eps) {
        log_line("D < 0, действительных корней нет");
        gtk_label_set_text(GTK_LABEL(label_result), "Действительных корней нет");
    } else {
        double x = -b / (2.0 * a);

        snprintf(line, sizeof line, "D = 0, один корень: x = %g", x);
        log_line(line);

        snprintf(line, sizeof line, "x = %g", x);
        gtk_label_set_text(GTK_LABEL(label_result), line);
    }
}

static void on_clear(GtkWidget *src, gpointer user_data)
{
    (void)src;
    (void)user_data;

    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view_log));
    gtk_text_buffer_set_text(buf, "", -1);
    gtk_label_set_text(GTK_LABEL(label_result), "Результат появится здесь");
}

static void on_activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;

    // Числа вводятся и выводятся с точкой, независимо от локали системы
    setlocale(LC_NUMERIC, "C");

    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "Квадратное уравнение");
    gtk_window_set_default_size(GTK_WINDOW(win), 520, 520);

    entry_a = gtk_entry_new();
    entry_b = gtk_entry_new();
    entry_c = gtk_entry_new();

    // Сетка: в первом столбце подписи, во втором поля ввода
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
    gtk_widget_set_halign(label_result, GTK_ALIGN_START);

    // Многострочное поле для журнала: только для чтения, моноширинный шрифт
    view_log = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(view_log), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(view_log), TRUE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(view_log), GTK_WRAP_WORD_CHAR);

    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), view_log);
    gtk_widget_set_vexpand(scroll, TRUE);

    // Метка создаётся один раз и затем переносится в конец при каждой записи
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view_log));
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buf, &end);
    log_end = gtk_text_buffer_create_mark(buf, NULL, &end, FALSE);

    GtkWidget *title = gtk_label_new("Коэффициенты уравнения a*x^2 + b*x + c = 0");
    gtk_widget_set_halign(title, GTK_ALIGN_START);

    GtkWidget *log_title = gtk_label_new("Журнал");
    gtk_widget_set_halign(log_title, GTK_ALIGN_START);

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

    gtk_window_set_child(GTK_WINDOW(win), box);
    gtk_window_present(GTK_WINDOW(win));
}

int main(int argc, char **argv)
{
    GtkApplication *app = gtk_application_new("ru.example.gtk4.calc",
                                              G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    return status;
}
