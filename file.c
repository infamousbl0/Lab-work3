#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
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
    
    fclose(file);
}

char *read_file(char *filename) {
    FILE *file = fopen(filename, "r");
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