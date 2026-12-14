#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

typedef struct {
    char name[30];  // наименование
    int d, m, y;    // дата производства
    int mon;        // срок годности в месяцах
    double price;   // цена
    int ser;        // номер серии
} product;

void show(product t);
void end(product t, int* d, int* m, int* y);
int wr(char* f, product* a, int n);
int rd(char* f, product* a, int n);

int main() {
    //текст в программе и в консоли в кодировке 1251
    setlocale(LC_ALL, ".UTF8");

    product a[5] = {
        { "Молоко", 10, 1, 2026, 1, 89.50, 101 },
        { "Хлеб", 20, 5, 2026, 1, 45.00, 102 },
        { "Сыр", 31, 1, 2026, 1, 550.00, 103 },
        { "Сок", 15, 11, 2025, 6, 120.00, 104 },
        { "Печенье", 1, 12, 2025, 9, 210.00, 105 }
    };
    product b[5];
    int i;

    printf("Данные из массива:\n");
    for (i = 0; i < 5; i++) show(a[i]);

    if (wr("products.txt", a, 5) == 1)
        printf("\nЗаписано в файл products.txt\n");
    else {
        printf("Ошибка записи\n");
        return 1;
    }

    if (rd("products.txt", b, 5) == 1) {
        printf("\nДанные из файла:\n");
        for (i = 0; i < 5; i++) show(b[i]);
    }
    else {
        printf("Ошибка чтения\n");
        return 1;
    }

    return 0;
}

//печать наименования и конечной даты применения
void show(product t)
{
    int d, m, y;

    end(t, &d, &m, &y);
    printf("%s, годен до: %02d.%02d.%04d\n", t.name, d, m, y);
}

//конечная дата: к месяцу производства прибавляем срок годности
void end(product t, int* d, int* m, int* y)
{
    int dm[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int k;

    *d = t.d;
    *m = t.m + t.mon;
    *y = t.y + (*m - 1) / 12;
    *m = (*m - 1) % 12 + 1;

    if (*m == 2 && ((*y % 4 == 0 && *y % 100 != 0) || *y % 400 == 0)) k = 29;
    else k = dm[*m - 1];

    if (*d > k) *d = k;
}

//запись в файл
int wr(char* f, product* a, int n)
{
    FILE* out = fopen(f, "wt");
    int i, ok = 1;

    if (out == NULL) return 0;

    for (i = 0; i < n; i++) {
        if (fprintf(out, "%s %d %d %d %d %.2lf %d\n",
            a[i].name, a[i].d, a[i].m, a[i].y,
            a[i].mon, a[i].price, a[i].ser) < 0) {
            ok = 0;
            break;
        }
    }

    if (fclose(out) != 0) ok = 0;

    return ok;
}

//чтение из файла
int rd(char* f, product* a, int n)
{
    FILE* in = fopen(f, "rt");
    int i, ok = 1;

    if (in == NULL) return 0;

    for (i = 0; i < n; i++) {
        if (fscanf(in, "%s %d %d %d %d %lf %d",
            a[i].name, &a[i].d, &a[i].m, &a[i].y,
            &a[i].mon, &a[i].price, &a[i].ser) != 7) {
            ok = 0;
            break;
        }
    }

    if (fclose(in) != 0) ok = 0;

    return ok;
}
