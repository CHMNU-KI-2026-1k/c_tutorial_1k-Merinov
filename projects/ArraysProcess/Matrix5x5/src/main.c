#include <stdio.h>

int main() {
	double a[5][5], p = 1;
    int count = 0;

    printf("Введіть елементи матриці 5x5:\n");

    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            scanf("%lf", &a[i][j]);

    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (i != j && a[i][j] < 0) {
                p *= a[i][j];
                count++;
            }

    if (count > 0)
        printf("Добуток = %.2lf\n", p);
    else
        printf("Від'ємних елементів поза діагоналлю немає.\n");

    return 0;
}
