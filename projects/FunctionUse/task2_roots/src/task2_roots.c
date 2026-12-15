#include <stdio.h>
#include <math.h>
#include <windows.h>

#define MAX_ITER 10000

double f(double x)   { return pow(2.0, x) + 5.0 * x - 3.0; }
double df(double x)  { return pow(2.0, x) * log(2.0) + 5.0; }
double d2f(double x) { return pow(2.0, x) * log(2.0) * log(2.0); }

double phi(double x)  { return (3.0 - pow(2.0, x)) / 5.0; }
double dphi(double x) { return -pow(2.0, x) * log(2.0) / 5.0; }

typedef struct {
    double root;
    int iterations;
} Result;

Result bisection(double (*func)(double), double a, double b, double eps)
{
    Result r = {0.0, 0};
    double x = a;

    while (fabs(b - a) > eps && r.iterations < MAX_ITER) {
        x = (a + b) / 2.0;
        if (func(a) * func(x) < 0.0)
            b = x;
        else
            a = x;
        r.iterations++;
    }
    r.root = (a + b) / 2.0;
    return r;
}

Result simple_iteration(double (*g)(double), double x0, double q, double eps)
{
    Result r = {x0, 0};
    double x_prev = x0, x = x0;

    do {
        x_prev = x;
        x = g(x_prev);
        r.iterations++;
    } while (q / (1.0 - q) * fabs(x - x_prev) > eps && r.iterations < MAX_ITER);

    r.root = x;
    return r;
}

Result chord_method(double (*func)(double), double c, double x0, double eps)
{
    Result r = {x0, 0};
    double x = x0, x_next;

    do {
        x_next = x - func(x) * (c - x) / (func(c) - func(x));
        r.iterations++;
        if (fabs(x_next - x) <= eps) {
            x = x_next;
            break;
        }
        x = x_next;
    } while (r.iterations < MAX_ITER);

    r.root = x;
    return r;
}

Result newton_method(double (*func)(double), double (*dfunc)(double), double x0, double eps)
{
    Result r = {x0, 0};
    double x = x0, x_next;

    do {
        x_next = x - func(x) / dfunc(x);
        r.iterations++;
        if (fabs(x_next - x) <= eps) {
            x = x_next;
            break;
        }
        x = x_next;
    } while (r.iterations < MAX_ITER);

    r.root = x;
    return r;
}

Result secant_method(double (*func)(double), double x0, double x1, double eps)
{
    Result r = {x1, 0};
    double xa = x0, xb = x1, xc;

    do {
        double denom = func(xb) - func(xa);
        if (denom == 0.0)
            break;
        xc = xb - func(xb) * (xb - xa) / denom;
        r.iterations++;
        xa = xb;
        xb = xc;
    } while (fabs(xb - xa) > eps && r.iterations < MAX_ITER);

    r.root = xb;
    return r;
}

void localize_roots(double (*func)(double), double from, double to, double step)
{
    printf("Табулювання f(x) на [%g, %g] з кроком %g:\n", from, to, step);
    printf("    x        f(x)\n");
    for (double x = from; x <= to + 1e-12; x += step)
        printf("%7.2f  %10.5f\n", x, func(x));

    printf("\nІнтервали зі зміною знака:\n");
    for (double x = from; x < to - 1e-12; x += step) {
        if (func(x) * func(x + step) < 0.0)
            printf("  [%g, %g]: f(%g) = %.5f, f(%g) = %.5f\n",
                   x, x + step, x, func(x), x + step, func(x + step));
    }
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

static void print_row(const char *name, Result r, double ref)
{
    print_name(name, 22);
    printf(" %-16.10f %-10d %-12.3e %-12.3e\n", r.root, r.iterations, fabs(r.root - ref), fabs(f(r.root)));
}

int main(void)
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	
    printf("Варіант 13: 2^x + 5x - 3 = 0\n\n");

    localize_roots(f, -2.0, 2.0, 0.25);

    double a = 0.25, b = 0.5;
    printf("\nf'(x) = 2^x*ln2 + 5 > 0 при всіх x, тому корінь єдиний.\n");
    printf("Область локалізації: [%g, %g]  (f(a) = %.5f < 0, f(b) = %.5f > 0)\n", a, b, f(a), f(b));
    printf("f''(x) = 2^x*ln^2(2) > 0, f(b)*f''(b) > 0: нерухомий кінець для хорд та початок для Ньютона x0 = b.\n");

    double q = fmax(fabs(dphi(a)), fabs(dphi(b)));
    printf("Проста ітерація: phi(x) = (3 - 2^x)/5, q = max|phi'(x)| = %.5f < 1 - збігається.\n\n", q);

    double ref = bisection(f, a, b, 1e-15).root;
    printf("Еталонне значення кореня: x* = %.12f\n\n", ref);

    double eps_list[] = {1e-2, 1e-4, 1e-6};

    for (int k = 0; k < 3; k++) {
        double eps = eps_list[k];
        Result rb = bisection(f, a, b, eps);
        Result ri = simple_iteration(phi, (a + b) / 2.0, q, eps);
        Result rc = chord_method(f, b, a, eps);
        Result rn = newton_method(f, df, b, eps);
        Result rs = secant_method(f, a, b, eps);

        printf("==== eps = %g ====\n", eps);
        print_name("Метод", 22);
        printf(" %-16s %-10s %-12s %-12s\n", "Корінь", "Ітерацій", "|x - x*|", "|f(x)|");
        print_row("Бісекції", rb, ref);
        print_row("Простої ітерації", ri, ref);
        print_row("Хорд", rc, ref);
        print_row("Дотичних (Ньютона)", rn, ref);
        print_row("Січних", rs, ref);
        printf("\n");
    }

    printf("Натисніть Enter для виходу...");
    getchar();
    return 0;
}
