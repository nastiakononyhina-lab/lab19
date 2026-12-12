/*
 * Лабораторная работа 19 «Запись в файл». Задание 3, вариант 11.
 *
 * Записать в файл поля структуры из задания 3 работы 18 - запись «Автомобиль»:
 *     марка автомобиля, производитель, тип, год выпуска, дата регистрации.
 * Записи вводятся с клавиатуры (5-10 штук) либо берётся готовый набор. Весь массив
 * структур записывается в текстовый файл cars.txt функцией writefile() (по образцу
 * функции записи массива kinoseans из методички), после чего файл читается обратно
 * и выводится на экран.
 *
 * Формат строки файла (как в примере из методички):
 *   Марка:Ford ; Производитель:Ford_Motor_Company ; Тип:седан ; Год выпуска:1995 ; Дата регистрации:12.03.1996
 * По требованиям к формату строки (scanf читает %s до первого пробела) пробелы
 * внутри названий при записи заменяются на '_', каждая запись заканчивается '\n'.
 *
 * Принято: записываются ВСЕ введённые автомобили.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define NAME_LEN 40
#define MIN_CARS 5
#define MAX_CARS 10
#define FNAME    "cars.txt"

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char brand[NAME_LEN];       /* марка автомобиля */
    char maker[NAME_LEN];       /* производитель */
    char type[NAME_LEN];        /* тип */
    int  year;                  /* год выпуска */
    Date reg;                   /* дата регистрации */
} Car;

/* ---------- ввод ---------- */

void read_line(const char *prompt, char *buf, int size)
{
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, size, stdin) == NULL)
            exit(0);
        buf[strcspn(buf, "\r\n")] = '\0';
        if (buf[0] != '\0')
            return;
        printf("  Ошибка: строка не должна быть пустой.\n");
    }
}

int read_int(const char *prompt, int lo, int hi)
{
    char line[64];
    int x;
    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof line, stdin) == NULL)
            exit(0);
        if (sscanf(line, "%d", &x) == 1 && x >= lo && x <= hi)
            return x;
        printf("  Ошибка: нужно целое число от %d до %d.\n", lo, hi);
    }
}

int days_in_month(int year, int month)
{
    static const int d[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    return (month == 2 && leap) ? 29 : d[month - 1];
}

Car read_car(int number)
{
    Car c;

    printf("\n--- Автомобиль %d ---\n", number);
    read_line("Марка автомобиля: ", c.brand, NAME_LEN);
    read_line("Производитель: ", c.maker, NAME_LEN);
    read_line("Тип: ", c.type, NAME_LEN);
    c.year = read_int("Год выпуска (1900-2100): ", 1900, 2100);
    for (;;) {
        printf("Дата регистрации:\n");
        c.reg.year  = read_int("  год: ", 1900, 2100);
        c.reg.month = read_int("  месяц (1-12): ", 1, 12);
        c.reg.day   = read_int("  день: ", 1, days_in_month(c.reg.year, c.reg.month));
        if (c.reg.year >= c.year)
            break;
        printf("  Ошибка: автомобиль не может быть зарегистрирован раньше, чем выпущен.\n");
    }
    return c;
}

int load_demo(Car *cars)
{
    static const Car demo[8] = {
        { "Ford",   "Ford Motor Company", "седан",     1995, { 12,  3, 1996 } },
        { "Toyota", "Toyota Motor",       "хэтчбек",   1998, {  2,  5, 1999 } },
        { "Ford",   "Ford Motor Company", "универсал", 1999, {  1, 12, 1999 } },
        { "Ford",   "Ford Motor Company", "хэтчбек",   2005, { 20,  6, 2006 } },
        { "BMW",    "BMW AG",             "седан",     1997, {  5,  9, 1997 } },
        { "Ford",   "Ford Werke",         "пикап",     1988, { 30, 10, 1989 } },
        { "Lada",   "АвтоВАЗ",            "седан",     1999, { 31, 12, 1999 } },
        { "Ford",   "Ford Motor Company", "купе",      1999, {  1,  1, 2000 } }
    };
    int i;
    for (i = 0; i < 8; i++)
        cars[i] = demo[i];
    return 8;
}

/* ---------- запись в файл ---------- */

/* Печать слова в файл: пробелы заменяются на '_' */
void put_word(FILE *out, const char *s)
{
    for (; *s; s++)
        fputc(*s == ' ' ? '_' : *s, out);
}

/* Запись массива структур в текстовый файл (режим "wt").
   Возвращает 1 при успехе и 0, если файл открыть не удалось. */
int writefile(const char *fname, const Car *cars, int size)
{
    FILE *out;
    int i;

    if ((out = fopen(fname, "wt")) == NULL) {      /* режим записи */
        printf("Ошибка открытия файла для записи\n");
        return 0;                                  /* выход с ошибкой */
    }
    for (i = 0; i < size; i++) {                   /* цикл по всем записям */
        fprintf(out, "Марка:");
        put_word(out, cars[i].brand);
        fprintf(out, " ; Производитель:");
        put_word(out, cars[i].maker);
        fprintf(out, " ; Тип:");
        put_word(out, cars[i].type);
        fprintf(out, " ; Год выпуска:%d ; Дата регистрации:%02d.%02d.%d\n",
                cars[i].year, cars[i].reg.day, cars[i].reg.month, cars[i].reg.year);
    }
    fclose(out);
    return 1;                                      /* успешный выход */
}

/* Чтение файла построчно и вывод на экран; возвращает число строк или -1 */
int show_file(const char *fname)
{
    FILE *in;
    char line[256];
    int n = 0;

    if ((in = fopen(fname, "rt")) == NULL)
        return -1;
    while (fgets(line, sizeof line, in) != NULL) {
        n++;
        printf("%2d: %s", n, line);
    }
    fclose(in);
    return n;
}

int main(void)
{
    Car cars[MAX_CARS];
    int n, i, mode, lines;

    setlocale(LC_ALL, "Russian");

    printf("1 - ввести записи вручную, 2 - загрузить готовый набор\n");
    mode = read_int("Ваш выбор: ", 1, 2);
    if (mode == 1) {
        n = read_int("Сколько записей ввести (5-10): ", MIN_CARS, MAX_CARS);
        for (i = 0; i < n; i++)
            cars[i] = read_car(i + 1);
    } else {
        n = load_demo(cars);
    }

    if (!writefile(FNAME, cars, n))
        return -1;
    printf("\nЗаписано автомобилей: %d. Файл %s содержит:\n\n", n, FNAME);

    lines = show_file(FNAME);
    if (lines < 0) {
        printf("Ошибка открытия файла для чтения\n");
        return -1;
    }
    printf("\nПрочитано строк: %d\n", lines);
    return 0;
}
