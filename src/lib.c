#include "lib.h"
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

// Функция 1: Расчет интеграла sin(x)

// Реализация 1: Метод прямоугольников
float SinIntegral_Rect(float A, float B, float e) {
    float sum = 0.0;
    for (float x = A; x < B; x += e) {
        sum += sin(x) * e;
    }
    return sum;
}

// Реализация 2: Метод трапеций
float SinIntegral_Trapezoid(float A, float B, float e) {
    float sum = 0.0;
    for (float x = A; x < B; x += e) {
        sum += (sin(x) + sin(x + e)) / 2.0 * e;
    }
    return sum;
}

// Функция 2: Подсчет простых чисел на отрезке

// Реализация 1: Наивный алгоритм
int PrimeCount_Naive(int A, int B) {
    int count = 0;
    for (int i = A; i <= B; i++) {
        if (i < 2)
            continue;
        bool is_prime = true;
        for (int j = 2; j * j <= i; j++) {
            if (i % j == 0) {
                is_prime = false;
                break;
            }
        }
        if (is_prime)
            count++;
    }
    return count;
}

// Реализация 2: Решето Эратосфена
int PrimeCount_Sieve(int A, int B) {
    if (B < 2)
        return 0;

    bool* sieve = (bool*)malloc((B + 1) * sizeof(bool));
    for (int i = 0; i <= B; i++)
        sieve[i] = true;
    sieve[0] = sieve[1] = false;

    for (int p = 2; p * p <= B; p++) {
        if (sieve[p]) {
            for (int i = p * p; i <= B; i += p) {
                sieve[i] = false;
            }
        }
    }

    int count = 0;
    int start = (A < 2) ? 2 : A;
    for (int i = start; i <= B; i++) {
        if (sieve[i])
            count++;
    }

    free(sieve);
    return count;
}