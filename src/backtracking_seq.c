#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include "graph.h"

static int solveK(const Graph *g, int colors[], int vertex, int k) {
    if (vertex == g->n) return 1;
    for (int color = 0; color < k; ++color) {
        if (isValidColor(g, colors, vertex, color)) {
            colors[vertex] = color;
            if (solveK(g, colors, vertex + 1, k)) return 1;
            colors[vertex] = -1;
        }
    }
    return 0;
}

static int chromaticNumber(const Graph *g, int result[]) {
    int colors[MAXV];
    for (int i = 0; i < g->n; ++i) result[i] = -1;

    for (int k = 1; k <= g->n; ++k) {
        for (int i = 0; i < g->n; ++i) colors[i] = -1;
        if (solveK(g, colors, 0, k)) {
            for (int i = 0; i < g->n; ++i) result[i] = colors[i];
            return k;
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: backtracking_seq.exe graph.txt [repetitions]\n");
        return 1;
    }
    static Graph g;
    static int colors[MAXV];
    if (!loadGraph(&g, argv[1])) return 1;

    if (g.n > 25) {
        fprintf(stderr, "Backtracking exact limite a 25 sommets dans ce programme.\n");
        return 3;
    }
    int reps = argc == 3 ? atoi(argv[2]) : 1;
    if (reps < 1) reps = 1;

    double start = omp_get_wtime();
    int k = 0;
    for (int r = 0; r < reps; ++r) k = chromaticNumber(&g, colors);
    double elapsed = (omp_get_wtime() - start) / reps;

    printf("BACKTRACKING SEQUENTIEL\n");
    printColors(&g, colors, k);
    printf("Nombre chromatique : %d\n", k);
    printf("REPETITIONS=%d\n", reps);
    printf("TIME_SECONDS=%.12f\n", elapsed);
    return k > 0 && isValidGraph(&g, colors) ? 0 : 2;
}
