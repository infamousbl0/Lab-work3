#pragma once

#include "queue.h"
#include <windows.h>

#define REPEATS 10
#define TEST_COUNT 28

void copy_queue(Queue *q, Queue *p);
int load_queue(char *name, Queue *q);
double measure_select(Queue *q, LARGE_INTEGER *frequency);
double measure_quick(Queue *q, LARGE_INTEGER *frequency);
void create_tests(void);
void run_benchmark(void);
