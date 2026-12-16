/**
 * @brief GTK 4: счётчик нажатий — сигнал clicked и данные через user_data
 * @date 2026-12-15
 *
 * Сборка (Linux):
 *   gcc 02_counter.c -o counter -std=c23 -Wall -Wextra $(pkg-config --cflags --libs gtk4)
 */
#include <gtk/gtk.h>
#include <stdio.h>

static int count = 0;

// Обработчик сигнала clicked. Второй параметр — то, что передали
// в g_signal_connect последним аргументом (здесь — метка).
static void on_clicked(GtkButton *btn, gpointer user_data)
{
    (void)btn;
    GtkLabel *label = GTK_LABEL(user_data);

    count++;
    char buf[64];
    snprintf(buf, sizeof buf, "Нажатий: %d", count);
    gtk_label_set_text(label, buf);   // GTK копирует строку внутрь себя
}

static void on_activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;

    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "Счётчик на GTK 4");
    gtk_window_set_default_size(GTK_WINDOW(win), 320, 160);

    GtkWidget *label = gtk_label_new("Нажатий: 0");
    GtkWidget *btn = gtk_button_new_with_label("Нажми меня");

    // Привязка обработчика: сигнал "clicked", данные — метка
    g_signal_connect(btn, "clicked", G_CALLBACK(on_clicked), label);

    // Вертикальный контейнер с промежутком 12 пикселей
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 24);
    gtk_widget_set_margin_bottom(box, 24);
    gtk_widget_set_margin_start(box, 24);
    gtk_widget_set_margin_end(box, 24);

    gtk_box_append(GTK_BOX(box), label);
    gtk_box_append(GTK_BOX(box), btn);

    gtk_window_set_child(GTK_WINDOW(win), box);
    gtk_window_present(GTK_WINDOW(win));
}

int main(int argc, char **argv)
{
    GtkApplication *app = gtk_application_new("ru.example.gtk4.counter",
                                              G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    return status;
}
