# CPU Scheduler Simulator

A C++ simulator for comparing CPU scheduling algorithms. This project demonstrates how different scheduling policies affect process turnaround time, waiting time, and response time.

## Features

- **Multiple Scheduling Algorithms:**

  - FIFO (First Come First Serve)
  - SJF (Shortest Job First) - Non-preemptive
  - Priority Scheduling - Non-preemptive
  - Round Robin (RR) with configurable time quantum

- **Performance Metrics:**

  - Average Turnaround Time
  - Average Waiting Time
  - Average Response Time
  - CPU Utilization
  - Throughput

- **Visual Output:**
  - Gantt chart for each algorithm
  - Detailed process statistics
  - Comparison table highlighting best performers

## Requirements

- C++17 compatible compiler (g++ or clang++)
- Make build system

## Building

```bash
# Build debug version (default)
make

# Build optimized release version
make release

# Clean build artifacts
make clean

# Rebuild from scratch
make rebuild
```

## Usage

### Running with Default Input

```bash
# Build and run with pid.txt
make run

# Or run directly after building
./scheduler_sim
```

### Running with Custom Input File

```bash
# Using make
make run-file FILE=my_processes.txt

# Or run directly
./scheduler_sim my_processes.txt
```

## Input File Format

The input file should contain one process per line with the following format:

```
<PID> <Arrival_Time> <Burst_Time> <Priority>
```

### Example Input (pid.txt)

```
101 0 3 1
102 2 6 4
103 4 4 3
104 6 5 2
105 8 2 5
```

### Field Descriptions

| Field        | Description                                      |
| ------------ | ------------------------------------------------ |
| PID          | Unique process identifier (integer)              |
| Arrival_Time | Time when process arrives in ready queue         |
| Burst_Time   | CPU time required by the process                 |
| Priority     | Process priority (lower value = higher priority) |

**Notes:**

- Empty lines are ignored
- Lines starting with `#` are treated as comments

## Project Structure

```
scheduler_simulator/
├── Makefile              # Build configuration
├── README.md             # This file
├── pid.txt               # Sample input file
├── main.cpp              # Entry point
├── scheduler.h           # Base scheduler class definition
├── scheduler.cpp         # Scheduler implementation (metrics, printing)
├── process.h             # Process data structure
├── utils.h               # Utility functions (file parsing)
├── fifo_scheduler.h      # FIFO algorithm implementation
├── sjf_scheduler.h       # SJF algorithm implementation
├── priority_scheduler.h  # Priority algorithm implementation
└── rr_scheduler.h        # Round Robin algorithm implementation
```

## Extending the Simulator

To add a new scheduling algorithm:

1. Create a new header file (e.g., `my_scheduler.h`)
2. Inherit from the `Scheduler` base class
3. Implement the `run()` method
4. Add it to `main.cpp`:

```cpp
#include "my_scheduler.h"
// ...
schedulers.push_back(std::make_unique<My_Scheduler>());
```

## Algorithm Details

### FIFO (First Come First Serve)

Processes are executed in the order they arrive. Simple but can lead to convoy effect.

### SJF (Shortest Job First)

Selects the process with the shortest burst time. Optimal for minimizing average waiting time but requires knowing burst times in advance.

### Priority Scheduling

Processes with higher priority (lower priority number) are executed first. Can cause starvation of low-priority processes.

### Round Robin

Each process gets a fixed time quantum. Provides fair CPU sharing and good response time for interactive systems.

## License

This project is open source for educational purposes and available under the [MIT License](LICENSE).
