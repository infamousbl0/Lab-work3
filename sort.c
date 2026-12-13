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

int count_nodes(Queue *q) {
    Node *cur = q->head;
    int cnt = 0;
    while (cur != NULL) {
        cnt = cnt + 1;
        cur = cur->next;
    }
    return cnt;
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

static void quick_sort_array(Node **arr, int left, int right) {
    int i = left;
    int j = right;
    int pivot = arr[left + (right - left) / 2]->val;

    while (i <= j) {
        while (arr[i]->val < pivot) {
            ++i;
        }
        while (arr[j]->val > pivot) {
            --j;
        }

        if (i <= j) {
            Node *temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            ++i;
            --j;
        }
    }

    if (left < j) {
        quick_sort_array(arr, left, j);
    }
    if (i < right) {
        quick_sort_array(arr, i, right);
    }
}

void quick_sort(Queue *q) {
    if (q == NULL || q->head == NULL) {
        return;
    }

    int n = 0;
    for (Node *cur = q->head; cur != NULL; cur = cur->next) {
        ++n;
    }

    if (n < 2) {
        return;
    }

    Node **arr = malloc((size_t)n * sizeof(*arr));
    if (arr == NULL) {
        return;
    }

    Node *cur = q->head;
    for (int k = 0; k < n; ++k) {
        arr[k] = cur;
        cur = cur->next;
    }

    quick_sort_array(arr, 0, n - 1);

    q->head = arr[0];
    for (int k = 0; k < n - 1; ++k) {
        arr[k]->next = arr[k + 1];
    }
    arr[n - 1]->next = NULL;
    q->tail = arr[n - 1];

    free(arr);
}