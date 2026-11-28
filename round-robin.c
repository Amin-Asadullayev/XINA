
#include "main.h"
#include "round-robin.h"
#include <stdio.h>
#include <stdlib.h>

int add(Queue *q, Process *process) {
  Process_node *temp = malloc(sizeof(Process_node));

  if (temp == NULL)
    return 1;

  temp->process = process;
  temp->next = NULL;

  if (q->last == NULL) {
    q->first = temp;
    q->last = temp;
  } else {
    q->last->next = temp;
    q->last = temp;
  }

  return 0;
}

Process *remove_queue(Queue *q) {
  if (q->first == NULL)
    return NULL;

  Process_node *temp = q->first;
  Process *process = temp->process;

  q->first = q->first->next;

  if (q->first == NULL)
    q->last = NULL;

  free(temp);
  return process;
}

int round_robin(Process_r *processes) {

  Queue q = {NULL, NULL};
  int quantum = QUANTUM;
  int time = 0;
  int comp = 0;
  int next_process = 0;

  for (int i = 0; i < processes->length - 1; i++) { // bubble sort
    for (int j = 0; j < processes->length - i - 1; j++) {
      if (processes->processes[j].arrival_time >
          processes->processes[j + 1].arrival_time) {

        Process temp = processes->processes[j];
        processes->processes[j] = processes->processes[j + 1];
        processes->processes[j + 1] = temp;
      }
    }
  }

  while (comp < processes->length) {

    while (next_process < processes->length &&
           processes->processes[next_process].arrival_time <= time) {
      if (add(&q, &processes->processes[next_process])) {
        fprintf(stderr, "Malloc failed\n");
        return 1;
      }
      next_process++;
    }

    if (q.first == NULL) {
      if (next_process < processes->length) {
        printf("Time %d: No process is running rn\n", time);
        time++;
        continue;
      }
      break;
    }

    Process *currentProcess = remove_queue(&q); // next one

    // let's find exec time
    int execution = currentProcess->remaining_time < quantum
                        ? currentProcess->remaining_time
                        : quantum;

    // printing each time span
    for (int i = 0; i < execution; i++) {
      printf("time %d: running process %d\n", time, currentProcess->process_id);

      currentProcess->remaining_time--;
      time++;
    }

    // if there are any processes that came during exec
    while (next_process < processes->length &&
           processes->processes[next_process].arrival_time <= time) {

      if (add(&q, &processes->processes[next_process])) {
        fprintf(stderr, "Malloc failed\n");
        return 1;
      }

      next_process++;
    }

    if (currentProcess->remaining_time > 0) {
      if (add(&q, currentProcess)) {
        fprintf(stderr, "Malloc failed\n");
        return 1;
      }
    } else
      comp++;
  }

  return 0;
}
