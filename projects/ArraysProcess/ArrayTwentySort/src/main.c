#include <stdio.h>

int main() {
    double a[20], temp;

    printf("Введіть 20 елементів масиву:\n");

    for (int i = 0; i < 20; i++)
        scanf("%lf", &a[i]);

    for (int i = 0; i < 19; i++)
        for (int j = i + 1; j < 20; j++)
            if (a[i] < a[j]) {
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }

    printf("Відсортований масив:\n");

    for (int i = 0; i < 20; i++)
        printf("%.2lf ", a[i]);

    return 0;
}
