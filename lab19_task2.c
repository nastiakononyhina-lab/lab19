/*
 * Лабораторная работа 19. Запись в файл.
 * Задание 2. Программа записывает в файл temp.txt результат табулирования функции
 *            (работа 8, зад. 2): интервал и шаг табуляции вводятся из stdin.
 *            Пользователь выбирает действие:
 *              1) запись в новый файл ("wt" - прежнее содержимое уничтожается);
 *              2) дозапись в существующий файл ("at" - таблица добавляется в конец).
 *
 * ВНИМАНИЕ: текст функции из работы 8 (зад. 2) в задании не приведён, поэтому здесь
 * использована функция f(x) = 0,5*x*x - 3*x + 2. Чтобы подставить свою функцию,
 * достаточно изменить тело f() ниже - остальная программа не меняется.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

#define FNAME "temp.txt"
#define MAX_POINTS 100000

/* Табулируемая функция */
double f(double x)
{
    return 0.5 * x * x - 3 * x + 2;
}

/* ---------- ввод ---------- */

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

double read_double(const char *prompt)
{
    double x;
    int r;
    for (;;) {
        printf("%s", prompt);
        r = scanf("%lf", &x);
        if (r == EOF)
            exit(0);
        if (r == 1)
            return x;
        printf("  Ошибка: нужно вещественное число.\n");
        while (getchar() != '\n' && !feof(stdin))
            ;
    }
}

/* ---------- работа с файлом ---------- */

/* Запись таблицы значений f(x) на [a, b] с шагом h в файл fname
   (mode: "wt" - новый файл, "at" - дозапись). Возвращает число записанных строк
   или -1, если файл открыть не удалось. */
int write_table(const char *fname, const char *mode, double a, double b, double h)
{
    FILE *out;
    int i, n;

    if ((out = fopen(fname, mode)) == NULL)
        return -1;

    n = (int)floor((b - a) / h + 1e-9) + 1;       /* число точек таблицы */
    fprintf(out, "Табулирование функции на [%.3f; %.3f] с шагом %.3f\n", a, b, h);
    fprintf(out, "%12s %14s\n", "x", "f(x)");
    for (i = 0; i < n; i++) {
        double x = a + i * h;                      /* x считаем от начала, чтобы не копить ошибку */
        fprintf(out, "%12.4f %14.4f\n", x, f(x));
    }
    fprintf(out, "\n");                            /* пустая строка отделяет таблицы друг от друга */
    fclose(out);
    return n;
}

void show_file(const char *fname)
{
    FILE *in;
    int c;

    if ((in = fopen(fname, "rt")) == NULL) {
        printf("(не удалось открыть файл для чтения)\n");
        return;
    }
    while ((c = fgetc(in)) != EOF)
        putchar(c);
    fclose(in);
}

int main(void)
{
    double a, b, h;
    int choice, n;

    setlocale(LC_ALL, "Russian");

    do {
        a = read_double("Начало интервала a: ");
        b = read_double("Конец интервала b: ");
        if (b < a)
            printf("  Ошибка: b не может быть меньше a.\n");
    } while (b < a);
    do {
        h = read_double("Шаг табуляции h: ");
        if (h <= 0)
            printf("  Ошибка: шаг должен быть положительным.\n");
        else if ((b - a) / h > MAX_POINTS) {
            printf("  Ошибка: слишком много точек (не больше %d).\n", MAX_POINTS);
            h = -1;
        }
    } while (h <= 0);

    printf("\n1 - запись в новый файл\n2 - дозапись в существующий файл\n");
    choice = read_int("Ваш выбор: ", 1, 2);

    n = write_table(FNAME, choice == 1 ? "wt" : "at", a, b, h);
    if (n < 0) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }
    printf("\nЗаписано строк таблицы: %d. Содержимое файла %s:\n\n", n, FNAME);
    show_file(FNAME);
    return 1;
}
