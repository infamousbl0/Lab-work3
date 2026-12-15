#include "queue.h"
#include <stdlib.h>

Queue select_sort(Queue *q) {
    if (is_empty(q) != 1) {
        int min = dequeue(q);
        Queue temp;
        Queue sorted;
        init_queue(&temp);
        init_queue(&sorted);
        while (is_empty(q) != 1) {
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
            if (is_empty(q) != 1) {
                min = dequeue(q);
            }
        }
        return sorted;
    }
    else {
        puts("Вы пытаетесь отсортировать пустую очередь");
        return *q;
    }
}