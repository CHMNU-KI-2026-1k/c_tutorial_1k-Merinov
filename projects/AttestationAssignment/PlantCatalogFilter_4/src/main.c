#include <stdio.h>
#include <string.h>

#define MAX_REC 100
#define MAX_STR 81

typedef struct {
    char name[MAX_STR];
    char species[MAX_STR];
    double height;
} Plant;

void trim_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';
    }
}

void clear_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int read_str(char *buf, int size, const char *prompt) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        clear_stdin();
    }
    return 1;
}

int filter_by_species(const Plant *src, int n, const char *target, Plant *dst) {
    int i, count = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(src[i].species, target) == 0) {
            dst[count++] = src[i];
        }
    }
    return count;
}

void sort_by_height(Plant *arr, int n) {
    int i, j;
    Plant key;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j].height > key.height) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void print_plants(const Plant *arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%s | %s | %.2f\n", arr[i].name, arr[i].species, arr[i].height);
    }
}

int main(void) {
    Plant plants[MAX_REC];
    Plant selected[MAX_REC];
    char target[MAX_STR];
    int n, i, m;

    printf("Введіть кількість записів (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_REC) {
        printf("Некоректна кількість записів.\n");
        return 1;
    }
    clear_stdin();

    for (i = 0; i < n; i++) {
        printf("\nЗапис %d:\n", i + 1);
        if (!read_str(plants[i].name, MAX_STR, "  Назва: ") ||
            !read_str(plants[i].species, MAX_STR, "  Вид: ")) {
            printf("Помилка введення.\n");
            return 1;
        }
        printf("  Висота: ");
        if (scanf("%lf", &plants[i].height) != 1 || plants[i].height < 0) {
            printf("Некоректна висота.\n");
            return 1;
        }
        clear_stdin();
    }

    if (!read_str(target, MAX_STR, "\nВведіть вид для відбору: ")) {
        printf("Помилка введення.\n");
        return 1;
    }

    m = filter_by_species(plants, n, target, selected);
    if (m == 0) {
        printf("Рослин виду '%s' не знайдено.\n", target);
        return 0;
    }

    sort_by_height(selected, m);
    printf("\nВідібрані рослини (відсортовані за висотою):\n");
    print_plants(selected, m);

    return 0;
}
