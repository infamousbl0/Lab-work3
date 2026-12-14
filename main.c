#include <stdio.h>
#include "queue.h"
#include "sort.h"
#include "input.h"
#include <stdlib.h>
#include "file.h"



int main(void) {
    Queue q = {0};
    Queue p = {0};
    read_and_fill_queue(&q);
    read_and_fill_queue(&p);
    Queue d = select_sort(&q);
    quick_sort(&p);
    save_res("res.txt", &d, &p);
}
