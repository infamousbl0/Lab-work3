#include <stdio.h>
#include "queue.h"
#include "sort.h"
#include "input.h"
#include <stdlib.h>



int main(void) {
    Queue q = {0};
    Queue p = {0};
    read_and_fill_queue(&q);
    read_and_fill_queue(&p);
    Queue d = select_sort(&q);
    quick_sort(&p);

    Node *cur1 = d.head;
    Node *cur2 = p.head;
    while (cur1 != NULL) {
        printf("%d\n", cur1->val);
        cur1 = cur1->next;
    }
    while (cur2 != NULL) {
        printf("%d\n", cur2->val);
        cur2 = cur2->next;
    }
    return 0;
}
