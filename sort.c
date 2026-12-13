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

void swap(Queue *q, Node *node1, Node *node2) {
    if (q == NULL || node1 == NULL || node2 == NULL || node1 == node2) {
        return;
    }

    Node *pred1 = NULL;
    Node *pred2 = NULL;
    Node *cur = q->head;

    while (cur != NULL) {
        if (cur->next == node1) {
            pred1 = cur;
        }

        if (cur->next == node2) {
            pred2 = cur;
        }

        cur = cur->next;
    }

    int found1 = (q->head == node1 || pred1 != NULL);
    int found2 = (q->head == node2 || pred2 != NULL);

    if (!found1 || !found2) {
        return;
    }

    Node *dop1 = node1->next;
    Node *dop2 = node2->next;

    if (node1->next == node2) {
        if (pred1 != NULL) {
            pred1->next = node2;
        }
        else {
            q->head = node2;
        }

        node2->next = node1;
        node1->next = dop2;
    }
    else if (node2->next == node1) {
        if (pred2 != NULL) {
            pred2->next = node1;
        }
        else {
            q->head = node1;
        }

        node1->next = node2;
        node2->next = dop1;
    }
    else {
        if (pred1 != NULL) {
            pred1->next = node2;
        }
        else {
            q->head = node2;
        }

        if (pred2 != NULL) {
            pred2->next = node1;
        }
        else {
            q->head = node1;
        }

        node1->next = dop2;
        node2->next = dop1;
    }

    if (q->tail == node1) {
        q->tail = node2;
    }
    else if (q->tail == node2) {
        q->tail = node1;
    }
}

int count_nodes(Queue *q) {
    int cnt = 0;
    Node *cur = q->head;
    while (cur != NULL) {
        cur = cur->next;
        cnt = cnt + 1;
    }
    return cnt;
}


void select_sort(Queue *q) {
    Node *cur = q->head;

    while (cur != NULL) {
        Node *m = min(cur);
        swap(q, cur, m);

        if (m == cur) {
            cur = cur->next;
        }
        else {
            cur = m->next;
        }
    }
}

void quick_sort_array(Node **arr, int l, int r) {
    int i = l;
    int j = r;
    int pivo = arr[(l + r) / 2]->val;
    while (i <= j) {

        while (arr[i]->val < pivot) {
            i++;
        }

        while (arr[j]->val > pivot) {
            j--;
        }

        if (i <= j) {
            i++;
            j--;
        }
    }
}

void quick_sort(Queue *q) {
    n = count_nodes(q)
    Node **arr = (Node **)malloc(n * sizeof(Node *));
    Node *cur = q->head;
    for (int i = 0, i<n, i++) {
        arr[i] = cur;
        cur = cur->next;
    }

}