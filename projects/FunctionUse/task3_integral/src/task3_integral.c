#include <stdio.h>
#include <math.h>
#include <windows.h>

#define NMAX (1L << 31)

typedef struct {
    double value;
    long   n;
    double runge;
} Result;

static double f(double x) { return exp(x / 2.0) * sin(4.0 * x); }
static double F(double x) { return exp(x / 2.0) * (0.5 * sin(4.0 * x) - 4.0 * cos(4.0 * x)) / 16.25; }

static double mid_sum(double a, double b, long n)
{
    double h = (b - a) / (double)n;
    double s = 0.0;

    for (long i = 0; i < n; i++)
        s += f(a + ((double)i + 0.5) * h);
    return s * h;
}

Result rect_left(double a, double b, double eps)
{
    Result r;
    long n = 1;
    double I = (b - a) * f(a);
    double err;

    do {
        double In = (I + mid_sum(a, b, n)) / 2.0;
        err = fabs(In - I) / 1.0;
        I = In;
        n *= 2;
    } while (err >= eps && n < NMAX);

    r.value = I; r.n = n; r.runge = err;
    return r;
}

Result rect_right(double a, double b, double eps)
{
    Result r;
    long n = 1;
    double I = (b - a) * f(b);
    double err;

    do {
        double In = (I + mid_sum(a, b, n)) / 2.0;
        err = fabs(In - I) / 1.0;
        I = In;
        n *= 2;
    } while (err >= eps && n < NMAX);

    r.value = I; r.n = n; r.runge = err;
    return r;
}

Result rect_middle(double a, double b, double eps)
{
    Result r;
    long n = 1;
    double I = (b - a) * f((a + b) / 2.0);
    double err;

    do {
        double In = mid_sum(a, b, 2 * n);
        err = fabs(In - I) / 3.0;
        I = In;
        n *= 2;
    } while (err >= eps && n < NMAX);

    r.value = I; r.n = n; r.runge = err;
    return r;
}

Result trapezoid(double a, double b, double eps)
{
    Result r;
    long n = 1;
    double I = (b - a) * (f(a) + f(b)) / 2.0;
    double err;

    do {
        double In = (I + mid_sum(a, b, n)) / 2.0;
        err = fabs(In - I) / 3.0;
        I = In;
        n *= 2;
    } while (err >= eps && n < NMAX);

    r.value = I; r.n = n; r.runge = err;
    return r;
}

Result simpson(double a, double b, double eps)
{
    Result r;
    long n = 1;
    double T = (b - a) * (f(a) + f(b)) / 2.0;
    double S_prev = 0.0, S = 0.0;
    double err = 1e300;
    int first = 1;

    do {
        double T2 = (T + mid_sum(a, b, n)) / 2.0;
        S = (4.0 * T2 - T) / 3.0;
        if (!first)
            err = fabs(S - S_prev) / 15.0;
        first = 0;
        S_prev = S;
        T = T2;
        n *= 2;
    } while (err >= eps && n < NMAX);

    r.value = S; r.n = n; r.runge = err;
    return r;
}

static void print_name(const char *s, int width)
{
    int len = 0;
    for (const char *p = s; *p; p++)
        if (((unsigned char)*p & 0xC0) != 0x80)
            len++;
    printf("%s", s);
    for (int i = len; i < width; i++)
        putchar(' ');
}

static void print_row(const char *name, Result r, double exact)
{
    print_name(name, 24);
    printf(" %-16.10f %-12ld %-12.3e %-12.3e\n", r.value, r.n, r.runge, fabs(r.value - exact));
}

int main(void)
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	
    const double a = 2.0, b = 6.0, eps = 1e-7;
    double exact = F(b) - F(a);

    printf("Варіант 13: інтеграл від 2 до 6 функції e^(x/2) * sin(4x) dx, eps = %g\n", eps);
    printf("Точне значення (формула Ньютона-Лейбніца): %.12f\n\n", exact);

    print_name("Метод", 24);
    printf(" %-16s %-12s %-12s %-12s\n", "Значення", "n", "Рунге", "|I - I_точне|");

    print_row("Лівих прямокутників", rect_left(a, b, eps), exact);
    print_row("Правих прямокутників", rect_right(a, b, eps), exact);
    print_row("Центральних прямокут.", rect_middle(a, b, eps), exact);
    print_row("Трапецій", trapezoid(a, b, eps), exact);
    print_row("Парабол (Сімпсона)", simpson(a, b, eps), exact);

    printf("\nНатисніть Enter для виходу...");
    getchar();
    return 0;
}
