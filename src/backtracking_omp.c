
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include <windows.h>
#include "graph.h"

static FILE *ganttFile = NULL;
static LARGE_INTEGER qpcFrequency;

/* Horloge haute resolution Windows */
static double precise_time_seconds(void) {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    return (double)counter.QuadPart /
           (double)qpcFrequency.QuadPart;
}

/* Resolution sequentielle d'une branche */
static int solveSequential(const Graph *g, int colors[],
                           int vertex, int k) {
    if (vertex == g->n)
        return 1;

    for (int color = 0; color < k; ++color) {
        if (isValidColor(g, colors, vertex, color)) {
            colors[vertex] = color;

            if (solveSequential(g, colors, vertex + 1, k))
                return 1;

            colors[vertex] = -1;
        }
    }

    return 0;
}

/* Resolution parallele et instrumentation des vraies taches */
static int solveParallelK(const Graph *g, int k,
                          int result[], int repetition) {
    int found = 0;
    int solution[MAXV];

    #pragma omp parallel
    {
        #pragma omp single
        {
            #pragma omp taskgroup
            {
                for (int firstColor = 0;
                     firstColor < k;
                     ++firstColor) {

                    #pragma omp task \
                        firstprivate(firstColor, repetition, k) \
                        shared(found, solution, g)
                    {
                        int threadId = omp_get_thread_num();

                        /* Debut reel de la tache */
                        double taskStart = precise_time_seconds();

                        int local[MAXV];

                        for (int i = 0; i < g->n; ++i)
                            local[i] = -1;

                        local[0] = firstColor;

                        if (solveSequential(g, local, 1, k)) {
                            #pragma omp critical(solution_lock)
                            {
                                if (!found) {
                                    memcpy(solution, local,
                                           (size_t)g->n * sizeof(int));
                                    found = 1;
                                }
                            }
                        }

                        /* Fin reelle de la tache */
                        double taskEnd = precise_time_seconds();

                        /* Enregistrement protege des donnees */
                        #pragma omp critical(gantt_lock)
                        {
                            if (ganttFile != NULL) {
                                fprintf(ganttFile,
                                    "%d,rep%d_k%d_color%d,%.12f,%.12f\n",
                                    threadId,
                                    repetition,
                                    k,
                                    firstColor,
                                    taskStart,
                                    taskEnd);

                                fflush(ganttFile);
                            }
                        }
                    }
                }
            }
        }
    }

    if (found) {
        for (int i = 0; i < g->n; ++i)
            result[i] = solution[i];
    }

    return found;
}

/* Recherche du nombre chromatique */
static int chromaticNumberParallel(const Graph *g,
                                   int result[],
                                   int repetition) {
    for (int k = 1; k <= g->n; ++k) {
        if (solveParallelK(g, k, result, repetition))
            return k;
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 3) {
        fprintf(stderr,
            "Usage: backtracking_omp.exe graph.txt [repetitions]\n");
        return 1;
    }

    static Graph g;
    static int colors[MAXV];

    if (!loadGraph(&g, argv[1]))
        return 1;

    if (g.n > 25) {
        fprintf(stderr,
            "Backtracking exact limite a 25 sommets.\n");
        return 3;
    }

    int reps = argc == 3 ? atoi(argv[2]) : 1;

    if (reps < 1)
        reps = 1;

    /* Initialisation de l'horloge haute resolution */
    if (!QueryPerformanceFrequency(&qpcFrequency)) {
        fprintf(stderr,
            "Erreur : horloge haute resolution indisponible.\n");
        return 1;
    }

    /* Creation du journal Gantt */
    ganttFile = fopen("results/gantt_tasks.csv", "w");

    if (ganttFile == NULL) {
        fprintf(stderr,
            "Erreur : impossible de creer results/gantt_tasks.csv\n");
        return 1;
    }

    fprintf(ganttFile, "thread,task,start,end\n");
    fflush(ganttFile);

    double totalStart = precise_time_seconds();

    int k = 0;

    for (int r = 0; r < reps; ++r) {
        k = chromaticNumberParallel(&g, colors, r + 1);
    }

    double totalEnd = precise_time_seconds();
    double elapsed = (totalEnd - totalStart) / reps;

    fclose(ganttFile);
    ganttFile = NULL;

    printf("BACKTRACKING PARALLELE OPENMP\n");
    printf("Nombre de threads : %d\n", omp_get_max_threads());

    printColors(&g, colors, k);

    printf("Nombre chromatique : %d\n", k);
    printf("REPETITIONS=%d\n", reps);
    printf("TIME_SECONDS=%.12f\n", elapsed);

    printf("Journal Gantt : results/gantt_tasks.csv\n");

    return k > 0 && isValidGraph(&g, colors) ? 0 : 2;
}
