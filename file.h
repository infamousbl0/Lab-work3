#pragma once

#include "queue.h"

void save_res(char *filename, Queue *q, Queue *p, Queue *g);
char *read_file(char *filename);
char *read_results(char *filename);

#define READFILE_SIZE 128