
#ifndef ROUND_ROBIN_H
#define ROUND_ROBIN_H

#include "main.h"

#define QUANTUM 2

typedef struct Process_node {
    Process *process;
    struct Process_node *next;
} Process_node;

typedef struct Queue {
    Process_node *first;
    Process_node *last;
} Queue;

// Queue functions
int add(Queue *q, Process *process);
Process *remove_queue(Queue *q);

// Round Robin scheduling
int round_robin(Process_r *processes);

#endif
