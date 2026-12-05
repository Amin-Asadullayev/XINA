# CPU Scheduling Simulator

A small C program that runs the given process workload through three scheduling algorithms and writes a timeline and summary statistics for each one:

| Algorithm | Type | Output file |
|-----------|------|-------------|
| First Come First Served (FCFS) | non-preemptive | `XINA_FCRS.txt` |
| Round Robin (RR)| preemptive | `XINA_RR.txt` |
| Shortest Remaining Time First (SRTF) | preemptive | `XINA_SRTF.txt` |

See [docs/DESIGN.md](docs/DESIGN.md) for the design notes and
[presentation/XINA.pdf](presentation/XINA.pdf) for the project presentation.

## Requirements

- A C compiler (`gcc` or `clang`) that supports C11
- `make`
- Linux, macOS or WSL

## Building and running

The sources and the `Makefile` are in `src/` folder:

```sh
cd src
make        # For compiling
make run    # For compiling and running
```

You can also run it directly after building:

```sh
./main
```

The program reads `processes.txt` and writes to the 3 respective `XINA_*.txt` files, so run it from `src/`.

Other targets:

```sh
make clean  # Cleaning compiled files
make cleanall # Cleaning compiled files and outputs altogether
```

You can use another compiler or flags: `make CC=clang CFLAGS="-O2 -Wall"`.

For all options, please read the `Makefile`

## Runtime logic

### Input

The first line is a header, therefore is skipped, then each following line describes one process as three comma-separated non-negative integers:

```
process_id, arrival_time, running_time
1, 0, 2
2, 1, 1
```

- `process_id`: PID
- `arrival_time`: Arrival time
- `running_time`: Burst time

Up to 256 processes are supported. However, you can change `MAXSIZE` inside [src/main.h](src/main.h).

### Output

Each output file contains one line per time unit, followed by statistic summaries:

```
time 0: running process: 1
time 1: running process: 1
time 2: running process: 2

Average waiting time: 0.50
Average turnaround time: 2.00
Average cpu usage: 100.00 %
```

## Testing

1. Edit `src/processes.txt`.
2. Run `make run` from `src/`.
3. Open `XINA_FCRS.txt`, `XINA_RR.txt` and `XINA_SRTF.txt` and look at the
   timelines and averages.


### Example workload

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
README.md
docs/
  DESIGN.md                     Design notes
presentation/
  XINA.pdf                      Project presentation
src/
  main.c / main.h               Process structs, input parsing, program entry
  fcfs.c / fcfs.h               First Come First Served
  round-robin.c / round-robin.h Round Robin
  srtf.c / srtf.h               Shortest Remaining Time First
  processes.txt                 Example input
  Makefile                      Build, run and clean targets
```
