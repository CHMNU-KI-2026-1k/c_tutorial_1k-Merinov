#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REC 100
#define MAX_STR 81
#define LINE_BUF 256

typedef struct {
    char name[MAX_STR];
    char species[MAX_STR];
    double height;
} Plant;

void trim_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

int parse_plant_line(char *line, Plant *p) {
    char *tok;
    char *endptr;

    tok = strtok(line, ";");
    if (tok == NULL || tok[0] == '\0' || strlen(tok) >= MAX_STR) {
        return 0;
    }
    strcpy(p->name, tok);

    tok = strtok(NULL, ";");
    if (tok == NULL || tok[0] == '\0' || strlen(tok) >= MAX_STR) {
        return 0;
    }
    strcpy(p->species, tok);

    tok = strtok(NULL, ";");
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    p->height = strtod(tok, &endptr);
    if (endptr == tok || *endptr != '\0' || p->height < 0) {
        return 0;
    }

    if (strtok(NULL, ";") != NULL) {
        return 0;
    }

    return 1;
}

int read_plants_from_file(const char *filename, Plant *arr, int max_n) {
    FILE *fp = fopen(filename, "r");
    char buf[LINE_BUF];
    int count = 0, line_no = 0;

    if (fp == NULL) {
        return -1;
    }

    while (fgets(buf, sizeof(buf), fp) != NULL) {
        line_no++;
        trim_newline(buf);
        if (buf[0] == '\0') {
            continue;
        }
        if (count >= max_n) {
            printf("Досягнуто ліміт записів (%d), решту рядків пропущено.\n", max_n);
            break;
        }
        if (!parse_plant_line(buf, &arr[count])) {
            printf("Пропуск некоректного запису у рядку %d.\n", line_no);
            continue;
        }
        count++;
    }

    fclose(fp);
    return count;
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

int write_plants_to_file(const char *filename, const Plant *arr, int n) {
    FILE *fp = fopen(filename, "w");
    int i;

    if (fp == NULL) {
        return 0;
    }

    for (i = 0; i < n; i++) {
        fprintf(fp, "%s;%s;%.2f\n", arr[i].name, arr[i].species, arr[i].height);
    }
    fprintf(fp, "%d\n", n);

    fclose(fp);
    return 1;
}

int main(void) {
    Plant plants[MAX_REC];
    Plant selected[MAX_REC];
    char target[MAX_STR];
    int n, m;

    n = read_plants_from_file("input.txt", plants, MAX_REC);
    if (n == -1) {
        printf("Не вдалося відкрити файл input.txt.\n");
        return 1;
    }
    if (n == 0) {
        printf("У файлі input.txt немає коректних записів.\n");
        return 0;
    }

    printf("Введіть вид для відбору: ");
    if (fgets(target, sizeof(target), stdin) == NULL) {
        printf("Помилка введення.\n");
        return 1;
    }
    trim_newline(target);

    m = filter_by_species(plants, n, target, selected);
    if (m == 0) {
        printf("Рослин виду '%s' не знайдено.\n", target);
    } else {
        sort_by_height(selected, m);
    }

    if (!write_plants_to_file("output.txt", selected, m)) {
        printf("Не вдалося відкрити файл output.txt для запису.\n");
        return 1;
    }

    printf("Готово. Відібрано та записано в output.txt записів: %d\n", m);
    return 0;
}
