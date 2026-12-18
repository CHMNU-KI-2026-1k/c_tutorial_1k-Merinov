#include <stdio.h>
#include <math.h>

int calc_expr(double x, double y, double *res) {
    if (fabs(x) < 1e-12) {
        return 0;
    }
    *res = sin(x) / x + cos(y);
    return 1;
}

int main(void) {
    double x, y, z;

    printf("Введіть x та y (кути в радіанах): ");
    if (scanf("%lf %lf", &x, &y) != 2) {
        printf("Некоректне введення.\n");
        return 1;
    }

    if (!calc_expr(x, y, &z)) {
        printf("Недопустимий аргумент: x не може дорівнювати 0 (ділення на нуль).\n");
        return 1;
    }

    printf("z = %.6f\n", z);
    return 0;
}
