#include <stdio.h>
#include <stddef.h>
#include "queue.h"

void save_res(char *filename, Queue *q, Queue *p) {
    FILE *file = fopen(filename, "w");
    Node *cur1 = q->head;
    Node *cur2 = p->head;
    fprintf(file, "Исходная очередь:\n");
    while (cur1 != NULL) {
        fprintf(file, "%d ", cur1->val);
        cur1 = cur1->next;
    }
    fprintf(file, "\n");
    fprintf(file, "Отсортированная очередь:\n");
    while (cur2 != NULL) {
        fprintf(file, "%d ", cur2->val);
        cur2 = cur2->next;
    }
    fclose(file);
}

void display_file(const char *filename) {
    
}