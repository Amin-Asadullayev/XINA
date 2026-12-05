#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"
#include "round-robin.h"
#include "srtf.h"
#include "fcfs.h"

Process_r get_processes() {
  FILE *p_file = fopen("processes.txt", "r");
  if (p_file == NULL) {
    fprintf(stderr, "processes.txt could not be opened\n");
    return (Process_r){NULL, 0};
  }
  char buffer[256];
  Process *result = malloc(MAXSIZE * sizeof(Process));
  if (result == NULL) {
    fclose(p_file);
    return (Process_r){NULL, 0};
}
  int pid, a_t, r_t;
  int pcount = 0;
  while (fgets(buffer, sizeof(buffer), p_file)) {
    if (!pcount){
        pcount++;
      continue;
    }
    int temp = 0;
    size_t i = 0;
    for (; i < strlen(buffer); ++i) {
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
    result[pcount-1] = (Process){pid, a_t, r_t, r_t};
    pcount++;
  }
  fclose(p_file);
  return (Process_r){result, pcount-1};
};

int main() {
  Process_r ps = get_processes();
  fcfs(&ps);
  round_robin(&ps);
  srtf(&ps); 
  free(ps.processes);
  return 0;
}