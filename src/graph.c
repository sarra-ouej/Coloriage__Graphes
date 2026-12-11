#include <stdio.h>
#include "graph.h"

int loadGraph(Graph *g, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Erreur: impossible d'ouvrir %s\n", filename);
        return 0;
    }

    if (fscanf(f, "%d", &g->n) != 1 || g->n < 1 || g->n > MAXV) {
        fprintf(stderr, "Erreur: nombre de sommets invalide (1..%d).\n", MAXV);
        fclose(f);
        return 0;
    }

    for (int i = 0; i < g->n; ++i) {
        for (int j = 0; j < g->n; ++j) {
            if (fscanf(f, "%d", &g->adj[i][j]) != 1 ||
                (g->adj[i][j] != 0 && g->adj[i][j] != 1)) {
                fprintf(stderr, "Erreur: matrice incomplete ou invalide.\n");
                fclose(f);
                return 0;
            }
        }
    }
    fclose(f);

    for (int i = 0; i < g->n; ++i) {
        if (g->adj[i][i] != 0) {
            fprintf(stderr, "Erreur: diagonale non nulle.\n");
            return 0;
        }
        for (int j = i + 1; j < g->n; ++j) {
            if (g->adj[i][j] != g->adj[j][i]) {
                fprintf(stderr, "Erreur: matrice non symetrique.\n");
                return 0;
            }
        }
    }
    return 1;
}

int isValidColor(const Graph *g, const int colors[], int vertex, int color) {
    for (int i = 0; i < g->n; ++i)
        if (g->adj[vertex][i] && colors[i] == color)
            return 0;
    return 1;
}

int isValidGraph(const Graph *g, const int colors[]) {
    for (int i = 0; i < g->n; ++i) {
        if (colors[i] < 0) return 0;
        for (int j = i + 1; j < g->n; ++j)
            if (g->adj[i][j] && colors[i] == colors[j])
                return 0;
    }
    return 1;
}

int countColors(const Graph *g, const int colors[]) {
    int seen[MAXV] = {0};
    int count = 0;
    for (int i = 0; i < g->n; ++i) {
        if (colors[i] < 0 || colors[i] >= MAXV) continue;
        if (!seen[colors[i]]) {
            seen[colors[i]] = 1;
            ++count;
        }
    }
    return count;
}

void printColors(const Graph *g, const int colors[], int count) {
    printf("\n===== RESULTAT DU COLORIAGE =====\n");
    for (int i = 0; i < g->n; ++i)
        printf("Sommet %d : Couleur %d\n", i, colors[i] + 1);
    printf("Nombre de couleurs : %d\n", count);
    printf("Verification : %s\n", isValidGraph(g, colors) ? "VALIDE" : "INVALIDE");
}
