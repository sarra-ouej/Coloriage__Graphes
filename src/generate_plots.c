#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXROWS 10000

typedef struct {
    char alg[64];
    int n, p, run, colors;
    double time;
} Row;

static Row rows[MAXROWS];
static int count = 0;

static void loadCSV(void) {
    FILE *f = fopen("results/execution_times.csv", "r");

    if (!f) {
        puts("Erreur : execution_times.csv introuvable.");
        exit(1);
    }

    char line[512];
    fgets(line, sizeof(line), f);

    while (fgets(line, sizeof(line), f) && count < MAXROWS) {
        Row r;
        char valid[16];

        int fields = sscanf(line,
            "\"%63[^\"]\",\"%d\",\"%d\",\"%d\",\"%lf\",\"%d\",\"%15[^\"]\"",
            r.alg, &r.n, &r.p, &r.run,
            &r.time, &r.colors, valid);

        if (fields == 7) {
            rows[count++] = r;
        }
    }

    fclose(f);
    printf("%d mesures CSV chargees.\n", count);

    if (count == 0) {
        puts("Erreur : aucune mesure reconnue.");
        exit(1);
    }
}

static double avg(const char *alg, int n, int p, int *found) {
    double sum = 0.0;
    *found = 0;

    for (int i = 0; i < count; ++i) {
        if (!strcmp(rows[i].alg, alg) &&
            rows[i].n == n && rows[i].p == p) {
            sum += rows[i].time;
            ++(*found);
        }
    }

    return *found ? sum / *found : 0.0;
}

static void writeChart(
    const char *path,
    const char *title,
    const char *xlabel,
    const char *ylabel,
    int mode,
    int graphSize
) {
    FILE *f = fopen(path, "w");

    if (!f) {
        perror(path);
        return;
    }

    const int sizes[] = {5, 10, 20, 50, 100, 300, 500};
    const int threads[] = {1, 2, 4, 8};

    int points = (mode == 1) ? 7 : 4;

    double values[2][7] = {{0}};
    int present[2][7] = {{0}};
    double maxY = 0.0;

    for (int s = 0; s < 2; ++s) {
        for (int j = 0; j < points; ++j) {

            if (mode == 0) {
                int n = graphSize;
                int p = threads[j];

                if (s == 0)
                    values[s][j] = avg(
                        "Greedy_Sequential", n, 1,
                        &present[s][j]);
                else
                    values[s][j] = avg(
                        "Greedy_OpenMP", n, p,
                        &present[s][j]);
            }

            else if (mode == 1) {
                int n = sizes[j];

                if (s == 0)
                    values[s][j] = avg(
                        "Greedy_Sequential", n, 1,
                        &present[s][j]);
                else
                    values[s][j] = avg(
                        "Greedy_OpenMP", n, 1,
                        &present[s][j]);
            }

            else {
                int p = threads[j];
                int f1 = 0, f2 = 0;

                double base = avg(
                    "Greedy_Sequential", graphSize, 1, &f1);

                double t = avg(
                    "Greedy_OpenMP", graphSize, p, &f2);

                present[s][j] = f1 && f2 && t > 0.0;

                if (mode == 2) {
                    values[s][j] = present[s][j]
                        ? (s == 0 ? base / t : (double)p)
                        : 0.0;
                } else {
                    double speed = present[s][j] ? base / t : 0.0;
                    values[s][j] = s == 0
                        ? speed / p
                        : 1.0;
                }
            }

            if (present[s][j] && values[s][j] > maxY)
                maxY = values[s][j];
        }
    }

    if (maxY <= 0.0)
        maxY = 1.0;

    fprintf(f,
        "<svg xmlns='http://www.w3.org/2000/svg' "
        "width='950' height='560' viewBox='0 0 950 560'>\n");

    fprintf(f, "<rect width='100%%' height='100%%' fill='white'/>\n");
    fprintf(f, "<text x='30' y='35' font-size='22'>%s</text>\n", title);

    fprintf(f, "<line x1='90' y1='470' x2='900' y2='470' stroke='black'/>\n");
    fprintf(f, "<line x1='90' y1='80' x2='90' y2='470' stroke='black'/>\n");

    fprintf(f, "<text x='420' y='535' font-size='15'>%s</text>\n", xlabel);
    fprintf(f,
        "<text x='18' y='280' transform='rotate(-90 18 280)' "
        "font-size='15'>%s</text>\n", ylabel);

    for (int s = 0; s < 2; ++s) {
        const char *color = s == 0 ? "#2463a6" : "#16834a";
        int first = 1;

        for (int j = 0; j < points; ++j) {
            if (!present[s][j])
                continue;

            double x = 120.0 + (double)j * (740.0 / (points - 1));
            double y = 450.0 - values[s][j] / maxY * 340.0;

            if (first) {
                fprintf(f,
                    "<polyline fill='none' stroke='%s' "
                    "stroke-width='3' points='", color);
                first = 0;
            }

            fprintf(f, "%.1f,%.1f ", x, y);
        }

        if (!first)
            fprintf(f, "'/>\n");

        for (int j = 0; j < points; ++j) {
            if (!present[s][j])
                continue;

            double x = 120.0 + (double)j * (740.0 / (points - 1));
            double y = 450.0 - values[s][j] / maxY * 340.0;

            fprintf(f,
                "<circle cx='%.1f' cy='%.1f' r='4' fill='%s'/>\n",
                x, y, color);
        }

        const char *legend =
            mode == 0
                ? (s == 0 ? "Greedy sequentiel" : "Greedy OpenMP")
            : mode == 1
                ? (s == 0 ? "Greedy sequentiel" : "Greedy OpenMP p=1")
            : mode == 2
                ? (s == 0 ? "Speedup mesure" : "Ideal p")
                : (s == 0 ? "Efficacite mesure" : "Reference 1.0");

        fprintf(f,
            "<text x='650' y='%d' fill='%s' font-size='13'>%s</text>\n",
            65 + s * 18, color, legend);
    }

    for (int j = 0; j < points; ++j) {
        double x = 120.0 + (double)j * (740.0 / (points - 1));
        int label = (mode == 1) ? sizes[j] : threads[j];

        fprintf(f,
            "<text x='%.1f' y='490' text-anchor='middle' "
            "font-size='12'>%d</text>\n", x, label);
    }

    fprintf(f, "</svg>\n");
    fclose(f);

    printf("Graphique genere : %s\n", path);
}

int main(void) {
    loadCSV();

    writeChart(
        "results/plot_time_threads.svg",
        "Temps moyen selon les threads (n=500)",
        "Nombre de threads", "Temps (secondes)", 0, 500);

    writeChart(
        "results/plot_time_size.svg",
        "Temps moyen selon la taille du graphe (p=1)",
        "Nombre de sommets", "Temps (secondes)", 1, 0);

    writeChart(
        "results/plot_speedup.svg",
        "Speedup Greedy (n=500)",
        "Nombre de threads", "Speedup", 2, 500);

    writeChart(
        "results/plot_efficiency.svg",
        "Efficacite Greedy (n=500)",
        "Nombre de threads", "Efficacite", 3, 500);

    puts("Generation des 4 graphiques terminee.");
    return 0;
}
