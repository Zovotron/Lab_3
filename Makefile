
.PHONY: all clean sort benchmark

all: program

clean:
	del /Q program.exe benchmark.exe *.o

program: main.o app.o io.o queue.o sort.o
	gcc main.o app.o io.o queue.o sort.o -o program.exe

benchmark_program: benchmark_main.o benchmark.o queue.o sort.o
	gcc benchmark_main.o benchmark.o queue.o sort.o -o benchmark.exe

benchmark: benchmark_program
	./benchmark.exe

%.o: %.c
	gcc -c $< -o $@