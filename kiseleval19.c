/*
 * Лабораторная работа 19. Файловый вывод
 * Задание 1: файл number.txt (запись / дозапись, каждое число с новой строки)
 * Задание 2: temp.txt - табулирование функции (лаба 8, зад.2),
 *            выбор: 1 - в новый файл, 2 - дозапись
 * Задание 3: поля структуры "поезда" (вариант 7 лабы 18) в файл poezd.txt
 */
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <windows.h>

#define WIDTH 80

/* Функция из задания 2 лабы 8: y = x - 3*cos^2(1.04*x) */
double f(double x)
{
    return x - 3.0 * cos(1.04 * x) * cos(1.04 * x);
}

/* ================= ЗАДАНИЕ 1. Файл number.txt ================= */

/* А) Запись произвольной цифры в новый файл ("w" - перезапись) */
void z1_write(void)
{
    FILE *fp;

    fp = fopen("number.txt", "w");   /* "w" - создать/перезаписать файл */
    if (fp == NULL)
    {
        printf("Не удалось открыть файл number.txt\n");
        return;
    }

    fprintf(fp, "7");
    fclose(fp);                      /* файл обязательно закрываем */

    printf("В файл number.txt записана цифра 7\n");
}

/* Б) + В) Дозапись числа 12,56 с новой строки ("a" - append) */
void z1_append(void)
{
    FILE *fp;

    fp = fopen("number.txt", "a");   /* "a" - дозапись в конец файла */
    if (fp == NULL)
    {
        printf("Не удалось открыть файл number.txt\n");
        return;
    }

    fprintf(fp, "\n12,56");          /* В) \n перед числом - новая строка */
    fclose(fp);

    printf("В файл number.txt дописано 12,56 с новой строки\n");
}

/* Показ содержимого number.txt на экране - для самопроверки */
void z1_show(void)
{
    FILE *fp;
    int c;

    fp = fopen("number.txt", "r");
    if (fp == NULL)
    {
        printf("Файл number.txt ещё не создан\n");
        return;
    }

    printf("--- number.txt ---\n");
    while ((c = fgetc(fp)) != EOF)
        putchar(c);
    printf("\n--- конец файла ---\n");
    fclose(fp);
}

/* ================= ЗАДАНИЕ 2. temp.txt - табулирование ================= */

void z2(void)
{
    FILE *fp;
    double a, b, h, x;
    int mode;
    char fname[] = "temp.txt";

    printf("Введите границы интервала a и b: ");
    scanf("%lf %lf", &a, &b);
    if (a >= b)
    {
        printf("Неверный интервал\n");
        return;
    }
    printf("Введите шаг табуляции h: ");
    scanf("%lf", &h);
    if (h <= 0)
    {
        printf("Неверный шаг\n");
        return;
    }

    printf("1 - запись в новый файл, 2 - дозапись в существующий: ");
    scanf("%d", &mode);

    /* выбор режима открытия: "w" перезаписывает, "a" дополняет */
    if (mode == 2)
        fp = fopen(fname, "a");
    else
        fp = fopen(fname, "w");

    if (fp == NULL)
    {
        printf("Не удалось открыть файл %s\n", fname);
        return;
    }

    for (x = a; x <= b; x += h)
        fprintf(fp, "%6.2f  %9.4f\n", x, f(x));   /* x и y в файл */

    fclose(fp);
    printf("Табулирование записано в %s (%s)\n", fname,
           mode == 2 ? "дописано в конец" : "файл перезаписан");
}

/* ================= ЗАДАНИЕ 3. Структура "поезд" в файл ================= */

typedef struct
{
    int   num;            /* номер поезда */
    int   arr_h, arr_m;   /* время прибытия */
    int   dep_h, dep_m;   /* время отбытия */
    char  dir[50];        /* направление (без пробелов!) */
    float distance;       /* расстояние, км */
    float speed;          /* средняя скорость, км/ч */
} Train;

/* Очистка буфера ввода перед fgets */
void flush_in(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Ввод одной записи. Направление вводится без пробелов:
   вместо "Санкт Петербург" - "Санкт_Петербург", иначе %s при чтении
   оборвёт строку на первом пробеле */
void input_train(Train *tr)
{
    printf("Номер поезда: ");
    scanf("%d", &tr->num);
    printf("Время прибытия (ч м): ");
    scanf("%d %d", &tr->arr_h, &tr->arr_m);
    printf("Время отбытия (ч м): ");
    scanf("%d %d", &tr->dep_h, &tr->dep_m);
    flush_in();
    printf("Направление (без пробелов, например Москва_Южная): ");
    gets(tr->dir);   /* scanf("%s", tr->dir) - эквивалентно */
    printf("Расстояние, км: ");
    scanf("%f", &tr->distance);
    printf("Средняя скорость, км/ч: ");
    scanf("%f", &tr->speed);
}

/* Печать шапки таблицы и одной записи на экран */
void put_train(Train tr)
{
    printf("| %6d | %02d:%02d | %02d:%02d | %-20s | %8.1f | %8.1f |\n",
           tr.num, tr.arr_h, tr.arr_m, tr.dep_h, tr.dep_m,
           tr.dir, tr.distance, tr.speed);
}

/* Запись одной структуры в файл:
   поля через пробел, в конце записи '\n' (требование методички, п.3).
   Формат строки подобран так, чтобы её можно было прочитать обратно
   теми же спецификаторами: %d %d:%d %d:%d %s %f %f */
void save_train(FILE *fp, Train tr)
{
    fprintf(fp, "%d %d:%d %d:%d %s %.1f %.1f\n",
            tr.num, tr.arr_h, tr.arr_m, tr.dep_h, tr.dep_m,
            tr.dir, tr.distance, tr.speed);
}

void z3(void)
{
    FILE *fp;
    Train trains[10];
    int n, i, mode;
    char c;

    do
    {
        printf("Сколько записей ввести (5..10)? ");
        scanf("%d", &n);
    } while (n < 5 || n > 10);

    for (i = 0; i < n; i++)
    {
        printf("\nЗапись %d из %d:\n", i + 1, n);
        input_train(&trains[i]);
    }

    printf("1 - запись в новый файл, 2 - дозапись в существующий: ");
    scanf("%d", &mode);
    if (mode == 2)
        fp = fopen("poezd.txt", "a");
    else
        fp = fopen("poezd.txt", "w");

    if (fp == NULL)
    {
        printf("Не удалось открыть файл poezd.txt\n");
        return;
    }

    /* запись массива структур в файл */
    for (i = 0; i < n; i++)
        save_train(fp, trains[i]);
    fclose(fp);
    printf("Записи сохранены в poezd.txt\n");

    /* контрольное чтение файла обратно - убедиться, что всё записалось */
    printf("Показать содержимое poezd.txt? (y/n): ");
    scanf(" %c", &c);
    if (c == 'y' || c == 'Y')
    {
        fp = fopen("poezd.txt", "r");
        if (fp == NULL)
        {
            printf("Файл не найден\n");
            return;
        }
        printf("\nСодержимое файла:\n");
        while ((c = fgetc(fp)) != EOF)
            putchar(c);
        fclose(fp);
    }
}

int main()
{
    int k = 0;
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    while (k != 5)
    {
        printf("\n1 - Задание 1 (number.txt: запись/дозапись/показ)\n");
        printf("2 - Задание 2 (temp.txt: табулирование функции)\n");
        printf("3 - Задание 3 (poezd.txt: записи о поездах)\n");
        printf("4 - Показать все файлы\n");
        printf("5 - Выход\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &k) != 1)
            break;

        switch (k)
        {
            case 1:
                printf("1 - записать цифру 7 (режим w)\n");
                printf("2 - дописать 12,56 (режим a)\n");
                printf("3 - показать файл\n");
                printf("Ваш выбор: ");
                scanf("%d", &k);
                if (k == 1)      z1_write();
                else if (k == 2) z1_append();
                else if (k == 3) z1_show();
                break;
            case 2: z2(); break;
            case 3: z3(); break;
            case 4:
                z1_show();
                printf("\n--- temp.txt ---\n");
                {
                    FILE *fp = fopen("temp.txt", "r");
                    if (fp)
                    {
                        int ch;
                        while ((ch = fgetc(fp)) != EOF) putchar(ch);
                        fclose(fp);
                    }
                    else printf("(не создан)\n");
                }
                printf("\n--- poezd.txt ---\n");
                {
                    FILE *fp = fopen("poezd.txt", "r");
                    if (fp)
                    {
                        int ch;
                        while ((ch = fgetc(fp)) != EOF) putchar(ch);
                        fclose(fp);
                    }
                    else printf("(не создан)\n");
                }
                break;
            case 5: printf("Выход\n"); break;
            default: printf("Нет такого пункта\n");
        }
    }
    return 0;
}
