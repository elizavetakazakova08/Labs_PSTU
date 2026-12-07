
#include <stdio.h>
#include <stdlib.h>

#define MAXLINE 255

// Формирование файла
void createFile() {
    FILE *f = fopen("F1.txt", "w");
    if (f == NULL) {
        printf("Ошибка создания файла!");
        exit(1);
    }

    fputs("Первая строка\n", f);
    fputs("Вторая строка\n", f);
    fputs("Третья строка\n", f);
    fputs("Четвертая строка\n", f);
    fputs("Пятая строка\n", f);
    fputs("Шестая строка\n", f);
    fputs("Седьмая строка\n", f);
    fputs("Восьмая строка\n", f);
    fputs("Девятая строка\n", f);
    fputs("Десятая строка\n", f);

    fclose(f);
}

// Печать файла
void printFile(const char *name) {
    FILE *f = fopen(name, "r");
    char buf[MAXLINE];

    if (f == NULL) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    while (fgets(buf, MAXLINE, f) != NULL) {
        printf("%s", buf);
    }

    fclose(f);
}

// Копирование четных строк
void copyFile() {
    FILE *in = fopen("F1.txt", "r");
    FILE *out = fopen("F2.txt", "w");
    char buf[MAXLINE];
    int n = 0;

    if (in == NULL || out == NULL) {
        printf("Ошибка открытия файла!\n");
        exit(1);
    }

    while (fgets(buf, MAXLINE, in) != NULL) {
        n++;
        if (n % 2 == 0) {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);
}

// Подсчет размера файла
long fileSize(const char *name) {
    FILE *f = fopen(name, "rb");

    if (f == NULL) {
        printf("Ошибка открытия файла!\n");
        return -1;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);

    fclose(f);
    return size;
}

int main() {
    createFile();
    copyFile();

    printf("Содержимое файла F1:\n");
    printFile("F1.txt");

    printf("\nСодержимое файла F2:\n");
    printFile("F2.txt");

    printf("\n\nРазмер файла F1: %ld байт\n",
           fileSize("F1.txt"));
    printf("Размер файла F2: %ld байт\n",
           fileSize("F2.txt"));

    return 0;
}
