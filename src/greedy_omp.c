#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include "graph.h"

/* Greedy conserve l'ordre des sommets. La verification des voisins
   est parallelisee pour chaque recherche de couleur. */
static int greedyParallel(const Graph *g, int colors[]) {
    for (int i = 0; i < g->n; ++i) colors[i] = -1;
    int maxColor = -1;

    for (int v = 0; v < g->n; ++v) {
        int color = 0, conflict;
        do {
            conflict = 0;
            #pragma omp parallel for reduction(|:conflict) schedule(static)
            for (int i = 0; i < g->n; ++i)
                if (g->adj[v][i] && colors[i] == color) conflict = 1;
            if (conflict) ++color;
        } while (conflict);

        colors[v] = color;
        if (color > maxColor) maxColor = color;
    }
    return maxColor + 1;
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: greedy_omp.exe graph.txt [repetitions]\n");
        return 1;
    }
    static Graph g;
    static int colors[MAXV];
    if (!loadGraph(&g, argv[1])) return 1;

    int reps = argc == 3 ? atoi(argv[2]) : 1;
    if (reps < 1) reps = 1;

    double start = omp_get_wtime();
    int k = 0;
    for (int r = 0; r < reps; ++r) k = greedyParallel(&g, colors);
    double elapsed = (omp_get_wtime() - start) / reps;

    printf("GREEDY PARALLELE OPENMP\n");
    printf("Nombre de threads : %d\n", omp_get_max_threads());
    printColors(&g, colors, k);
    printf("REPETITIONS=%d\n", reps);
    printf("TIME_SECONDS=%.12f\n", elapsed);
    return isValidGraph(&g, colors) ? 0 : 2;
}
