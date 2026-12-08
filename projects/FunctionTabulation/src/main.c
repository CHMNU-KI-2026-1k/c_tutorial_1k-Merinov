#include "../include/methods.h"
//Мерінов Андрій

//y = f(x), варіант 13
const double kALimit = -5; //ліміти змінної х
const double kBLimit = 5;
const double kHStep = 0.1;

//z = f(x, y), варіант 13
const double kXaLimit = -1; //ліміти змінної х
const double kXbLimit = 1;
const double kHxStep = 0.1;
const double kYcLimit = -1; //ліміти змінної у
const double kYdLimit = 1;
const double kHyStep = 0.1;
const int kColumnsInBlock = 7; //скільки стовпців таблиці вміщується у ширину екрана

int main()
{
	SetConsoleOutputCP(65001); //щоб українські літери виводились у консолі

	//кількість точок: (b - a) / h + 1, round щоб прибрати похибку ділення
	int points_count = (int)round((kBLimit - kALimit) / kHStep) + 1;
	int points_count_x = (int)round((kXbLimit - kXaLimit) / kHxStep) + 1;
	int points_count_y = (int)round((kYdLimit - kYcLimit) / kHyStep) + 1;

	//табуляція функції однієї змінної
	double max_y = 0, min_y = 0; //перше значення запише i == 0
	double x_of_max_y = 0, x_of_min_y = 0;

	printf("Табуляція функції y = f(x)\n");
	printf("Крок h = %.1f, x від %.0f до %.0f, точок: %d\n\n", kHStep, kALimit, kBLimit, points_count);
	printf("%-5s %-8s %12s\n", "i", "x", "y");

	for (int i = 0; i < points_count; i++)
	{
		double x = kALimit + i * kHStep; //не x += h, щоб не накопичувалась похибка
		double y;

		if (x <= -3)
		{
			y = 1.0 / (2 * x - 3);
		}
		else if (x <= 3)
		{
			y = fabs(2 * x + 1);
		}
		else
		{
			y = 1.0 / (3 - x);
		}

		if (i == 0 || y > max_y)
		{
			max_y = y;
			x_of_max_y = x;
		}
		if (i == 0 || y < min_y)
		{
			min_y = y;
			x_of_min_y = x;
		}

		printf("%-5d %-8.2f %12.6f\n", i + 1, x, y);
	}

	printf("\nМаксимум y = %f при x = %.2f\n", max_y, x_of_max_y);
	printf("Мінімум y = %f при x = %.2f\n", min_y, x_of_min_y);

	//табуляція функції двох змінних
	double max_z = 0, min_z = 0;
	double x_of_max_z = 0, y_of_max_z = 0, x_of_min_z = 0, y_of_min_z = 0;

	printf("\n\nТабуляція функції z = x^2 + y^2 - 1\n");
	printf("Кроки hx = %.1f, hy = %.1f, точок: %d\n\n", kHxStep, kHyStep, points_count_x * points_count_y);

	//таблиця виводиться блоками по kColumnsInBlock стовпців, щоб рядок не переносився
	for (int first_column = 0; first_column < points_count_x; first_column += kColumnsInBlock)
	{
		int last_column = first_column + kColumnsInBlock; //не включно
		if (last_column > points_count_x) last_column = points_count_x;

		printf("%-6s", "Y\\X");
		for (int i = first_column; i < last_column; i++)
		{
			printf("%6.1f", kXaLimit + i * kHxStep);
		}
		printf("\n");

		for (int j = 0; j < points_count_y; j++)
		{
			double y = kYcLimit + j * kHyStep;

			printf("%-6.1f", y);
			for (int i = first_column; i < last_column; i++)
			{
				double x = kXaLimit + i * kHxStep;
				double z = x * x + y * y - 1;

				if (fabs(z) < 1e-9) z = 0; //щоб не виводилось -0.00 через похибку

				if ((i == 0 && j == 0) || z > max_z)
				{
					max_z = z;
					x_of_max_z = x;
					y_of_max_z = y;
				}
				if ((i == 0 && j == 0) || z < min_z)
				{
					min_z = z;
					x_of_min_z = x;
					y_of_min_z = y;
				}

				printf("%6.2f", z);
			}
			printf("\n");
		}
		printf("\n");
	}

	printf("Максимум z = %f при (x = %.1f, y = %.1f)\n", max_z, x_of_max_z, y_of_max_z);
	printf("Мінімум z = %f при (x = %.1f, y = %.1f)\n", min_z, x_of_min_z, y_of_min_z);

	printf("\n"); getch();

	return 0;
}