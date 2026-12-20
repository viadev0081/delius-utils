#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>

typedef enum {
    ENC_UTF8,
    ENC_UTF16LE,
    ENC_ASCII
} encoding;

uint32_t next_utf8_codepoint(const char ** ptr) {
    const uint8_t * s = (const uint8_t *)(*ptr);
    uint32_t codepoint = 0;

    if (s[0] < 0x80) {
        codepoint = s[0];
        *ptr += 1;
    }
    else if ((s[0] & 0xE0) == 0xC0) {
        codepoint = ((s[0] & 0x1F) << 6) | (s[1] & 0x3F);
        *ptr += 2;
    }
    else if ((s[0] & 0xF0) == 0xE0) {
        codepoint = ((s[0] & 0x0F) << 12) |
                    ((s[1] & 0x3F) << 6) |
                    (s[2] & 0x3F);

        *ptr += 3;
    }
    else if ((s[0] & 0xF8) == 0xF0) {
        codepoint = ((s[0] & 0x07) << 18) |
                    ((s[1] & 0x3F) << 12) |
                    ((s[2] & 0x3F) << 6) |
                    (s[3] & 0x3F);

        *ptr += 4;
    }
    else {
        codepoint = '?';
        *ptr += 1;
    }

    return codepoint;
}

int save_with_encoding(
    const char * filename,
    const char * utf8_text,
    encoding enc
) {
    FILE * file = fopen(filename, "wb");
    if (!file) {
        return 0;
    }

    if (enc == ENC_UTF8) {
        fwrite(utf8_text, 1, strlen(utf8_text), file);
    }
    else if (enc == ENC_UTF16LE) {
        uint8_t bom[2] = { 0xFF, 0xFE };
        fwrite(bom, 1, 2, file);

        const char * pointer = utf8_text;
        while (*pointer) {
            uint32_t codepoint = next_utf8_codepoint(&pointer);

            if (codepoint <= 0xFFFF) {
                uint16_t character = (uint16_t)codepoint;
                fwrite(&character, sizeof(uint16_t), 1, file);
            }
            else {
                codepoint -= 0x10000;
                uint16_t high = 0xD800 | ((codepoint >> 10) & 0x3FF);
                uint16_t low  = 0xDC00 | (codepoint & 0x3FF);
                fwrite(&high, sizeof(uint16_t), 1, file);
                fwrite(&low,  sizeof(uint16_t), 1, file);
            }
        }
    }
    else if (enc == ENC_ASCII) {
        const char * pointer = utf8_text;
        while (*pointer) {
            uint32_t codepoint = next_utf8_codepoint(&pointer);
            char character = (codepoint < 0x80) ? (char)codepoint : '?';
            fwrite(&character, 1, 1, file);
        }
    }

    fclose(file);
    return 1;
}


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
    encoding selected_encoding = ENC_UTF8;
    const char * file_name = "input.txt";
    FILE * file = fopen(file_name, "w");

    if (argc < 2) {
        puts("Использование: \n./prog -c <кодировка> -s <строка> -n <число> ...<любые слова и числа>...\n");
        puts("доступные кодировки: utf8, utf16, ascii\n");
        return 2;
    }

    if (file == NULL) {
        printf("ошибка при создании файла");
        return 1;
    }

    if (
        strcmp(argv[1], "-s") != 0 &&
        strcmp(argv[1], "-n") != 0 &&
        strcmp(argv[1], "-c") != 0
    ) {
        puts("Первым аргументом обязательно `-c` - это кодировка в которой файл будет сохранён\n");
        puts("      например ./prog -c utf8\n");
        puts("Доступные кодировки: utf8, utf16, ascii\n");
        puts("Первый параметр -s или -n\n");
        return 2;
    }

    printf("Число аргументов: %d\n", argc);
    fprintf(file, "Число аргументов: %d\n", argc);

    for (i = 0; i < argc; i++) {
        if (save_with_encoding(file_name, argv[i], selected_encoding)) {
            if (is_number(argv[i])) {
                printf("Отброшенный аргумент %d: %s (было введено число)\n", i, argv[i]);
                fprintf(file, "Отброшенный аргумент %d: %s (было введено число)\n", i, argv[i]);
            }
            else {
                printf("Аргумент %d: %s\n", i, argv[i]);
                fprintf(file, "Аргумент %d: %s\n", i, argv[i]);
            }
        }
        else {
            perror("не удалось открыть файл");
            return 1;
        }

        if (strcmp(argv[i], "-c") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Ошибачка: после -c укажите кодировку (utf8, utf16, ascii)\n");
                return 1;
            }

            i++;

            if (strcmp(argv[i], "utf8") == 0) {
                selected_encoding = ENC_UTF8;
            }
            else if (strcmp(argv[i], "utf16") == 0) {
                selected_encoding = ENC_UTF16LE;
            }
            else if (strcmp(argv[i], "ascii") == 0) {
                selected_encoding = ENC_ASCII;
            }
            else {
                fprintf(stderr, "");
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}
