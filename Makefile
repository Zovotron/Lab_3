.PHONY: all clean

all: program

clean:
	del /Q program.exe *.o del /Q sort.exe *.o

program: main.o app.o benchmark.o io.o queue.o sort.o
	gcc main.o app.o benchmark.o io.o queue.o sort.o -o program.exe

sort: main.o sort.o
	gcc main.o sort.o -o sort.exe

%.o: %.c
	gcc -c $< -o $@