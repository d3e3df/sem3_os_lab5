#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef float (*SinIntegralFunc)(float, float, float);
typedef int (*PrimeCountFunc)(int, int);

int main() {
    void* handle = dlopen("./libdynamic_lib.so", RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "Ошибка загрузки библиотеки: %s\n", dlerror());
        return 1;
    }

    SinIntegralFunc sin_rect =
        (SinIntegralFunc)dlsym(handle, "SinIntegral_Rect");
    SinIntegralFunc sin_trap =
        (SinIntegralFunc)dlsym(handle, "SinIntegral_Trapezoid");
    PrimeCountFunc prime_naive =
        (PrimeCountFunc)dlsym(handle, "PrimeCount_Naive");
    PrimeCountFunc prime_sieve =
        (PrimeCountFunc)dlsym(handle, "PrimeCount_Sieve");

    if (!sin_rect || !sin_trap || !prime_naive || !prime_sieve) {
        fprintf(stderr, "Ошибка поиска функций в библиотеке\n");
        dlclose(handle);
        return 1;
    }

    SinIntegralFunc current_sin = sin_rect;
    PrimeCountFunc current_prime = prime_naive;
    int use_rlz_1 = 1;

    char command[256];
    printf("Программа №2 (Динамическая загрузка)\n");
    printf("Команды:\n");
    printf("  0           - переключить реализацию (1 <-> 2)\n");
    printf("  1 A B e     - вычислить интеграл\n");
    printf("  2 A B       - подсчитать простые числа\n");
    printf("  q           - выход\n\n");

    while (1) {
        printf("> ");
        if (!fgets(command, sizeof(command), stdin))
            break;
        command[strcspn(command, "\n")] = 0;
        if (strcmp(command, "q") == 0)
            break;

        int type;
        if (sscanf(command, "%d", &type) != 1)
            continue;

        if (type == 0) {
            use_rlz_1 = !use_rlz_1;
            if (use_rlz_1) {
                current_sin = sin_rect;
                current_prime = prime_naive;
                printf("[Переключено на Реализацию 1]\n");
            } else {
                current_sin = sin_trap;
                current_prime = prime_sieve;
                printf("[Переключено на Реализацию 2]\n");
            }
        } else if (type == 1) {
            float A, B, e;
            if (sscanf(command, "%d %f %f %f", &type, &A, &B, &e) == 4) {
                float res = current_sin(A, B, e);
                printf("Результат интеграла: %f\n", res);
            } else {
                printf("Неверные аргументы для функции 1.\n");
            }
        } else if (type == 2) {
            int A, B;
            if (sscanf(command, "%d %d %d", &type, &A, &B) == 3) {
                int res = current_prime(A, B);
                printf("Результат подсчета простых: %d\n", res);
            } else {
                printf("Неверные аргументы для функции 2.\n");
            }
        } else {
            printf("Неизвестная команда.\n");
        }
    }

    dlclose(handle);
    return 0;
}