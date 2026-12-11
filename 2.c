#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 7

void print_matrix(const int m[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%5d", m[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(const int src[SIZE][SIZE], int dst[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            dst[j][i] = src[i][j];
        }
    }
}

int sum_col2_gt10(const int m[SIZE][SIZE]) {
    int sum = 0;
    for (int i = 0; i < SIZE; i++) {
        if (m[i][1] > 10) {
            sum += m[i][1];
        }
    }
    return sum;
}

int sum_row3_le25(const int m[SIZE][SIZE]) {
    int sum = 0;
    for (int j = 0; j < SIZE; j++) {
        if (m[2][j] <= 25) {
            sum += m[2][j];
        }
    }
    return sum;
}

int count_nonzero_row1(const int m[SIZE][SIZE]) {
    int count = 0;
    for (int j = 0; j < SIZE; j++) {
        if (m[0][j] != 0) {
            count++;
        }
    }
    return count;
}

int count_equal_adjacent_pairs(const int m[SIZE][SIZE]) {
    int pairs = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE - 1; j++) {
            if (m[i][j] == m[i][j + 1]) {
                pairs++;
            }
        }
    }
    return pairs;
}

void find_lowest_max(const int m[SIZE][SIZE], int *out_row, int *out_col, int *out_val) {
    int max_val = m[0][0];
    int max_r = 0;
    int max_c = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (m[i][j] >= max_val) {
                max_val = m[i][j];
                max_r = i;
                max_c = j;
            }
        }
    }

    *out_row = max_r;
    *out_col = max_c;
    *out_val = max_val;
}

int main(void) {
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    int matrix[SIZE][SIZE];
    int transposed[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 21 - 10;
        }
    }

    printf("Исходная матрица %dx%d:\n", SIZE, SIZE);
    print_matrix(matrix);

    transpose_matrix(matrix, transposed);
    printf("\nТранспонированная матрица %dx%d:\n", SIZE, SIZE);
    print_matrix(transposed);

    printf("\nСумма элементов 2-го столбца (> 10): %d\n", sum_col2_gt10(matrix));
    printf("Сумма элементов 3-й строки (<= 25): %d\n", sum_row3_le25(matrix));
    printf("Количество ненулевых элементов в 1-й строке: %d\n", count_nonzero_row1(matrix));
    printf("Число пар одинаковых соседних элементов по строкам: %d\n", count_equal_adjacent_pairs(matrix));

    int max_r, max_c, max_val;
    find_lowest_max(matrix, &max_r, &max_c, &max_val);
    printf("Самый нижний максимальный элемент: %d (строка %d, столбец %d)\n", max_val, max_r, max_c);

    return 0;
}
