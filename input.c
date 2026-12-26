#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "queue.h"
#include "input.h"

int fill_queue(Queue *q) {
    char *ost;
    char *cur;
    printf("Введите числа через пробел: ");
    char *v = read_line();
    if (v == NULL) {
        return 0;
    }
    cur = v;

    while (*cur != '\0') {
        while (isspace((unsigned char)*cur)) {
            cur++;
        }
        if (*cur == '\0') {
            break;
        }
        errno = 0;

        long num = strtol(cur, &ost, 10);
        if (cur == ost) {
            printf("Ошибка, введите посдледовательность чисел\n");
            free_queue(q);
            free(v);
            return 0;
        }

        if (*ost != '\0' && !isspace((unsigned char)*ost)) {
            printf("Ошибка, введите посдледовательность чисел\n");
            free_queue(q);
            free(v);
            return 0;
        }

        if (errno == ERANGE || num < INT_MIN || num > INT_MAX) {
            printf("Ошибка: число выходит за пределы int\n");
            free_queue(q);
            free(v);
            return 0;
        }

        enqueue(q, (int)num);

        cur = ost;
    }
    free(v);
    return 1;
}



char *read_line(void) {

    char *inp = (char *)malloc(READLINE_SIZE);

    if (inp == NULL) {
        return NULL;
    }

    int i = 0;
    int size = READLINE_SIZE;

    while (1) {

        int c = getchar();

        if (c == '\n' || c == EOF) {
            break;
        }

        if (i >= size - 1) {

            size *= 2;

            char *t = realloc(inp, size);

            if (t == NULL) {
                free(inp);
                return NULL;
            }

            inp = t;
        }

        inp[i] = (char)c;
        i++;
    }

    inp[i] = '\0';

    return inp;
}