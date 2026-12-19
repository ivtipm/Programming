/**
 * @brief GTK 4: Пример программы с окном, где есть поле ввода и кнопка. После нажатия читаем текст и показываем результат.
 *
 * Сборка и запуск (Linux), из каталога 01_input:
 *   gcc 01_input.c -o input -std=c23 -Wall -Wextra $(pkg-config --cflags --libs gtk4)
 *   ./input
 */
#include <gtk/gtk.h>        // пакет gtk должен быть заранее установлен
#include <stdio.h>

// Виджеты (элементы интерфейса), к которым нужен доступ из обработчика.
// Статические переменные вместо malloc: нечего освобождать.
static GtkWidget *entry;
static GtkWidget *label;

// Один обработчик на кнопку и на Enter в поле ввода.
// Поэтому параметр объявлен как GtkWidget *, а не GtkButton *.
static void on_greet(GtkWidget *src, gpointer user_data)
{
    (void)src;
    (void)user_data;

    // Текст поля ввода. Строка принадлежит виджету, копировать её не нужно.
    const char *name = gtk_editable_get_text(GTK_EDITABLE(entry));

    char buf[256];
    snprintf(buf, sizeof buf, "Привет, %s!",
             (name[0] != '\0') ? name : "незнакомец");

    gtk_label_set_text(GTK_LABEL(label), buf);
}

static void on_activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;

    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "Ввод текста на GTK 4");
    gtk_window_set_default_size(GTK_WINDOW(win), 420, 160);

    entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "Ваше имя");
    gtk_widget_set_hexpand(entry, TRUE);   // поле растягивается по ширине

    GtkWidget *btn = gtk_button_new_with_label("Поздороваться");
    g_signal_connect(btn, "clicked", G_CALLBACK(on_greet), NULL);
    g_signal_connect(entry, "activate", G_CALLBACK(on_greet), NULL);   // Enter

    label = gtk_label_new("Введите имя и нажмите кнопку");

    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_append(GTK_BOX(row), entry);
    gtk_box_append(GTK_BOX(row), btn);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 24);
    gtk_widget_set_margin_bottom(box, 24);
    gtk_widget_set_margin_start(box, 24);
    gtk_widget_set_margin_end(box, 24);
    gtk_box_append(GTK_BOX(box), row);
    gtk_box_append(GTK_BOX(box), label);

    gtk_window_set_child(GTK_WINDOW(win), box);
    gtk_window_present(GTK_WINDOW(win));
}

int main(int argc, char **argv)
{
    GtkApplication *app = gtk_application_new("ru.example.gtk4.input",
                                              G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    return status;
}
