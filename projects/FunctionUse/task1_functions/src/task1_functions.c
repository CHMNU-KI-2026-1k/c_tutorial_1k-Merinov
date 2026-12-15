#include <stdio.h>
#include <ctype.h>
#include <windows.h>

int prefix_equal_ignore_case(const char *a, const char *b, int n)
{
    for (int i = 0; i < n; i++) {
        if (a[i] == '\0' || b[i] == '\0')
            return a[i] == b[i];
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
    }
    return 1;
}

int main(void)
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

    printf("Порівняння префіксів без урахування регістру (варіант 13):\n\n");
    printf("\"Programming\" і \"PROGram\", n = 4: %d\n", prefix_equal_ignore_case("Programming", "PROGram", 4));
    printf("\"Programming\" і \"PROGram\", n = 7: %d\n", prefix_equal_ignore_case("Programming", "PROGram", 7));
    printf("\"Hello\" і \"help\", n = 3: %d\n", prefix_equal_ignore_case("Hello", "help", 3));
    printf("\"Hello\" і \"help\", n = 4: %d\n", prefix_equal_ignore_case("Hello", "help", 4));

    printf("\nНатисніть Enter для виходу...");
    getchar();
    return 0;
}
