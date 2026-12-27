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

int ask_repeat(void) {
    char answer[128];

    while (1) {
        printf("Повторить программу? (y/n): ");

        if (fgets(answer, sizeof(answer), stdin) == NULL) {
            return 0;
        }

        if (strchr(answer, '\n') == NULL && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            printf("Некорректный ввод. Введите только y или n.\n");
            continue;
        }

        answer[strcspn(answer, "\r\n")] = '\0';

        char *start = answer;

        while (*start == ' ' || *start == '\t') {
            start++;
        }

        char *end = start + strlen(start);

        while (end > start &&
               (end[-1] == ' ' || end[-1] == '\t')) {
            end--;
        }

        *end = '\0';

        if (strcmp(start, "y") == 0 || strcmp(start, "Y") == 0) {
            return 1;
        }

        if (strcmp(start, "n") == 0 || strcmp(start, "N") == 0) {
            return 0;
        }

        printf("Некорректный ввод. Введите только y или n.\n");
    }
}

int main(int argc, char *argv[]) {

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");

    int file_mode = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            file_mode = 1;
            break;
        }
    }

    if (file_mode) {
        char filename[READFILE_SIZE];

        printf("Введите название файла: ");

        if (fgets(filename, sizeof(filename), stdin) == NULL) {
            printf("Ошибка ввода имени файла\n");
            return 1;
        }

        if (strchr(filename, '\n') == NULL && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }
            printf("Слишком длинное имя файла\n");
            return 1;
        }

        filename[strcspn(filename, "\r\n")] = '\0';

        if (filename[0] == '\0') {
            printf("Имя файла не указано\n");
            return 1;
        }

        char *extension = strrchr(filename, '.');

        if (extension == NULL || strcmp(extension, ".txt") != 0) {
            printf("Ошибка: разрешены только файлы .txt\n");
            return 1;
        }

        char *text = read_file(filename);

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

    int repeat = 1;

    while (repeat) {
        Queue q = {0};
        Queue q_c = {0};
        Queue q0 = {0};
        Queue q1 = {0};
        Queue d = {0};
        Queue g = {0};

        if (fill_queue(&q)) {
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
            d = select_sort(&q0);
            QueryPerformanceCounter(&end_select);

            QueryPerformanceCounter(&start_quick);
            g = quick_sort(&q1);
            QueryPerformanceCounter(&end_quick);

            double time_select =
                (double)(end_select.QuadPart - start_select.QuadPart)
                / frequency.QuadPart;

            double time_quick =
                (double)(end_quick.QuadPart - start_quick.QuadPart)
                / frequency.QuadPart;

            printf("Время Selection Sort: %.10f секунд\n", time_select);
            printf("Время Quick Sort: %.10f секунд\n", time_quick);

            save_res("res.txt", &q_c, &d, &g);
        }

        free_queue(&q);
        free_queue(&q_c);
        free_queue(&q0);
        free_queue(&q1);
        free_queue(&d);
        free_queue(&g);

        repeat = ask_repeat();
    }

    return 0;
}