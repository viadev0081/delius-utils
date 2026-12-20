#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

int is_number(const char * text) {
    char * end;

    errno = 0;
    strtod(text, &end);

    return 
        text != end &&
        *end == '\0' &&
        errno != ERANGE
    ;
}

int main(int argc, char * argv[]) {
    int i;
    const char * file_name = "input.txt";
    FILE * file = fopen(file_name, "w");

    if (argc < 2) {
        puts("Использование: ./arglog -s <строка> -n <число> ...<любые слова и числа>...");
        return 2;
    }

    if (file == NULL) {
        printf("ошибка при создании файла");
        return 1;
    }

    if (strcmp(argv[1], "-s") != 0 && strcmp(argv[1], "-n") != 0) {
        puts("Первый параметр -s или -n\n");
        return 2;
    }

    printf("Число аргументов: %d\n", argc);
    fprintf(file, "Число аргументов: %d\n", argc);

    for (i = 0; i < argc; i++) {
        if (is_number(argv[i])) {
            printf("Отброшенный аргумент %d: %s (было введено число)\n", i, argv[i]);
            fprintf(file, "Отброшенный аргумент %d: %s (было введено число)\n", i, argv[i]);
        }
        else {
            printf("Аргумент %d: %s\n", i, argv[i]);
            fprintf(file, "Аргумент %d: %s\n", i, argv[i]);
        }
    }

    fclose(file);
    return 0;
}
