.PHONY: all clean benchmark

all: program.exe

clean:
	del /Q program.exe benchmark.exe *.o

program.exe: main.o app.o io.o queue.o sort.o
	gcc main.o app.o io.o queue.o sort.o -o program.exe

benchmark_program.exe: benchmark_main.o benchmark.o queue.o sort.o
	gcc benchmark_main.o benchmark.o queue.o sort.o -o benchmark.exe

benchmark: benchmark_program.exe
	./benchmark.exe