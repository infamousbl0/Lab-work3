#pragma once

#include "queue.h"

Node *min(Node *st);
Queue select_sort(Queue *q);
Queue quick_sort(Queue *q);
void move_queue(Queue *q, Queue *temp);
