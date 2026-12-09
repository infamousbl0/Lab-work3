#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

void init_queue(Queue *q) {
    q->head = NULL;
    q->tail = NULL;
}

void enqueue(Queue *q, int new_val) {
    struct Node *new_el;
    new_el = malloc(sizeof(Node));
    new_el->val = new_val;
    new_el->next = NULL;
    if (q->tail != NULL) {
        (q->tail)->next = new_el;
        q->tail = new_el;
    }
    else {
        q->head = new_el;
        q->tail = new_el;
    }
}

int dequeue(Queue *q) {
    if (q->head != NULL) {
        struct Node *dop;
        int val;
        dop = q->head;
        q->head = (q->head)->next;
        val = dop->val;
        free(dop);
        if (q->head == NULL) {
            q->tail = NULL;
        }
        return val;
    }
    
    else {
        puts("Ошибка, попытка удаления элемента из пустой очереди");
        return -1;
    }
}

int is_empty(Queue *q) {
    if (q->head == NULL && q->tail == NULL) {
        return 1;
    }
    else {
        return 0;
    }
}

void free_queue(Queue *q) {
    while (is_empty(q) != 1) {
        dequeue(q);
    }
}