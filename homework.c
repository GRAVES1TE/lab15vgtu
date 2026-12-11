#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define GAMES 22

int main(void) {
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    int goals[2][GAMES];
    int choice;

    printf("1 - ввод, 2 - случайно: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Ошибка.\n");
        return 1;
    }

    if (choice == 1) {
        for (int i = 0; i < GAMES; i++) {
            printf("Матч %2d: ", i + 1);
            if (scanf("%d %d", &goals[0][i], &goals[1][i]) != 2 || goals[0][i] < 0 || goals[1][i] < 0) {
                printf("Ошибка.\n");
                return 1;
            }
        }
    } else {
        for (int i = 0; i < GAMES; i++) {
            goals[0][i] = rand() % 6;
            goals[1][i] = rand() % 6;
        }
    }

    int total_points = 0;
    printf("\nМатч | Забито | Пропущено | Исход     | Очки\n");
    printf("-----+--------+-----------+-----------+-----\n");

    for (int i = 0; i < GAMES; i++) {
        int scored = goals[0][i];
        int conceded = goals[1][i];
        int pts;
        const char *result;

        if (scored > conceded) {
            pts = 3;
            result = "Выигрыш";
        } else if (scored == conceded) {
            pts = 1;
            result = "Ничья";
        } else {
            pts = 0;
            result = "Проигрыш";
        }

        total_points += pts;
        printf("%4d | %6d | %9d | %-9s | %4d\n", i + 1, scored, conceded, result, pts);
    }

    printf("\nОбщее количество очков за %d игры: %d\n", GAMES, total_points);

    return 0;
}
