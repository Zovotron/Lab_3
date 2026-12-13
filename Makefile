.PHONY: all clean

all: program

clean:
	del /Q program.exe *.o

program: main.o app.o benchmark.o io.o queue.o sort.o
	gcc main.o app.o benchmark.o io.o queue.o sort.o -o program.exe

%.o: %.c
	gcc -c $< -o $@