#include "lib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char command[256];
    printf("Программа №1 (Линковка при компиляции)\n");
    printf("Введите '1 A B e' (интеграл) или '2 A B' (простые числа).\n");
    printf("Введите 'q' для выхода.\n\n");

    while (1) {
        printf("> ");
        if (!fgets(command, sizeof(command), stdin))
            break;

        command[strcspn(command, "\n")] = '\0';
        if (strcmp(command, "q") == 0)
            break;

        int type;
        if (sscanf(command, "%d", &type) != 1)
            continue;

        if (type == 1) {
            float A, B, e;
            if (sscanf(command, "%d %f %f %f", &type, &A, &B, &e) == 4) {
                float res = SinIntegral_Rect(A, B, e);
                printf("Результат (метод прямоугольников): %f\n", res);
            } else {
                printf("Неверные аргументы для функции 1.\n");
            }
        } else if (type == 2) {
            int A, B;
            if (sscanf(command, "%d %d %d", &type, &A, &B) == 3) {
                int res = PrimeCount_Naive(A, B);
                printf("Результат (наивный алгоритм): %d\n", res);
            } else {
                printf("Неверные аргументы для функции 2.\n");
            }
        } else {
            printf("Неизвестная команда.\n");
        }
    }
    return 0;
}