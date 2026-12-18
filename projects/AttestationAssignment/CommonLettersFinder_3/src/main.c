#include <stdio.h>
#include <string.h>

#define BUF_SIZE 256

int is_latin_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

char to_lower_ascii(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return (char)(ch + ('a' - 'A'));
    }
    return ch;
}

void read_line(char *buf, int size, const char *prompt) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else if (len == (size_t)(size - 1)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
}

int find_common_letters(const char *s1, const char *s2, char *out) {
    int used1[26] = {0};
    int used2[26] = {0};
    int i, count = 0;

    for (i = 0; s1[i] != '\0'; i++) {
        if (is_latin_letter(s1[i])) {
            used1[to_lower_ascii(s1[i]) - 'a'] = 1;
        }
    }
    for (i = 0; s2[i] != '\0'; i++) {
        if (is_latin_letter(s2[i])) {
            used2[to_lower_ascii(s2[i]) - 'a'] = 1;
        }
    }
    for (i = 0; i < 26; i++) {
        if (used1[i] && used2[i]) {
            out[count++] = (char)('a' + i);
        }
    }
    out[count] = '\0';
    return count;
}

int main(void) {
    char s1[BUF_SIZE], s2[BUF_SIZE];
    char common[27];

    read_line(s1, BUF_SIZE, "Введіть перший рядок: ");
    read_line(s2, BUF_SIZE, "Введіть другий рядок: ");

    if (find_common_letters(s1, s2, common) == 0) {
        printf("Спільних літер не знайдено.\n");
    } else {
        printf("Спільні літери: %s\n", common);
    }

    return 0;
}
