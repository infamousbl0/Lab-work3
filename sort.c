#include "queue.h"
#include <stdlib.h>

void swap(Node *node1, Node *node2) {
    int dop = node1->val;
    node1->val = node2->val;
    node2->val = dop;
}

Node *min(Node *st) {
    Node *min_el = st;
    Node *cur = st;
    while (cur != NULL) {
        if (cur->val < min_el->val) {
            min_el = cur;
        }
        cur = cur->next;
    }
    return min_el;
}

void select_sort(Queue *q) {
    Node *cur = q->head;
    Node *m = min(q->head);
    while (cur != NULL) {
        m = min(cur);
        swap(m, cur);
        cur = cur->next;
    } 
}
