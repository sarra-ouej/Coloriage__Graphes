CC = gcc
CFLAGS = -O2 -Wall -Iinclude
OMPFLAGS = -fopenmp
STACK = "-Wl,--stack,16777216"

all: generate_graphs greedy_seq backtracking_seq greedy_omp backtracking_omp generate_plots gantt

generate_graphs:
	$(CC) $(CFLAGS) src/generate_graphs.c -o generate_graphs.exe

greedy_seq:
	$(CC) $(CFLAGS) $(OMPFLAGS) src/greedy_seq.c src/graph.c $(STACK) -o greedy_seq.exe

backtracking_seq:
	$(CC) $(CFLAGS) $(OMPFLAGS) src/backtracking_seq.c src/graph.c $(STACK) -o backtracking_seq.exe

greedy_omp:
	$(CC) $(CFLAGS) $(OMPFLAGS) src/greedy_omp.c src/graph.c $(STACK) -o greedy_omp.exe

backtracking_omp:
	$(CC) $(CFLAGS) $(OMPFLAGS) src/backtracking_omp.c src/graph.c $(STACK) -o backtracking_omp.exe

generate_plots:
	$(CC) $(CFLAGS) src/generate_plots.c -o generate_plots.exe

gantt:
	$(CC) $(CFLAGS) src/gantt.c -o gantt.exe

clean:
	del /Q *.exe 2>NUL
