typedef struct Node {
    int val;
    struct Node *next;
} Node;

typedef struct Queue {
    struct Node *head;
    struct Node *tail;
} Queue;

void init_queue(Queue *q);
void enqueue(Queue *q, int new_val);
int dequeue(Queue *q);
int is_empty(Queue *q);
void free_queue(Queue *q);