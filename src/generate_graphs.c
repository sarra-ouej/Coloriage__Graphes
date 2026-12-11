#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

static Graph graph;

static void saveGraph(int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror(filename);
        exit(EXIT_FAILURE);
    }
    fprintf(f, "%d\n", n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            fprintf(f, "%d%c", graph.adj[i][j], j == n - 1 ? '\n' : ' ');
    }
    fclose(f);
    printf("Cree : %s (%d sommets)\n", filename, n);
}

static void generateRandomGraph(int n, double probability, unsigned int seed) {
    srand(seed);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            graph.adj[i][j] = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if ((double)rand() / (double)RAND_MAX < probability) {
                graph.adj[i][j] = 1;
                graph.adj[j][i] = 1;
            }
        }
    }
}

int main(void) {
    const int factoryEdges[6][2] = {
        {0,1}, {0,2}, {1,2}, {1,3}, {2,4}, {3,4}
    };
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < 5; ++j)
            graph.adj[i][j] = 0;

    for (int e = 0; e < 6; ++e) {
        int u = factoryEdges[e][0], v = factoryEdges[e][1];
        graph.adj[u][v] = graph.adj[v][u] = 1;
    }
    saveGraph(5, "graphs/graph_5.txt");

    const int sizes[] = {10, 20, 50, 100, 300, 500};
    for (int i = 0; i < 6; ++i) {
        char filename[80];
        generateRandomGraph(sizes[i], 0.25, 4200u + (unsigned int)sizes[i]);
        snprintf(filename, sizeof(filename), "graphs/graph_%d.txt", sizes[i]);
        saveGraph(sizes[i], filename);
    }
    return 0;
}
