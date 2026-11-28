#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "srtf.h"

/* SRTF: Shortest Remaining Time First (preemptive) */
void srtf(Process_r *ps) {
    Process *p = ps->processes;
    int n = ps->length;

    int *comp = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        p[i].remaining_time = p[i].running_time;
        comp[i] = 0;
    }

    FILE *out = fopen("XINA_SRTF.txt", "w");
    if (!out) {
        fprintf(stderr, "XINA_SRTF.txt could not be opened\n");
        free(comp);
        return;
    }

    int time = 0, done = 0, busy = 0;

    while (done < n) {
        int sel = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival_time <= time && p[i].remaining_time > 0) {
                if (sel == -1 || p[i].remaining_time < p[sel].remaining_time)
                    sel = i;
            }
        }

        if (sel == -1) {
            fprintf(out, "time %d: idle\n", time);
        } else {
            fprintf(out, "time %d: running process: %d\n", time, p[sel].process_id);
            p[sel].remaining_time--;
            busy++;
            if (p[sel].remaining_time == 0) {
                comp[sel] = time + 1;
                done++;
            }
        }
        time++;
    }

    double totalWait = 0, totalTat = 0;
    for (int i = 0; i < n; i++) {
        int tat = comp[i] - p[i].arrival_time;
        int wait = tat - p[i].running_time;
        totalTat += tat;
        totalWait += wait;
    }

    fprintf(out, "\nAvarage waiting time : %.1f\n", totalWait / n);
    fprintf(out, "Avarage turnaround time: %.1f\n", totalTat / n);
    fprintf(out, "Avarage cpu usage : %.2f %%\n", 100.0 * busy / time);

    fclose(out);
    free(comp);
}