
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 1500
#define LEFT 130
#define RIGHT 50
#define TOP 105
#define ROW_HEIGHT 70
#define BAR_HEIGHT 27

typedef struct {
    int thread;
    char task[80];
    double start;
    double end;
} Task;

static const char *threadColors[] = {
    "#2563eb", "#0891b2", "#059669", "#7c3aed",
    "#d97706", "#db2777", "#475569", "#0f766e"
};

int main(void) {
    FILE *in = fopen("results/gantt_tasks.csv", "r");

    if (!in) {
        printf("Erreur : gantt_tasks.csv introuvable.\n");
        return 1;
    }

    Task tasks[10000];
    int count = 0;
    char line[256];

    fgets(line, sizeof(line), in);

    while (fgets(line, sizeof(line), in) && count < 10000) {
        Task t;

        if (sscanf(line, "%d,%79[^,],%lf,%lf",
                   &t.thread, t.task, &t.start, &t.end) == 4) {
            if (t.thread >= 0 && t.end >= t.start)
                tasks[count++] = t;
        }
    }

    fclose(in);

    if (count == 0) {
        printf("Aucune tache mesuree.\n");
        return 1;
    }

    double minT = tasks[0].start;
    double maxT = tasks[0].end;
    int maxThread = 0;

    for (int i = 0; i < count; i++) {
        if (tasks[i].start < minT)
            minT = tasks[i].start;

        if (tasks[i].end > maxT)
            maxT = tasks[i].end;

        if (tasks[i].thread > maxThread)
            maxThread = tasks[i].thread;
    }

    if (maxT <= minT) {
        printf("Duree totale trop courte pour produire un axe temporel.\n");
        return 1;
    }

    int threadCount = maxThread + 1;
    int height = TOP + threadCount * ROW_HEIGHT + 100;
    int plotWidth = WIDTH - LEFT - RIGHT;

    double totalDurationMs = (maxT - minT) * 1000.0;

    FILE *out = fopen("results/gantt.svg", "w");

    if (!out) {
        printf("Impossible de creer gantt.svg.\n");
        return 1;
    }

    fprintf(out,
        "<svg xmlns='http://www.w3.org/2000/svg' "
        "width='%d' height='%d' viewBox='0 0 %d %d'>\n",
        WIDTH, height, WIDTH, height);

    fprintf(out,
        "<rect width='100%%' height='100%%' fill='#ffffff'/>\n");

    fprintf(out,
        "<text x='%d' y='38' font-size='26' font-weight='bold' "
        "fill='#172554'>Gantt - Backtracking OpenMP</text>\n",
        LEFT);

    fprintf(out,
        "<text x='%d' y='68' font-size='14' fill='#475569'>"
        "%d taches mesurees | %d threads | Duree totale : %.6f ms"
        "</text>\n",
        LEFT, count, threadCount, totalDurationMs);

    /* Lignes des threads */
    for (int th = 0; th < threadCount; th++) {
        int y = TOP + th * ROW_HEIGHT;

        fprintf(out,
            "<text x='18' y='%d' font-size='15' "
            "font-weight='bold' fill='#334155'>Thread %d</text>\n",
            y + 22, th);

        fprintf(out,
            "<line x1='%d' y1='%d' x2='%d' y2='%d' "
            "stroke='#e2e8f0' stroke-width='1.3'/>\n",
            LEFT, y + 42, WIDTH - RIGHT, y + 42);
    }

    /* Axe temporel en millisecondes */
    for (int tick = 0; tick <= 5; tick++) {
        double ratio = tick / 5.0;
        double x = LEFT + ratio * plotWidth;
        double ms = ratio * totalDurationMs;

        fprintf(out,
            "<line x1='%.2f' y1='%d' x2='%.2f' y2='%d' "
            "stroke='#e2e8f0' stroke-dasharray='5,5'/>\n",
            x, TOP - 12, x, height - 75);

        fprintf(out,
            "<text x='%.2f' y='%d' text-anchor='middle' "
            "font-size='12' fill='#475569'>%.4f ms</text>\n",
            x, height - 42, ms);
    }

    /* Barres des taches */
    for (int i = 0; i < count; i++) {
        double x = LEFT +
            (tasks[i].start - minT) /
            (maxT - minT) * plotWidth;

        double w =
            (tasks[i].end - tasks[i].start) /
            (maxT - minT) * plotWidth;

        /* Largeur minimale visuelle, sans modifier les mesures */
        if (w < 1.5)
            w = 1.5;

        int y = TOP + tasks[i].thread * ROW_HEIGHT + 6;

        int repetition = 0;
        sscanf(tasks[i].task, "rep%d", &repetition);

        const char *color =
            threadColors[tasks[i].thread % 8];

        fprintf(out,
            "<rect x='%.3f' y='%d' width='%.3f' height='%d' "
            "rx='5' fill='%s' stroke='%s' stroke-width='0.7'>\n",
            x, y, w, BAR_HEIGHT, color, color);

        fprintf(out,
            "<title>%s | Thread %d | Debut %.12f | Fin %.12f "
            "| Duree %.9f ms</title>\n",
            tasks[i].task,
            tasks[i].thread,
            tasks[i].start,
            tasks[i].end,
            (tasks[i].end - tasks[i].start) * 1000.0);

        fprintf(out, "</rect>\n");

        if (w >= 28.0) {
            fprintf(out,
                "<text x='%.2f' y='%d' font-size='11' "
                "font-weight='bold' fill='white'>R%d</text>\n",
                x + 5, y + 18, repetition);
        }
    }

    fprintf(out,
        "<text x='%d' y='%d' font-size='11' fill='#64748b'>"
        "Les barres tres courtes peuvent etre elargies visuellement "
        "pour rester visibles. Les durees exactes sont disponibles "
        "au survol.</text>\n",
        LEFT, height - 12);

    fprintf(out, "</svg>\n");
    fclose(out);

    printf("Gantt genere avec succes.\n");
    printf("Taches : %d\n", count);
    printf("Threads : %d\n", threadCount);
    printf("Duree totale : %.9f ms\n", totalDurationMs);
    printf("Fichier : results/gantt.svg\n");

    return 0;
}
