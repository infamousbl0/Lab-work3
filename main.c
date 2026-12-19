#include <stdio.h>
#include "queue.h"
#include "sort.h"
#include "input.h"
#include <stdlib.h>
#include "file.h"
#include <locale.h>
#include <windows.h>



int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");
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
    Queue d = select_sort(&q0);
    Queue g = quick_sort(&q1);
    save_res("res.txt", &q_c, &d, &g);
    free_queue(&q);
    free_queue(&q_c);
    free_queue(&q0);
    free_queue(&q1);
    free_queue(&d);
    free_queue(&g);
}
