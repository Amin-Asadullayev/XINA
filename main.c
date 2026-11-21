#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct process_info {
  int process_id;
  int arrival_time;
  int running_time;
} Process;

typedef struct process_return {
    Process* processes;
    int length;
} Process_r;

Process_r get_processes() {
  FILE *p_file = fopen("processes.txt", "r");
  if (p_file == NULL) {
    fprintf(stderr, "processes.txt could not be opened\n");
    return (Process_r){NULL, 0};
  }
  char buffer[256];
  Process *result = malloc(256 * sizeof(Process));
  int pid, a_t, r_t;
  int pcount = 0;
  while (fgets(buffer, sizeof(buffer), p_file)) {
    if (!pcount){
        pcount++;
      continue;
    }
    int temp = 0;
    int i = 0;
    for (i; i < strlen(buffer); ++i) {
      if (buffer[i] == ' ')
        continue;
      if ('0' <= buffer[i] && buffer[i] <= '9')
        temp = temp * 10 + (buffer[i] - '0');
      else if (buffer[i] == ',')
        break;
    }
    pid = temp;
    temp = 0;
    for (i++; i < strlen(buffer); ++i) {
      if (buffer[i] == ' ')
        continue;
      if ('0' <= buffer[i] && buffer[i] <= '9')
        temp = temp * 10 + (buffer[i] - '0');
      else if (buffer[i] == ',')
        break;
    }
    a_t = temp;
    temp = 0;
    for (i++; i < strlen(buffer); ++i) {
      if (buffer[i] == ' ')
        continue;
      if ('0' <= buffer[i] && buffer[i] <= '9')
        temp = temp * 10 + (buffer[i] - '0');
      else if (buffer[i] == ',')
        break;
    }
    r_t = temp;
    result[pcount-1] = (Process){pid, a_t, r_t};
    pcount++;
  }
  fclose(p_file);
  return (Process_r){result, pcount-1};
};

int main() {
  Process_r ps = get_processes();
  printf("%d\n", ps.processes[1].arrival_time);
  free(ps.processes);
  return 0;
}