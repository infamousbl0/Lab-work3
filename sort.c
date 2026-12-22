#include "queue.h"
#include <stdlib.h>
#include <stdio.h>

Queue select_sort(Queue *q) {
    Queue temp;
    Queue sorted;
    init_queue(&temp);
    init_queue(&sorted);
    while (is_empty(q) != 1) {
        int min = dequeue(q);
        while (is_empty(q) != 1) {
            int x = dequeue(q);
            if (x < min) {
                enqueue(&temp, min);
                min = x;
            }
            else {
                enqueue(&temp, x);
            }
        }
        enqueue(&sorted, min);
        while (is_empty(&temp) != 1) {
            int k = dequeue(&temp);
            enqueue(q, k);
        }
    }
    return sorted;
}

void move_queue(Queue *q, Queue *temp) {
    while (is_empty(q) != 1) {
        enqueue(temp, dequeue(q)); 
    }
}

Queue quick_sort(Queue *q) {
    Queue sorted;
    Queue l;
    Queue r;
    Queue equal;

    init_queue(&sorted);
    init_queue(&l);
    init_queue(&r);
    init_queue(&equal);

    if (is_empty(q)) {
        return sorted;
    }

    int pivot = dequeue(q);
    enqueue(&equal, pivot);

    while (is_empty(q) != 1) {
        int x = dequeue(q);

        if (x < pivot) {
            enqueue(&l, x);
        }
        else if (x > pivot) {
            enqueue(&r, x);
        }
        else {
            enqueue(&equal, x);
        }
    }

    Queue sorted_l = quick_sort(&l);
    Queue sorted_r = quick_sort(&r);

    move_queue(&sorted_l, &sorted);
    move_queue(&equal, &sorted);
    move_queue(&sorted_r, &sorted);

    return sorted;
}