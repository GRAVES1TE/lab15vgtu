#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>

#define MAX_SIZE 20

int main(void) {
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");

    double a[MAX_SIZE][MAX_SIZE];
    int rows, cols;

    printf("Введите количество строк (1..%d): ", MAX_SIZE);
    if (scanf("%d", &rows) != 1 || rows < 1 || rows > MAX_SIZE) {
        printf("Ошибка ввода количества строк.\n");
        return 1;
    }

    printf("Введите количество столбцов (1..%d): ", MAX_SIZE);
    if (scanf("%d", &cols) != 1 || cols < 1 || cols > MAX_SIZE) {
        printf("Ошибка ввода количества столбцов.\n");
        return 1;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            a[i][j] = (double)(i + j);
        }
    }

    printf("\nМассив %d x %d:\n", rows, cols);
    printf("     ");
    for (int j = 0; j < cols; j++) {
        printf("%7d", j);
    }
    printf("\n");

    for (int i = 0; i < rows; i++) {
        printf("%4d|", i);
        for (int j = 0; j < cols; j++) {
            printf("%7.2lf", a[i][j]);
        }
        printf("\n");
    }

    printf("\nПравый верхний угол a[0][%d] = %.2lf\n", cols - 1, a[0][cols - 1]);
    printf("Левый нижний угол a[%d][0] = %.2lf\n", rows - 1, a[rows - 1][0]);

    int r;
    printf("\nВведите номер строки для поиска минимума (0..%d): ", rows - 1);
    if (scanf("%d", &r) != 1 || r < 0 || r >= rows) {
        printf("Ошибка ввода номера строки.\n");
        return 1;
    }

    double min_row = a[r][0];
    for (int j = 1; j < cols; j++) {
        if (a[r][j] < min_row) {
            min_row = a[r][j];
        }
    }
    printf("Минимальный элемент в строке %d: %.2lf\n", r, min_row);

    int c;
    printf("Введите номер столбца для поиска максимума (0..%d): ", cols - 1);
    if (scanf("%d", &c) != 1 || c < 0 || c >= cols) {
        printf("Ошибка ввода номера столбца.\n");
        return 1;
    }

    double max_col = a[0][c];
    for (int i = 1; i < rows; i++) {
        if (a[i][c] > max_col) {
            max_col = a[i][c];
        }
    }
    printf("Максимальный элемент в столбце %d: %.2lf\n", c, max_col);

    double val;
    printf("Введите значение для поиска на главной диагонали: ");
    if (scanf("%lf", &val) != 1) {
        printf("Ошибка ввода значения.\n");
        return 1;
    }

    int diag_len = (rows < cols) ? rows : cols;
    int found = 0;
    for (int i = 0; i < diag_len; i++) {
        if (fabs(a[i][i] - val) < 1e-9) {
            printf("Значение %.2lf найдено на главной диагонали в позиции [%d][%d]\n", val, i, i);
            found = 1;
        }
    }
    if (!found) {
        printf("Значение %.2lf на главной диагонали не найдено.\n", val);
    }

    return 0;
}
