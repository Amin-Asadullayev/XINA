#ifndef MAIN_H
#define MAIN_H

#define MAXSIZE 256;

typedef struct process_info {
    int process_id;
    int arrival_time;
    int running_time;
    int remaining_time;
} Process;

typedef struct process_return {
    Process* processes;
    int length;
} Process_r;

Process_r get_processes(void);

#endif