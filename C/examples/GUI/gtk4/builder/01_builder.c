/**
 * @brief GTK 4: интерфейс загружается из файла window.ui, логика остаётся в C
 * @date 2026-12-15
 *
 * Сборка (Linux):
 *   gcc 01_builder.c -o calc -std=c23 -Wall -Wextra $(pkg-config --cflags --libs gtk4) -lm
 *
 * Запуск выполняется из каталога, где лежит window.ui:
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

    if (end == text) {
        snprintf(msg, sizeof msg, "Ошибка: в поле %s не число (%s)", name, text);
        log_line(msg);
        return 0;
    }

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

    // Интерфейс читается из файла. Если файла нет или в нём ошибка,
    // программа завершается с сообщением библиотеки.
    GtkBuilder *builder = gtk_builder_new_from_file("window.ui");

    // Виджеты находятся по значению атрибута id в файле разметки
    GtkWidget *win = GTK_WIDGET(gtk_builder_get_object(builder, "window"));
    entry_a = GTK_WIDGET(gtk_builder_get_object(builder, "entry_a"));
    entry_b = GTK_WIDGET(gtk_builder_get_object(builder, "entry_b"));
    entry_c = GTK_WIDGET(gtk_builder_get_object(builder, "entry_c"));
    label_result = GTK_WIDGET(gtk_builder_get_object(builder, "label_result"));
    view_log = GTK_WIDGET(gtk_builder_get_object(builder, "view_log"));

    GtkWidget *btn_calc = GTK_WIDGET(gtk_builder_get_object(builder, "btn_calc"));
    GtkWidget *btn_clear = GTK_WIDGET(gtk_builder_get_object(builder, "btn_clear"));

    // Сигналы подключаются в коде, а не в разметке: связь видна в программе
    g_signal_connect(btn_calc, "clicked", G_CALLBACK(on_calc), NULL);
    g_signal_connect(btn_clear, "clicked", G_CALLBACK(on_clear), NULL);
    g_signal_connect(entry_a, "activate", G_CALLBACK(on_calc), NULL);
    g_signal_connect(entry_b, "activate", G_CALLBACK(on_calc), NULL);
    g_signal_connect(entry_c, "activate", G_CALLBACK(on_calc), NULL);

    // Метка в конце журнала создаётся один раз
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view_log));
    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buf, &end);
    log_end = gtk_text_buffer_create_mark(buf, NULL, &end, FALSE);

    // Окно из разметки нужно связать с приложением, иначе оно не закроет программу
    gtk_window_set_application(GTK_WINDOW(win), app);
    gtk_window_present(GTK_WINDOW(win));

    g_object_unref(builder);   // разметка больше не нужна, виджеты уже созданы
}

int main(int argc, char **argv)
{
    GtkApplication *app = gtk_application_new("ru.example.gtk4.builder",
                                              G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    return status;
}
