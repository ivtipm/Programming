/**
 * @brief GTK 4: первое окно — метка внутри окна приложения
 * @date 2026-12-15
 *
 * Сборка (Linux):
 *   gcc 01_hello.c -o hello -std=c23 -Wall -Wextra $(pkg-config --cflags --libs gtk4)
 *
 * Сборка (Windows, MSYS2, терминал MINGW64):
 *   gcc 01_hello.c -o hello.exe -std=c23 -Wall -Wextra $(pkg-config --cflags --libs gtk4)
 */
#include <gtk/gtk.h>

// GTK 4 требует приложение (GtkApplication), а не просто окно.
// Окно создаётся в обработчике сигнала activate, когда приложение запущено.
static void on_activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;

    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "Первое окно на GTK 4");
    gtk_window_set_default_size(GTK_WINDOW(win), 320, 160);

    GtkWidget *label = gtk_label_new("Привет, мир!");
    gtk_window_set_child(GTK_WINDOW(win), label);   // единственный дочерний виджет окна

    gtk_window_present(GTK_WINDOW(win));             // показать окно
}


int main(int argc, char **argv)
{
    // Первый аргумент — уникальный идентификатор приложения в стиле доменного имени
    GtkApplication *app = gtk_application_new("ru.example.gtk4.hello",
                                              G_APPLICATION_DEFAULT_FLAGS);

    // Сигнал activate приходит при запуске приложения
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    // Запуск: внутри работает главный цикл обработки событий
    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);   // освободить объект приложения
    return status;
}
