# CPU Scheduling Simulator

A small C program that runs one workload through three CPU scheduling
algorithms and writes a timeline and summary statistics for each one:

| Algorithm | Type | Output file |
|-----------|------|-------------|
| First Come First Served (FCFS) | non-preemptive | `XINA_FCRS.txt` |
| Round Robin (RR), quantum = 2 | preemptive | `XINA_RR.txt` |
| Shortest Remaining Time First (SRTF) | preemptive | `XINA_SRTF.txt` |

See [DESIGN.md](DESIGN.md) for the design notes.

## Requirements

- A C compiler (`gcc` or `clang`) that supports C11
- `make`
- Linux, macOS or WSL (any POSIX-like environment)

## Building and running

From the project root:

```sh
make          # compile -> ./main
make run      # compile (if needed) and run the simulator
```

You can also run it directly after building:

```sh
./main
```

The program reads `processes.txt` from the **current working directory**, so
run it from the project root.

Other targets:

```sh
make clean      # remove object files and the ./main binary
make distclean  # also remove the generated XINA_*.txt files
```

To use another compiler or flags: `make CC=clang CFLAGS="-O2 -Wall"`.

## Input format: `processes.txt`

The first line is a header and is skipped. Each following line describes one
process as three comma-separated non-negative integers:

```
process_id, arrival_time, running_time
1, 0, 2
2, 1, 1
```

- `process_id`: identifier printed in the timeline
- `arrival_time`: time unit at which the process becomes ready
- `running_time`: CPU burst length in time units

Up to 256 processes are supported.

## Output

Each output file contains one line per time unit, followed by averages:

```
time 0: running process: 1
time 1: running process: 1
time 2: running process: 2

Average waiting time: 0.50
Average turnaround time: 2.00
Average cpu usage: 100.00 %
```

When no process is ready, the time unit is marked as idle. Round Robin also
prints its timeline to the terminal.

## Testing

1. Edit `processes.txt` with a workload (examples below).
2. Run `make run`.
3. Open `XINA_FCRS.txt`, `XINA_RR.txt` and `XINA_SRTF.txt` and compare the
   timelines and averages with a hand calculation.

**Idle CPU gap** (checks idle handling and CPU usage below 100%):

```
process_id, arrival_time, running_time
1, 0, 2
2, 5, 3
```

**Preemption** (SRTF should preempt process 1 when process 2 arrives; RR
should alternate every 2 time units):

```
process_id, arrival_time, running_time
1, 0, 8
2, 1, 4
3, 2, 9
4, 3, 5
```

Expected averages for the preemption workload:

| Algorithm | Avg waiting | Avg turnaround |
|-----------|-------------|----------------|
| FCFS | 8.75 | 15.25 |
| Round Robin (q = 2) | 12.75 | 19.25 |
| SRTF | 6.5 | 13.0 |

## Project layout

```
main.c / main.h               Process structs, input parsing, program entry
fcfs.c / fcfs.h               First Come First Served
round-robin.c / round-robin.h Round Robin with a linked-list FIFO queue
srtf.c / srtf.h               Shortest Remaining Time First
processes.txt                 Example input
Makefile                      Build, run and clean targets
```
