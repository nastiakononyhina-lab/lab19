/*
 * Лабораторная работа 19. Запись в файл.
 * Задание 1. Программа создаёт файл number.txt в текущей папке, записывает в него
 *            число и закрывает файл.
 *
 *   А) Результат - файл number.txt рядом с программой (после записи он читается
 *      обратно и выводится на экран, чтобы можно было убедиться, что всё работает);
 *   Б) режим "at" в fopen() - при следующем запуске число 12,56 ДОБАВЛЯЕТСЯ в файл;
 *   В) каждое новое число записывается с новой строки ("\n" после числа).
 *
 * Действие выбирается в меню:
 *   1 - новый файл (режим "wt": старое содержимое уничтожается), записывается цифра 5;
 *   2 - дозапись в существующий файл (режим "at"), добавляется число 12,56.
 */
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define FNAME "number.txt"

int read_int(const char *prompt, int lo, int hi)
{
    int x, r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%d", &x);
        if (r == EOF)
            exit(0);
        if (r == 1 && x >= lo && x <= hi)
            return x;
        printf("  Ошибка: нужно целое число от %d до %d.\n", lo, hi);
        while (getchar() != '\n' && !feof(stdin))
            ;
    }
}

/* Вывод содержимого файла на экран; возвращает 0, если файл открыть не удалось */
int show_file(const char *fname)
{
    FILE *in;
    int c;

    if ((in = fopen(fname, "rt")) == NULL)
        return 0;
    while ((c = fgetc(in)) != EOF)
        putchar(c);
    fclose(in);
    return 1;
}

int main(void)
{
    char fname[20] = FNAME;          /* имя файла */
    FILE *out;                       /* указатель на файл чисел */
    int choice;

    setlocale(LC_ALL, "Russian");

    printf("1 - создать новый файл и записать цифру 5\n");
    printf("2 - дописать в конец файла число 12,56\n");
    choice = read_int("Ваш выбор: ", 1, 2);

    if (choice == 1) {
        puts("Создание файла");
        out = fopen(fname, "wt");            /* "wt": запись, файл создаётся заново */
    } else {
        puts("Дозапись в файл");
        out = fopen(fname, "at");            /* "at": добавление в конец файла */
    }
    if (out == NULL) {
        printf("Ошибка открытия файла для записи");
        return 0;
    }

    /******** начало работы с файлом **********/
    if (choice == 1)
        fprintf(out, "%d\n", 5);             /* число и перевод строки */
    else
        fprintf(out, "%.2f\n", 12.56);       /* каждое новое число - с новой строки */
    /******** конец работы с файлом ***********/

    fclose(out);                             /* закрытие файла */

    printf("\nСодержимое файла %s:\n", fname);
    if (!show_file(fname))
        printf("(не удалось открыть файл для чтения)\n");
    return 1;
}
