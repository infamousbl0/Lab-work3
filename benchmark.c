#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <direct.h>

#define NOMINMAX
#include <windows.h>

#include "queue.h"
#include "sort.h"
#include "file.h"
#include "benchmark.h"

#define REPEATS 10
#define TEST_COUNT 20

void copy_queue(Queue *q, Queue *p) {
    Queue temp;
    init_queue(&temp);
    init_queue(p);

    while (is_empty(q) != 1) {
        int x = dequeue(q);
        enqueue(&temp, x);
        enqueue(p, x);
    }

    while (is_empty(&temp) != 1) {
        int x = dequeue(&temp);
        enqueue(q, x);
    }
}

int load_queue(char *name, Queue *q) {
    char *text = read_file(name);

    if (text == NULL) {
        return 0;
    }

    init_queue(q);

    char *ptr = text;

    while (*ptr != '\0') {
        char *end;
        long x = strtol(ptr, &end, 10);

        if (ptr == end) {
            ptr++;
            continue;
        }

        enqueue(q, (int)x);
        ptr = end;
    }

    free(text);
    return 1;
}

double measure_select(Queue *q, LARGE_INTEGER *frequency) {
    LARGE_INTEGER start;
    LARGE_INTEGER end;

    QueryPerformanceCounter(&start);
    Queue p = select_sort(q);
    QueryPerformanceCounter(&end);

    double time = (double)(end.QuadPart - start.QuadPart)
                  / frequency->QuadPart;

    free_queue(&p);

    return time;
}

double measure_quick(Queue *q, LARGE_INTEGER *frequency) {
    LARGE_INTEGER start;
    LARGE_INTEGER end;

    QueryPerformanceCounter(&start);
    Queue p = quick_sort(q);
    QueryPerformanceCounter(&end);

    double time = (double)(end.QuadPart - start.QuadPart)
                  / frequency->QuadPart;

    free_queue(&p);

    return time;
}

void create_tests(void) {
    int sizes[TEST_COUNT] = {
        100, 200, 300, 400, 500,
        600, 700, 800, 900, 1000,
        1500, 2000, 2500, 3000, 3500,
        4000, 4500, 5000, 7500, 10000
    };

    _mkdir("tests");

    srand((unsigned)time(NULL));

    for (int i = 0; i < TEST_COUNT; i++) {
        char name[50];
        sprintf(name, "tests/test%d.txt", sizes[i]);

        FILE *file = fopen(name, "r");

        if (file != NULL) {
            fclose(file);
            continue;
        }

        file = fopen(name, "w");

        if (file == NULL) {
            continue;
        }

        for (int j = 0; j < sizes[i]; j++) {
            int x = rand() % 20001 - 10000;
            fprintf(file, "%d ", x);
        }

        fclose(file);
    }
}

void run_benchmark(void) {
    int sizes[TEST_COUNT] = {
        100, 200, 300, 400, 500,
        600, 700, 800, 900, 1000,
        1500, 2000, 2500, 3000, 3500,
        4000, 4500, 5000, 7500, 10000
    };

    create_tests();

    FILE *file = fopen("benchmark.csv", "w");

    if (file == NULL) {
        return;
    }

    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);

    fprintf(file, "n;repeat;selection_seconds;quick_seconds\n");

    for (int i = 0; i < TEST_COUNT; i++) {
        char name[50];

        sprintf(name, "tests/test%d.txt", sizes[i]);

        Queue q0;

        if (load_queue(name, &q0) == 0) {
            continue;
        }

        for (int j = 0; j < REPEATS; j++) {
            Queue q1;
            Queue q2;

            copy_queue(&q0, &q1);
            copy_queue(&q0, &q2);

            double time1;
            double time2;

            if (j % 2 == 0) {
                time1 = measure_select(&q1, &frequency);
                time2 = measure_quick(&q2, &frequency);
            }
            else {
                time2 = measure_quick(&q2, &frequency);
                time1 = measure_select(&q1, &frequency);
            }

            fprintf(file, "%d;%d;%.10f;%.10f\n",
                    sizes[i], j + 1, time1, time2);

            free_queue(&q1);
            free_queue(&q2);
        }

        free_queue(&q0);
    }

    fclose(file);
}