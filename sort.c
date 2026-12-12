#include "queue.h"
#include <stdlib.h>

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

Queue select_sort(Queue *q) {
    Queue done;
    done.tail = NULL;
    done.head = NULL;
    while (q->head != NULL) {
        Node *cur = q->head;
        Node *m = min(q->head);
        enqueue(&done, m->val);
        if (m == q->head) {
            q->head = m->next;
            if (q->head == NULL) {
                q->tail = NULL;
            }
        }
        else {
            while (cur->next != m) {
                cur = cur->next;
            }
            cur->next = m->next;
            if (q->tail == m) {
                q->tail = cur;
            }
        }
        free(m);
    }
    return done;
}