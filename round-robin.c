
#include "round-robin.h"
#include "main.h"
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
  int total_exec = 0;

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

  FILE *file = fopen("XINA_RR.txt", "w");

  if (file == NULL) {
    fprintf(stderr, "File could not be opened");
    return 1;
  }

  int *compl_time = calloc(processes->length, sizeof(int));

  if (compl_time == NULL) {
    fclose(file);
    fprintf(stderr, "Could not initialize array");
    return 1;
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
        printf("time %d: No process is running rn\n", time);
        fprintf(file, "time %d: No process is running rn\n", time);
        time++;
        continue;
      }
      break;
    }

    Process *currProcess = remove_queue(&q); // next one

    // let's find exec time
    int execution = currProcess->remaining_time < quantum
                        ? currProcess->remaining_time
                        : quantum;

    // printing each time span
    for (int i = 0; i < execution; i++) {
      printf("time %d: running process %d\n", time, currProcess->process_id);
      fprintf(file, "time %d: running process: %d\n", time,
              currProcess->process_id);

      currProcess->remaining_time--;
      time++;
      total_exec++;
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

    if (currProcess->remaining_time > 0) {
      if (add(&q, currProcess)) {
        fprintf(stderr, "Malloc failed\n");
        return 1;
      }
    } else {
      compl_time[currProcess - processes->processes] = time;
      comp++;
    }
  }

  double total_wait = 0;
  double total_turn = 0;

  for (int i = 0; i < processes->length; i++) {
    int turn = compl_time[i] - processes->processes[i].arrival_time;
    int wait = turn - processes->processes[i].running_time;
    total_wait += wait;
    total_turn += turn;
  }

  fprintf(file, "\nAvarage wait time : %.2f\n", total_wait / processes->length);
  fprintf(file, "Avarage turn time: %.2f\n", total_turn / processes->length);
  fprintf(file, "Avarage CPU usage : %.2f %%\n", time > 0 ? (double)total_exec / time * 100 : 0);

  free(compl_time);
  fclose(file);
  return 0;
}