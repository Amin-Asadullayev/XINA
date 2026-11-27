#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int comp;
} Process;

int main(void) {
    FILE *in = fopen("processes.txt", "r");
    if (!in) {
        printf("processes.txt not found\n");
        return 1;
    }

    char line[256];
    fgets(line, sizeof(line), in);          /* header setrini kecirik */

    int cap = 16, n = 0;
    Process *p = malloc(cap * sizeof(Process));
    int a, b, c;
    while (fscanf(in, "%d , %d , %d", &a, &b, &c) == 3) {
        if (n == cap) {
            cap *= 2;
            p = realloc(p, cap * sizeof(Process));
        }
        p[n].pid = a;
        p[n].arrival = b;
        p[n].burst = c;
        p[n].remaining = c;
        p[n].comp = 0;
        n++;
    }
    fclose(in);

    FILE *out = fopen("XINA_SRTF.txt", "w");
    if (!out) {
        printf("Output file couldn't open\n");
        free(p);
        return 1;
    }

    int time = 0, done = 0, busy = 0;

    while (done < n) {
        int sel = -1;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0) {
                if (sel == -1 || p[i].remaining < p[sel].remaining)
                    sel = i;
            }
        }

        if (sel == -1) {
            fprintf(out, "time %d: idle\n", time);
        } else {
            fprintf(out, "time %d: running process: %d\n", time, p[sel].pid);
            p[sel].remaining--;
            busy++;
            if (p[sel].remaining == 0) {
                p[sel].comp = time + 1;
                done++;
            }
        }
        time++;
    }

    double totalWait = 0, totalTat = 0;
    for (int i = 0; i < n; i++) {
        int tat = p[i].comp - p[i].arrival;
        int wait = tat - p[i].burst;
        totalTat += tat;
        totalWait += wait;
    }

    fprintf(out, "\nAvarage waiting time : %.1f\n", totalWait / n);
    fprintf(out, "Avarage turnaround time: %.1f\n", totalTat / n);
    fprintf(out, "Avarage cpu usage : %.2f %%\n", 100.0 * busy / time);

    fclose(out);
    free(p);
    return 0;
}