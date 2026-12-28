#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "queue.h"
#include "file.h"

void save_res(char *filename, Queue *q, Queue *p, Queue *g) {
    FILE *file = fopen(filename, "w");

    fprintf(file, "Исходная очередь:\n");
    Queue temp1;
    Queue temp2;
    Queue temp3;
    init_queue(&temp1);
    init_queue(&temp2);
    init_queue(&temp3);

    while (is_empty(q) != 1) {
        int x = dequeue(q);
        enqueue(&temp1, x);
        fprintf(file, "%d ", x);
    }
    while (is_empty(&temp1) != 1) {
        int y = dequeue(&temp1);
        enqueue(q, y);
    }

    fprintf(file, "\n");
    fprintf(file, "Отсортированная очередь(выбором):\n");

    while (is_empty(p) != 1) {
        int k = dequeue(p);
        enqueue(&temp2, k);
        fprintf(file, "%d ", k);
    }
    while (is_empty(&temp2) != 1) {
        int t = dequeue(&temp2);
        enqueue(p, t);
    }

    fprintf(file, "\n");
    fprintf(file, "Отсортированная очередь(Хоара):\n");

    while (is_empty(g) != 1) {
        int f = dequeue(g);
        enqueue(&temp3, f);
        fprintf(file, "%d ", f);
    }
    while (is_empty(&temp3) != 1) {
        int e = dequeue(&temp3);
        enqueue(g, e);
    }

    fprintf(file, "\n");
    fclose(file);
}

char *read_file(char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        return NULL;
    }

    int size = READFILE_SIZE;
    int c = fgetc(file);
    char *text = (char *)malloc(size);
    int i = 0;

    while (c != EOF) {
        if (i + 1 >= size) {
            size *= 2;
            text = realloc(text, size);
        }

        text[i] = (char)c;
        i++;
        c = fgetc(file);
    }

    text[i] = '\0';
    fclose(file);

    return text;
}

static int check_numbers(char *line, int *count, int check_sort) {
    char *ptr = line;
    int previous = 0;
    int amount = 0;

    while (*ptr != '\0') {
        while (isspace((unsigned char)*ptr)) {
            ptr++;
        }

        if (*ptr == '\0') {
            break;
        }

        errno = 0;
        char *end;
        long number = strtol(ptr, &end, 10);

        if (ptr == end || errno == ERANGE ||
            number < INT_MIN || number > INT_MAX) {
            return 0;
        }

        if (*end != '\0' && !isspace((unsigned char)*end)) {
            return 0;
        }

        if (check_sort && amount > 0 && number < previous) {
            return 0;
        }

        previous = (int)number;
        amount++;
        ptr = end;
    }

    *count = amount;
    return amount > 0;
}

char *read_results(char *filename) {
    const char *headers[3] = {
        "Исходная очередь:",
        "Отсортированная очередь(выбором):",
        "Отсортированная очередь(Хоара):"
    };

    char *text = read_file(filename);

    if (text == NULL) {
        return NULL;
    }

    char *ptr = text;
    int original_count = 0;

    for (int i = 0; i < 3; i++) {
        char *end = strchr(ptr, '\n');

        if (end == NULL) {
            free(text);
            return NULL;
        }

        *end = '\0';

        int length = (int)strlen(ptr);
        int has_cr = length > 0 && ptr[length - 1] == '\r';

        if (has_cr) {
            ptr[length - 1] = '\0';
        }

        int header_ok = strcmp(ptr, headers[i]) == 0;

        if (has_cr) {
            ptr[length - 1] = '\r';
        }

        *end = '\n';

        if (!header_ok) {
            free(text);
            return NULL;
        }

        ptr = end + 1;
        end = strchr(ptr, '\n');

        if (end != NULL) {
            *end = '\0';
        }

        int count;
        if (!check_numbers(ptr, &count, i != 0)) {
            free(text);
            return NULL;
        }

        if (i == 0) {
            original_count = count;
        }
        else if (count != original_count) {
            free(text);
            return NULL;
        }

        if (end == NULL) {
            if (i != 2) {
                free(text);
                return NULL;
            }
            ptr += strlen(ptr);
        }
        else {
            *end = '\n';
            ptr = end + 1;
        }
    }

    while (*ptr != '\0' && isspace((unsigned char)*ptr)) {
        ptr++;
    }

    if (*ptr != '\0') {
        free(text);
        return NULL;
    }

    return text;
}
