#include <stdio.h>
#include "queue.h"
#include "sort.h"
#include <stdlib.h>

int main(void) {
    Queue *q;
    init_queue(q);
    enqueue(q, 15);
    enqueue(q, 7);
    enqueue(q, 23);
    enqueue(q, 4);
    select_sort(q);
    Node *cur = q->head;
    while (cur != NULL) {
        printf("%d\n", cur->val);
        cur = cur->next;
    }
    free_queue(q);
    return 0;

}
