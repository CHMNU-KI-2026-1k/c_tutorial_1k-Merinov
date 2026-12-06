#include <stdio.h>
#include <math.h>
#include <conio.h>
//досить мало бібліотек для окремого include

const double kALimit = 0.2; //ліміти умовної змінної х
const double kBLimit = 1;

const double kEpsAccuracy = 0.0001;
const int kCoefficientK = 10; //вибраний самостійно
const int kNumberN = 5; //n з таблиці 2.3, варіант 13

double h_step;
int terms_count; //скільки членів ряду взято для заданої точності

double SetPrecision(int decimal_number, double number)
{
	if (decimal_number < 0)
	{
		fprintf(stderr, "Invalid Input");
		return number;
	}

	double function_decimal_number = pow(10, decimal_number);
	double result_number = round(number * function_decimal_number) / function_decimal_number;

	return result_number;
}

double FunctionExact(double x)
{
	return 0.5 * log(x);
}

double SeriesByN(double x, int n)
{
	double t = (x - 1) / (x + 1);
	double t_square = t * t;
	double power = t; //t^(2n+1), для n = 0 це просто t
	double sum = 0;

	for (int i = 0; i <= n; i++)
	{
		sum += power / (2 * i + 1);
		power *= t_square;
	}

	return sum;
}

double SeriesByEps(double x, double eps)
{
	double t = (x - 1) / (x + 1);
	double t_square = t * t;
	double power = t;
	double sum = 0;
	double term;
	int i = 0;

	do
	{
		term = power / (2 * i + 1);
		sum += term;
		power *= t_square;
		i++;
	} while (fabs(term) >= eps);

	terms_count = i;

	return sum;
}

int main()
{
	h_step = (kBLimit - kALimit) / (kCoefficientK - 1);

	double max_error_n = 0;
	double max_error_eps = 0;

	printf("h = %f\n\n", h_step);
	printf("%-4s %-8s %-11s %-11s %-11s %-11s %-11s %s\n", "i", "x", "f(x)", "S(n)", "S(eps)", "err(n)", "err(eps)", "terms");

	for (int i = 0; i < kCoefficientK; i++)
	{
		double x = kALimit + i * h_step;

		double exact = FunctionExact(x);
		double sum_n = SeriesByN(x, kNumberN);
		double sum_eps = SeriesByEps(x, kEpsAccuracy);

		double error_n = fabs(exact - sum_n);
		double error_eps = fabs(exact - sum_eps);

		if (error_n > max_error_n) max_error_n = error_n;
		if (error_eps > max_error_eps) max_error_eps = error_eps;

		printf("%-4d %-8.4f %-11.6f %-11.6f %-11.6f %-11.6f %-11.6f %d\n",
			i + 1, SetPrecision(4, x), exact, sum_n, sum_eps, error_n, error_eps, terms_count);
	}

	printf("\nmax err(n)   = %f\n", max_error_n);
	printf("max err(eps) = %f (eps = %f)\n", max_error_eps, kEpsAccuracy);

	printf("\n"); getch();

	return 0;
}
