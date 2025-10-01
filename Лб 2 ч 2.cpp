#include <stdio.h>
#include <locale.h>
#include <time.h>
#include <stdlib.h>

void shell(int* items, int count);
void qs(int* items, int left, int right);
int compare(const void* a, const void* b);

int main(void) {
    setlocale(LC_ALL, "rus");
    int N = 5000;
    srand(time(NULL)); // Добавляем инициализацию генератора случайных чисел

    int* arr1 = (int*)malloc(N * sizeof(int));
    int* arr2 = (int*)malloc(N * sizeof(int));
    int* arr3 = (int*)malloc(N * sizeof(int));
    int* arr4 = (int*)malloc(N * sizeof(int)); // Новый массив для случайных чисел

    int* shell_arr1 = (int*)malloc(N * sizeof(int));
    int* shell_arr2 = (int*)malloc(N * sizeof(int));
    int* shell_arr3 = (int*)malloc(N * sizeof(int));
    int* shell_arr4 = (int*)malloc(N * sizeof(int)); // Для Shell сортировки

    int* qs_arr1 = (int*)malloc(N * sizeof(int));
    int* qs_arr2 = (int*)malloc(N * sizeof(int));
    int* qs_arr3 = (int*)malloc(N * sizeof(int));
    int* qs_arr4 = (int*)malloc(N * sizeof(int)); // Для быстрой сортировки

    int* std_arr1 = (int*)malloc(N * sizeof(int));
    int* std_arr2 = (int*)malloc(N * sizeof(int));
    int* std_arr3 = (int*)malloc(N * sizeof(int));
    int* std_arr4 = (int*)malloc(N * sizeof(int)); // Для стандартной qsort

    // Заполнение первых трех массивов (как в оригинале)
    for (int i = 0; i < N; i++) {
        arr1[i] = i + 1;
        arr2[i] = N - i;
    }

    int middle = (N + 1) / 2;
    for (int i = 0; i < middle; i++) {
        arr3[i] = i + 1;
    }
    for (int i = middle; i < N; i++) {
        arr3[i] = N - i;
    }

    // Заполнение четвертого массива случайными числами от 1 до 100
    for (int i = 0; i < N; i++) {
        arr4[i] = rand() % 100 + 1;
    }

    // Копирование во все рабочие массивы
    for (int i = 0; i < N; i++) {
        shell_arr1[i] = arr1[i];
        shell_arr2[i] = arr2[i];
        shell_arr3[i] = arr3[i];
        shell_arr4[i] = arr4[i]; // Копируем случайный массив

        qs_arr1[i] = arr1[i];
        qs_arr2[i] = arr2[i];
        qs_arr3[i] = arr3[i];
        qs_arr4[i] = arr4[i]; // Копируем случайный массив

        std_arr1[i] = arr1[i];
        std_arr2[i] = arr2[i];
        std_arr3[i] = arr3[i];
        std_arr4[i] = arr4[i]; // Копируем случайный массив
    }

    clock_t start, end;
    double time_spent;

    printf("Сортировка Шелла:\n");

    start = clock();
    shell(shell_arr1, N);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Возрастающий массив: %.4f сек. \n", time_spent);

    start = clock();
    shell(shell_arr2, N);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Убывающий массив: %.4f сек.\n", time_spent);

    start = clock();
    shell(shell_arr3, N);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Пилообразный массив: %.4f сек. \n", time_spent);

    start = clock();
    shell(shell_arr4, N); // Сортировка случайного массива
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Случайный массив: %.4f сек. \n", time_spent);

    printf("\nБыстрая сортировка (реализация):\n");

    start = clock();
    qs(qs_arr1, 0, N - 1);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Возрастающий массив: %.4f сек. \n", time_spent);

    start = clock();
    qs(qs_arr2, 0, N - 1);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Убывающий массив: %.4f сек.\n", time_spent);

    start = clock();
    qs(qs_arr3, 0, N - 1);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Пилообразный массив: %.4f сек.\n", time_spent);

    start = clock();
    qs(qs_arr4, 0, N - 1); // Сортировка случайного массива
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Случайный массив: %.4f сек.\n", time_spent);

    printf("\nСтандартная быстрая сортировка (qsort):\n");

    start = clock();
    qsort(std_arr1, N, sizeof(int), compare);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Возрастающий массив: %.4f сек.\n", time_spent);

    start = clock();
    qsort(std_arr2, N, sizeof(int), compare);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Убывающий массив: %.4f сек. \n", time_spent);

    start = clock();
    qsort(std_arr3, N, sizeof(int), compare);
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Пилообразный массив: %.4f сек.\n", time_spent);

    start = clock();
    qsort(std_arr4, N, sizeof(int), compare); // Сортировка случайного массива
    end = clock();
    time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("- Случайный массив: %.4f сек.\n", time_spent);

    // Освобождение памяти для новых массивов
    free(arr4);
    free(shell_arr4);
    free(qs_arr4);
    free(std_arr4);

    free(arr1);
    free(arr2);
    free(arr3);
    free(shell_arr1);
    free(shell_arr2);
    free(shell_arr3);
    free(qs_arr1);
    free(qs_arr2);
    free(qs_arr3);
    free(std_arr1);
    free(std_arr2);
    free(std_arr3);

    return 0;
}

// Функции shell, qs и compare остаются без изменений
int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

void shell(int* items, int count) {
    int i, j, gap, k;
    int x, a[5];
    a[0] = 9; a[1] = 5; a[2] = 3; a[3] = 2; a[4] = 1;
    for (k = 0; k < 5; k++) {
        gap = a[k];
        for (i = gap; i < count; ++i) {
            x = items[i];
            for (j = i - gap; (x < items[j]) && (j >= 0); j = j - gap)
                items[j + gap] = items[j];
            items[j + gap] = x;
        }
    }
}

void qs(int* items, int left, int right) {
    int i, j;
    int x, y;
    i = left; j = right;
    x = items[(left + right) / 2];
    do {
        while ((items[i] < x) && (i < right)) i++;
        while ((x < items[j]) && (j > left)) j--;
        if (i <= j) {
            y = items[i];
            items[i] = items[j];
            items[j] = y;
            i++; j--;
        }
    } while (i <= j);
    if (left < j) qs(items, left, j);
    if (i < right) qs(items, i, right);
}