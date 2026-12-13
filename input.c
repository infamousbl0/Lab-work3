#include <stdio.h>
#include <stdlib.h>

#include "queue.h"

int read_and_fill_queue(Queue *q) {
    char vvod[100];
    char *ost;
    char *cur;
    puts("Введите числа через пробел: ");
    fgets(vvod, sizeof(vvod), stdin);
    cur = vvod;
    while (*cur != '\0') {
        long num = strtol(cur, &ost, 10);

        if (cur == ost) {
            break;
        }

        enqueue(q, (int)num);

        cur = ost;
    }
    return 1;
}