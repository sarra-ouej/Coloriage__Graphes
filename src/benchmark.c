#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 8192

static int extractValue(const char *output, const char *key, char *dest, size_t cap) {
    const char *p = strstr(output, key);
    if (!p) return 0;
    p += strlen(key);
    size_t i = 0;
    while (*p && *p != '\n' && *p != '\r' && i + 1 < cap) dest[i++] = *p++;
    dest[i] = '\0';
    return 1;
}

static int runOne(const char *exe, const char *graph, int threads,
                  char *output, size_t cap) {
    char command[512];
    char line[MAX_LINE];
    FILE *pipe;

    char env[16];
    snprintf(env, sizeof(env), "%d", threads);
    _putenv_s("OMP_NUM_THREADS", env);

    snprintf(command, sizeof(command), "%s %s 2>&1", exe, graph);
    pipe = _popen(command, "r");
    if (!pipe) return 0;

    output[0] = '\0';
    while (fgets(line, sizeof(line), pipe)) {
        if (strlen(output) + strlen(line) + 1 < cap) strcat(output, line);
    }
    return _pclose(pipe) == 0;
}

int main(void) {
    const int sizes[] = {5,10,20,50};
    const int threadCounts[] = {1,2,4,8};
    const char *names[] = {"Greedy_Sequential","Backtracking_Sequential",
                           "Greedy_OpenMP","Backtracking_OpenMP"};
    const char *exes[] = {"greedy_seq.exe","backtracking_seq.exe",
                          "greedy_omp.exe","backtracking_omp.exe"};

    FILE *csv = fopen("results/execution_times.csv", "w");
    if (!csv) { perror("execution_times.csv"); return 1; }
    fprintf(csv, "algorithm,graph_size,threads,run,time_seconds,colors,valid\n");

    for (int g = 0; g < 4; ++g) {
        char graph[128];
        snprintf(graph, sizeof(graph), "graphs/graph_%d.txt", sizes[g]);

        for (int a = 0; a < 4; ++a) {
            /* Backtracking exact peut etre tres couteux sur les grands graphes.
               On limite ici les instances exactes a 20 sommets. */
            if ((a == 1 || a == 3) && sizes[g] > 20) {
                printf("SKIP %s sur %d sommets (limite experimentale).\n",
                       names[a], sizes[g]);
                continue;
            }

            int count = (a < 2) ? 1 : 4;
            for (int t = 0; t < count; ++t) {
                int p = (a < 2) ? 1 : threadCounts[t];

                for (int run = 1; run <= 3; ++run) {
                    char output[32768], timeText[64], colorText[64];
                    int ok = runOne(exes[a], graph, p, output, sizeof(output));
                    int hasTime = extractValue(output, "TIME_SECONDS=", timeText, sizeof(timeText));
                    int hasColors = extractValue(output, "Nombre de couleurs : ", colorText, sizeof(colorText));
                    int valid = ok && strstr(output, "Verification : VALIDE") != NULL;
                    double seconds = hasTime ? atof(timeText) : -1.0;
                    int colors = hasColors ? atoi(colorText) : -1;

                    fprintf(csv, "%s,%d,%d,%d,%.9f,%d,%s\n",
                            names[a], sizes[g], p, run, seconds, colors,
                            valid ? "true" : "false");
                    fflush(csv);

                    printf("%s | n=%d | p=%d | run=%d | %.9fs | colors=%d | %s\n",
                           names[a], sizes[g], p, run, seconds, colors,
                           valid ? "VALIDE" : "ECHEC");
                }
            }
        }
    }
    fclose(csv);
    puts("Benchmark termine: results/execution_times.csv");
    return 0;
}
