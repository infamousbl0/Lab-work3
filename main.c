#include <stdio.h>
#include "queue.h"
#include "sort.h"
#include "input.h"
#include <stdlib.h>
#include "file.h"
#include <locale.h>
#include <windows.h>
#include <string.h>
#include <time.h>
#include "benchmark.h"


int main(int argc, char *argv[]) {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");
    
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        char *text = read_file(argv[2]);

        if (text == NULL) {
            printf("Ошибка чтения файла\n");
            return 1;
        }

        printf("%s", text);
        free(text);
        return 0;
    }
    if (argc == 2 && strcmp(argv[1], "--benchmark") == 0) {
        run_benchmark();
        return 0;
    }


    Queue q = {0};
    Queue q_c = {0};
    Queue q0 = {0};
    Queue q1 = {0};
    fill_queue(&q);
    while (is_empty(&q) != 1) {
        int x = dequeue(&q);
        enqueue(&q_c, x);
        enqueue(&q0, x);
        enqueue(&q1, x);
    }

    LARGE_INTEGER frequency;
    LARGE_INTEGER start_select, end_select;
    LARGE_INTEGER start_quick, end_quick;

    QueryPerformanceFrequency(&frequency);

    QueryPerformanceCounter(&start_select);
    Queue d = select_sort(&q0);
    QueryPerformanceCounter(&end_select);

    QueryPerformanceCounter(&start_quick);
    Queue g = quick_sort(&q1);
    QueryPerformanceCounter(&end_quick);

    double time_select = (double)(end_select.QuadPart - start_select.QuadPart)
                        / frequency.QuadPart;

    double time_quick = (double)(end_quick.QuadPart - start_quick.QuadPart)
                        / frequency.QuadPart;

    printf("Время Selection Sort: %.10f секунд\n", time_select);
    printf("Время Quick Sort: %.10f секунд\n", time_quick);

    save_res("res.txt", &q_c, &d, &g);
    free_queue(&q);
    free_queue(&q_c);
    free_queue(&q0);
    free_queue(&q1);
    free_queue(&d);
    free_queue(&g);
}
