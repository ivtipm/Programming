/**
 * @brief GTK 4: Пример программы с окном, где есть поле ввода и кнопка. После нажатия читаем текст и показываем результат.
 *
 * Сборка и запуск (Linux), из каталога 01_input:
 *   gcc 01_input.c -o input -std=c23 -Wall -Wextra $(pkg-config --cflags --libs gtk4)
 *   ./input
 *
 * Устройство программы:
 *   1. main создаёт приложение и запускает главный цикл событий (g_application_run).
 *      В отличие от консольной программы, main не завершается сразу: цикл ждёт
 *      действий пользователя и вызывает нужные обработчики.
 *   2. Когда приложение готово к работе, библиотека вызывает on_activate —
 *      там создаются окно и виджеты.
 *   3. Нажатие кнопки или Enter в поле ввода вызывает on_greet.
 */
#include <gtk/gtk.h>        // пакет gtk должен быть заранее установлен
#include <stdio.h>

// Виджеты (элементы интерфейса), к которым нужен доступ из обработчика.
// Обработчик on_greet вызывается позже, когда on_activate уже завершилась,
// поэтому указатели на виджеты хранятся в статических переменных, а не в локальных:
// локальные переменные к этому моменту уже не существовали бы.
// Статические переменные вместо malloc: нечего освобождать.
static GtkWidget *TextBox;
static GtkWidget *Label;

// Один обработчик на кнопку и на Enter в поле ввода.
// Поэтому параметр объявлен как GtkWidget *, а не GtkButton *.
// Первый параметр — виджет, который испустил сигнал (кнопка или поле ввода),
// второй — user_data из g_signal_connect; здесь он не нужен.
static void on_greet(GtkWidget *src, gpointer user_data)
{
    // Параметры не используются, но убрать их нельзя: библиотека вызывает
    // обработчик с двумя аргументами. Приведение к void подавляет предупреждение
    // компилятора -Wunused-parameter (включается флагом -Wextra).
    (void)src;
    (void)user_data;

    // Текст поля ввода. Строка принадлежит виджету, копировать её не нужно.
    // GTK_EDITABLE(entry) — приведение указателя к типу, который ожидает
    // функция; макрос заодно проверяет, что entry — действительно поле ввода.
    const char *name = gtk_editable_get_text(GTK_EDITABLE(entry));

    // snprintf не выходит за границу буфера и всегда завершает строку нулём.
    // Если поле пустое (name[0] == '\0'), подставляем слово «незнакомец».
    char buf[256];
    snprintf(buf, sizeof buf, "Привет, %s!",
             (name[0] != '\0') ? name : "незнакомец");

    // gtk_label_set_text копирует строку внутрь метки,
    // поэтому локальный буфер buf можно передавать безопасно.
    gtk_label_set_text(GTK_LABEL(label), buf);
}

// Обработчик сигнала activate (приложение готово к работе).
// Вызывается библиотекой внутри g_application_run, а не из main напрямую.
static void on_activate(GtkApplication *app, gpointer user_data)
{
    (void)user_data;

    // Создаём окно, привязанное к приложению. Приложение знает о своих окнах
    // и завершает работу, когда закрыто последнее из них.
    // GTK_WINDOW(win) — приведение указателя к типу окна; такие макросы
    // есть для каждого виджета (GTK_BOX, GTK_LABEL, GTK_ENTRY и т. д.).
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), "Ввод текста на GTK 4");
    gtk_window_set_default_size(GTK_WINDOW(win), 420, 160);

    // Поле ввода. Указатель сохраняется в статическую переменную entry,
    // чтобы обработчик on_greet мог прочитать текст.
    TextBox = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "Ваше имя");   // подсказка, пока поле пустое
    gtk_widget_set_hexpand(entry, TRUE);   // поле растягивается по ширине

    // Кнопка. Сигнал — событие, на которое можно подписаться: кнопка
    // испускает сигнал "clicked" при нажатии. В Lazarus обработчик кнопки
    // создаётся двойным щелчком в инспекторе объектов, в GTK связь задаётся явно.
    GtkWidget *btn = gtk_button_new_with_label("Поздороваться");
    g_signal_connect(btn, "clicked", G_CALLBACK(on_greet), NULL);
    // Сигнал "activate" у поля ввода — нажатие Enter.
    // G_CALLBACK приводит указатель на функцию к типу, которого ждёт g_signal_connect.
    // NULL — user_data, в on_greet он не используется.
    g_signal_connect(entry, "activate", G_CALLBACK(on_greet), NULL);   // Enter

    Label = gtk_label_new("Введите имя и нажмите кнопку");

    // Горизонтальный контейнер (компоновщик) GtkBox: поле ввода и кнопка в одной строке.
    // Второй аргумент gtk_box_new — промежуток между виджетами в пикселях.
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_append(GTK_BOX(row), entry);
    gtk_box_append(GTK_BOX(row), btn);

    // Вертикальный контейнер: строка с полем и кнопкой, под ней метка.
    // Отступы 24 пикселя от краёв окна.
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(box, 24);
    gtk_widget_set_margin_bottom(box, 24);
    gtk_widget_set_margin_start(box, 24);
    gtk_widget_set_margin_end(box, 24);
    gtk_box_append(GTK_BOX(box), row);
    gtk_box_append(GTK_BOX(box), label);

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
    // "ru.example.gtk4.input" — идентификатор приложения, его уникальное имя.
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
    GtkApplication *app = gtk_application_new("ru.example.gtk4.input",
                                              G_APPLICATION_DEFAULT_FLAGS);
    // Сигнал activate испускается, когда приложение готово к работе. Как только программа будет готова к работе, она создаст окно в функции-обработчике g_signal_connect.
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
