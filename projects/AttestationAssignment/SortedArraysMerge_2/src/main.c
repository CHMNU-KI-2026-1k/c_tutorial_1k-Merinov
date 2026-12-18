#include <stdio.h>

#define MAX_N 100

int read_size(const char *prompt) {
    int n;
    printf("%s", prompt);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_N) {
        return -1;
    }
    return n;
}

int read_array(int *arr, int n) {
    int *p = arr;
    while (p < arr + n) {
        if (scanf("%d", p) != 1) {
            return 0;
        }
        p++;
    }
    return 1;
}

void print_array(const int *arr, int n) {
    const int *p;
    for (p = arr; p < arr + n; p++) {
        printf("%d ", *p);
    }
    printf("\n");
}

void sort_array(int *arr, int n) {
    int i, j, tmp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

void merge_arrays(const int *a, int na, const int *b, int nb, int *res) {
    const int *pa = a;
    const int *pb = b;
    int *pr = res;

    while (pa < a + na && pb < b + nb) {
        if (*pa <= *pb) {
            *pr++ = *pa++;
        } else {
            *pr++ = *pb++;
        }
    }
    while (pa < a + na) {
        *pr++ = *pa++;
    }
    while (pb < b + nb) {
        *pr++ = *pb++;
    }
}

int main(void) {
    int a[MAX_N], b[MAX_N], c[2 * MAX_N];
    int na, nb;

    na = read_size("Введіть розмір першого масиву (1-100): ");
    if (na == -1) {
        printf("Некоректний розмір.\n");
        return 1;
    }
    printf("Введіть %d цілих чисел для першого масиву: ", na);
    if (!read_array(a, na)) {
        printf("Некоректне введення.\n");
        return 1;
    }

    nb = read_size("Введіть розмір другого масиву (1-100): ");
    if (nb == -1) {
        printf("Некоректний розмір.\n");
        return 1;
    }
    printf("Введіть %d цілих чисел для другого масиву: ", nb);
    if (!read_array(b, nb)) {
        printf("Некоректне введення.\n");
        return 1;
    }

    sort_array(a, na);
    sort_array(b, nb);

    printf("Перший відсортований масив:  ");
    print_array(a, na);
    printf("Другий відсортований масив:  ");
    print_array(b, nb);

    merge_arrays(a, na, b, nb, c);

    printf("Об'єднаний масив:            ");
    print_array(c, na + nb);

    return 0;
}
