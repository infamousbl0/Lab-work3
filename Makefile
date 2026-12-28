all: Lab3

Lab3: main.o queue.o input.o sort.o file.o benchmark.o
	gcc -o Lab3 main.o queue.o input.o sort.o file.o benchmark.o

main.o: main.c queue.h sort.h input.h file.h benchmark.h
	gcc -c main.c -o main.o

queue.o: queue.c queue.h
	gcc -c queue.c -o queue.o

input.o: input.c input.h queue.h
	gcc -c input.c -o input.o

sort.o: sort.c sort.h queue.h
	gcc -c sort.c -o sort.o

file.o: file.c file.h queue.h
	gcc -c file.c -o file.o

benchmark.o: benchmark.c benchmark.h file.h sort.h queue.h
	gcc -c benchmark.c -o benchmark.o


.PHONY: all