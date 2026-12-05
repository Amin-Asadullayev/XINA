# Design Notes

## Goal

Simulate how a single CPU schedules a fixed set of processes under three
algorithms (FCFS, Round Robin, SRTF), and report for each one a per-time-unit
timeline, the average waiting time, the average turnaround time and the CPU
usage.

## Overall structure

The program is split into one module per algorithm, plus a shared core:

```
            processes.txt
                  │
                  ▼
   main.c: get_processes() ──► Process_r { Process*, length }
                  │
      ┌───────────┼───────────┐
      ▼           ▼           ▼
   fcfs()   round_robin()   srtf()
      │           │           │
      ▼           ▼           ▼
XINA_FCRS.txt XINA_RR.txt XINA_SRTF.txt
```

- **`main.h` / `main.c`**: define the shared data types, parse the input file
  and call each scheduler in turn on the same workload.
- **`fcfs.c`**, **`round-robin.c`**, **`srtf.c`**: each has one entry point
  that takes a `Process_r*`, runs the simulation and writes its own output
  file. They do not depend on each other.

Keeping each algorithm in its own file let group members develop them on
separate branches (`fcfs`, `round-robin`, `srtf`) and merge them without
conflicts. The only shared contract is the `Process` struct and the
`Process_r` wrapper.

## Data structures

```c
typedef struct process_info {
    int process_id;
    int arrival_time;
    int running_time;    // total CPU burst
    int remaining_time;  // burst still left; changed by preemptive schedulers
} Process;

typedef struct process_return {
    Process* processes;  // heap array, owned by main()
    int length;
} Process_r;
```

`remaining_time` sits in `Process` itself so the preemptive algorithms can
track progress without a separate array. `running_time` is never changed, so
waiting time can always be computed as `turnaround - running_time`.

## Simulation model

- Time is **discrete**: the simulation advances in whole time units, and one
  output line is written per unit. This makes the timeline easy to read and to
  check by hand.
- There is a single CPU. Context switches take no time.
- If no process is ready, the CPU is **idle** for that unit, and the unit
  still counts toward total time.
- Metrics (same definitions in all three modules):
  - turnaround = completion time − arrival time
  - waiting = turnaround − running time
  - CPU usage = busy time units / total elapsed time units × 100%

## Input parsing

`get_processes()` reads `processes.txt` line by line with `fgets`, skips the
header line, and parses three comma-separated integers per line by hand,
ignoring spaces. A fixed buffer of 256 `Process` entries is allocated, which
caps the workload at 256 processes. Parsing by hand instead of with `sscanf`
tolerates spacing differences such as `1,0,2` and `1, 0, 2`.

## Algorithms

### First Come First Served (`fcfs.c`)

- Non-preemptive.
- Copies the process array, then sorts the copy by arrival time with
  **insertion sort**, which is stable, so processes that arrive at the same
  time keep their input order.
- Walks the sorted list: idles until the next process arrives, then runs it to
  completion.
- Works on a private copy, so it leaves the shared array unchanged.

### Round Robin (`round-robin.c`)

- Preemptive, time quantum `QUANTUM = 2` (compile-time constant in
  `round-robin.h`).
- Uses a **linked-list FIFO queue** (`Queue`, `Process_node`, `add`,
  `remove_queue`) that holds pointers into the process array, so updates to
  `remaining_time` reach the original entries.
- Sorts the shared array by arrival time (bubble sort, stable) so new
  arrivals can be admitted with a single `next_process` index.
- Each step:
  1. Admit every process with `arrival_time <= time`.
  2. If the queue is empty, mark the unit idle and advance time.
  3. Otherwise dequeue a process and run it for `min(remaining, quantum)`
     units.
  4. Admit processes that arrived during that slice **before** putting the
     preempted process back at the tail. This is the usual textbook
     convention: a new arrival goes ahead of the process that was just
     preempted.
  5. If the process finished, record its completion time in `compl_time[]`.
     The index comes from pointer arithmetic against the array base.
- Also prints the timeline to stdout.

### Shortest Remaining Time First (`srtf.c`)

- Preemptive version of Shortest Job First.
- Resets `remaining_time = running_time` for every process at the start, so
  it gives correct results even when run after Round Robin, which used up
  `remaining_time`.
- At every time unit it scans all arrived, unfinished processes and runs the
  one with the smallest remaining time for one unit. Checking every unit makes
  preemption automatic: a newly arrived shorter job wins at the next unit.
- Ties go to the process that comes first in the array, which is the earliest
  arrival because Round Robin sorted the array earlier.
- O(n) per time unit, which is fine for a teaching-sized workload.

## Execution order and shared state

`main()` calls `fcfs → round_robin → srtf` on the same `Process_r`:

- `fcfs` only reads the shared array.
- `round_robin` sorts it in place and sets `remaining_time` to 0 for every
  process.
- `srtf` restores `remaining_time` before it starts.

Any new algorithm added after Round Robin must likewise reset
`remaining_time` before it uses it.

## Output

Each algorithm writes to its own file in the working directory
(`XINA_FCRS.txt`, `XINA_RR.txt`, `XINA_SRTF.txt`), so the three results can be
compared side by side. Each file has the timeline, a blank line, and then the
three metrics.

## Known limitations and possible improvements

- At most 256 processes, and only non-negative integer times.
- The quantum is fixed at compile time. It could be read from the command
  line instead.
- `main()` still has a debug `printf` of `ps.processes[1].arrival_time`,
  which reads past the data if the input has fewer than two processes (or if
  `processes.txt` is missing). It should be removed.
- Idle lines and metric labels are worded differently in each module, and
  some labels are misspelled ("Avarage"). Precision also varies (`%.1f` in
  SRTF, `%.2f` elsewhere). A shared output helper would make them consistent.
- The FCFS output file is named `XINA_FCRS.txt`, not `XINA_FCFS.txt`.
- In Round Robin, if a `malloc` fails part-way through, the function returns
  without closing the file or freeing the queue.
