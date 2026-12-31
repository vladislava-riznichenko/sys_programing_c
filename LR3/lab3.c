#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

void Calculations(int *g, int *v, double *c) {
    int sum = *g + *v + (int)(*c);
    int prod = (*g) * (*v) * (int)(*c);
    double trig = cos((double)prod);
    *g = sum;
    *v = prod;
    *c = trig;
}

int sum_of_digits(int n) {
    if (n < 0) {
        n = -n;
    }
    if (n < 10) {
        return n;
    }
    return (n % 10) + sum_of_digits(n / 10);
}

int main() {
    int group = 80;
    int variant = 19;
    double course = 4;

    printf("Початкові значення: група = %d, варіант = %d, курс = %.0f\n", group, variant, course);
    Calculations(&group, &variant, &course);
    printf("Нові значення: група = %d, варіант = %d, курс = %f\n\n", group, variant, course);

    int num;
    printf("Введіть ціле число: ");
    scanf("%d", &num);
    printf("Сума цифр числа %d дорівнює: %d\n\n", num, sum_of_digits(num));

    double arr3[] = {1, 2, (double)group, (double)variant, course};
    printf("Масив до змін: [%.0f %.0f %.0f %.0f %f]\n",
           arr3[0], arr3[1], arr3[2], arr3[3], arr3[4]);

    arr3[0] = 80;
    arr3[1] = 4;
    for (int i = 0; i < 5; i++) {
        arr3[i] += 19;
    }
    printf("Масив після змін: [%.0f %.0f %.0f %.0f %f]\n\n",
           arr3[0], arr3[1], arr3[2], arr3[3], arr3[4]);

    int N;
    printf("Введіть розмір масиву N: ");
    scanf("%d", &N);
    if (N <= 0) {
        return 0;
    }

    int arr[N];
    srand((unsigned int)time(NULL));
    for (int i = 0; i < N; i++) {
        *(arr + i) = rand() % 100;
    }

    printf("=== 1. Початковий масив ===\n");
    for (int i = 0; i < N; i++) {
        printf("Елемент %d: значення = %d | адреса = %p\n", i, *(arr + i), (void *)(arr + i));
    }

    int *min_ptr = arr;
    int *max_ptr = arr;
    for (int i = 1; i < N; i++) {
        int *cur = arr + i;
        if (*cur < *min_ptr) {
            min_ptr = cur;
        }
        if (*cur > *max_ptr) {
            max_ptr = cur;
        }
    }

    printf("\n=== 2. Результати пошуку ===\n");
    printf("Мінімальний елемент: значення = %d | адреса = %p\n", *min_ptr, (void *)min_ptr);
    printf("Максимальний елемент: значення = %d | адреса = %p\n", *max_ptr, (void *)max_ptr);

    int tmp = *min_ptr;
    *min_ptr = *max_ptr;
    *max_ptr = tmp;

    printf("\n=== 3. Результуючий масив після обміну ===\n");
    for (int i = 0; i < N; i++) {
        printf("Елемент %d: значення = %d | адреса = %p\n", i, *(arr + i), (void *)(arr + i));
    }

    return 0;
}
