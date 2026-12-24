.PHONY: all benchmark

all: program.exe bench.exe

benchmark: bench.exe
	./bench.exe

program.exe: main.o app.o io.o queue.o sort.o
	gcc main.o app.o io.o queue.o sort.o -o program.exe

bench.exe: benchmark_main.o benchmark.o queue.o sort.o
	gcc benchmark_main.o benchmark.o queue.o sort.o -o bench.exe
	
main.o: main.c
	gcc -c main.c -o main.o

app.o: app.c
	gcc -c app.c -o app.o

io.o: io.c
	gcc -c io.c -o io.o

queue.o: queue.c
	gcc -c queue.c -o queue.o

sort.o: sort.c
	gcc -c sort.c -o sort.o

benchmark.o: benchmark.c
	gcc -c benchmark.c -o benchmark.o

benchmark_main.o: benchmark_main.c
	gcc -c benchmark_main.c -o benchmark_main.o