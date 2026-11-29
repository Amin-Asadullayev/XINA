#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "fcfs.h"

void fcfs(Process_r* ps) {

    if (ps == NULL || ps->processes == NULL || ps->length <= 0) {
        printf("No processes available.\n");
        return;
    }

    Process* processes = malloc(ps->length * sizeof(Process));

    if (processes == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    for (int i = 0; i < ps->length; i++) {
        processes[i] = ps->processes[i];
    }

    for (int i = 1; i < ps->length; i++) {
        Process key = processes[i];
        int j = i - 1;

        while (j >= 0 &&
            processes[j].arrival_time > key.arrival_time) {
            processes[j + 1] = processes[j];
            j--;
        }

        processes[j + 1] = key;
    }

    FILE* output = fopen("XINA_FCRS.txt", "w");

    if (output == NULL) {
        printf("Could not create output file.\n");
        free(processes);
        return;
    }

    int current_time = 0;
    int total_burst_time = 0;

    double total_waiting_time = 0;
    double total_turnaround_time = 0;

    for (int i = 0; i < ps->length; i++) {
        total_burst_time += processes[i].running_time;
    }

    for (int i = 0; i < ps->length; i++) {

        while (current_time < processes[i].arrival_time) {

            fprintf(output,
                "time %d: running process: idle\n",
                current_time);

            current_time++;
        }
       
        int waiting_time =
            current_time - processes[i].arrival_time;

        total_waiting_time += waiting_time;

        for (int j = 0; j < processes[i].running_time; j++) {

            fprintf(output,
                "time %d: running process: %d\n",
                current_time,
                processes[i].process_id);

            current_time++;
        }

        int turnaround_time =
            current_time - processes[i].arrival_time;

        total_turnaround_time += turnaround_time;
    }

    double average_waiting_time =
        total_waiting_time / ps->length;

    double average_turnaround_time =
        total_turnaround_time / ps->length;

    double cpu_usage = 0.0;

    if (current_time > 0) {
        cpu_usage =
            ((double)total_burst_time / current_time) * 100.0;
    }

    fprintf(output, "\nAverage waiting time: %.2f\n",
        average_waiting_time);

    fprintf(output, "Average turnaround time: %.2f\n",
        average_turnaround_time);

    fprintf(output, "Average cpu usage: %.2f %%\n",
        cpu_usage);

    fclose(output);
    free(processes);

    printf("FCFS simulation completed successfully.\n");
    printf("Output saved to XINA_FCRS.txt\n");
}