#ifndef GRAPH_H
#define GRAPH_H

#define MAXV 600

typedef struct {
    int n;
    int adj[MAXV][MAXV];
} Graph;

int loadGraph(Graph *g, const char *filename);
int isValidColor(const Graph *g, const int colors[], int vertex, int color);
int isValidGraph(const Graph *g, const int colors[]);
int countColors(const Graph *g, const int colors[]);
void printColors(const Graph *g, const int colors[], int count);

#endif
