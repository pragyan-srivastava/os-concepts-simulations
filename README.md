# Operating Systems Concepts and Implementations

This repository contains 31 C programs I wrote while studying Operating Systems in college. The examples use Linux system calls and POSIX threads to explore how processes communicate, how threads share data and how the operating system coordinates their work. Other programs simulate CPU scheduling, disk scheduling and resource allocation.

If you're new to the repository, start with [the basic fork example](#running-examples). It shows how a single call creates two processes that continue from the same line of code.

## Table of Contents

- [Project Structure](#project-structure)
- [How to Compile and Run](#how-to-compile-and-run)
  - [Prerequisites](#prerequisites)
  - [General Compilation](#general-compilation)
  - [Running Examples](#running-examples)
- [Concepts Covered](#concepts-covered)
- [License](#license)
- [Author](#author)
- [Acknowledgements](#acknowledgements)

## Project Structure

The [os_concepts](os_concepts/) directory groups the programs by topic. Each source file builds into a separate executable.

```text
os_concepts/
├── deadlock_management/
│   └── bankers_algorithm.c                    # Enumerate safe sequences or check a request
├── inter_process_communication/
│   └── pipes/                                 # Examples using pipes (unnamed and named FIFOs) for IPC
│       ├── pipe.c                             # Bi-directional IPC using unnamed pipes
│       ├── fifo_writer.c                      # Writer process for a named pipe (FIFO)
│       └── fifo_reader.c                      # Reader process for a named pipe (FIFO)
├── process_management/
│   ├── exec_family.c                          # Replace the current program with ls using execl()
│   ├── fork_examples/                         # Examples demonstrating fork() system calls
│   │   ├── 1A.c                               # Parent with two children (arithmetic, file read)
│   │   ├── 1B.c                               # Create a chain of parent and child processes
│   │   ├── 1-fork.c                           # Basic fork() usage
│   │   ├── 2-multiple-fork.c                  # Effect of multiple fork() calls
│   │   ├── 3-multiple-fork.c                  # Only the first child forks again
│   │   ├── 4-multiple-fork.c                  # Trace nested forks by counting greetings
│   │   ├── 5-async-fork.c                     # Asynchronous execution after fork()
│   │   └── 7-pid-process.c                    # Demonstrates getpid() and getppid()
│   └── wait_fork.c                            # Wait for the child before the parent counts
├── scheduling/
│   ├── cpu_scheduling/                        # CPU scheduling algorithms
│   │   ├── cpu_scheduling.c                   # FCFS, SJF, Round Robin
│   │   └── priority_scheduling.c              # Non-preemptive Priority Scheduling
│   └── disk_scheduling/                       # Disk scheduling algorithms
│       └── disk_scheduling.c                  # FCFS, SSTF, SCAN, C-SCAN, LOOK, C-LOOK
├── synchronization/
│   ├── dining_philosophers.c                  # Order fork acquisition and limit admission
│   ├── mutex_examples/                        # Demonstrations of race conditions and mutex solutions
│   │   ├── multiple_threads.c                 # Combine local counts under a mutex
│   │   ├── race_conditions.c                  # Classic race condition example
│   │   ├── manual_lock.c                      # Incorrect manual lock (illustrates flaws)
│   │   └── mutex_intro.c                      # Correct mutex usage
│   ├── producer-consumer.c                    # Coordinate access to a circular buffer
│   └── reader_writer/                         # Solutions to the Readers-Writers Problem
│       ├── reader_writer_readers_preference.c # Reader-preference solution
│       └── reader_writer_writers_preference.c # Writer-preference solution
└── thread_management/
    ├── basic_threads/                         # Fundamental thread creation and management
    │   ├── 1-creating_thread.c                # Basic thread creation
    │   ├── 2-creating_2_threads.c             # Add and multiply the same two inputs
    │   ├── 3-creating_2_threads.c             # Creating and joining two threads
    │   └── 4-delay_in_threads.c               # Concurrent execution with delays
    ├── thread_passing_data.c                  # Pass each worker its own array index
    └── thread_returning_data.c                # Collect heap-allocated results with pthread_join()
```

## How to Compile and Run

### Prerequisites

I developed and tested these examples on Ubuntu using **Windows Subsystem for Linux (WSL)**. You can also run them on native Linux with GCC.

On Ubuntu, install the build tools with the following commands.

```bash
sudo apt update
sudo apt install build-essential
```

### General Compilation

Run the commands below from the repository root. To compile any example, replace `source_file.c` with its path from the project tree.

```bash
gcc -Wall -Wextra source_file.c -o program.out
./program.out
```

- `-Wall -Wextra` enables common compiler warnings.
- `-o program.out` names the executable.
- Add `-pthread` when compiling the thread and synchronization examples.

### Running Examples

#### Create a process

```bash
gcc -Wall -Wextra os_concepts/process_management/fork_examples/1-fork.c -o fork.out
./fork.out
```

On success, `fork()` returns zero to the child and the child's process ID to the parent. Both execute the next statement. Either can print first.

Compare [5-async-fork.c](os_concepts/process_management/fork_examples/5-async-fork.c) with [wait_fork.c](os_concepts/process_management/wait_fork.c) to see how `wait()` changes the order of the output.

#### Protect a shared counter

```bash
gcc -Wall -Wextra os_concepts/synchronization/mutex_examples/mutex_intro.c -pthread -o mutex.out
./mutex.out
```

Two threads increment the same counter 200,000 times each. The mutex protects each increment, so the final count should be 400,000. The examples in `race_conditions.c` and `manual_lock.c` deliberately contain data races. A correct-looking result in one run does not make those programs safe.

#### Exchange messages through a named pipe

```bash
gcc -Wall -Wextra os_concepts/inter_process_communication/pipes/fifo_reader.c -o reader.out
gcc -Wall -Wextra os_concepts/inter_process_communication/pipes/fifo_writer.c -o writer.out
```

1. Open two terminals in the same directory. Make sure it contains no existing file named `myfifo`.
2. Run `./reader.out` in the first terminal. It waits for a writer.
3. Run `./writer.out` in the second terminal and type a message. Check the first terminal for the output.
4. Type `exit` in the writer to close and remove the FIFO.

#### Compare CPU scheduling algorithms

```bash
gcc -Wall -Wextra os_concepts/scheduling/cpu_scheduling/cpu_scheduling.c -o cpu.out
printf '3\n0 0 0\n8 1 1\n' | ./cpu.out
```

This program reads three lines without prompting. The first gives the number of processes, the second gives their arrival times and the third gives their CPU burst times.

All three processes arrive together. P1 needs eight units of CPU time, while P2 and P3 need one each. Look at P2's response time (RT) to see how long it waits for its first turn.

| Scheduling algorithm | P2 response time |
| --- | ---: |
| First Come First Served (FCFS) | 8 units |
| Round Robin (quantum of 2) | 2 units |
| Shortest Job First (SJF) | 0 units |

Try changing the arrival times to `0 1 1`. Why does P2 now wait under SJF? This implementation lets a running job finish before selecting the next one.

#### File and input requirements

- `1A.c` reads `file1.txt` and `file2.txt` from the working directory. Create both before running it.
- Run the readers-writers examples in a scratch directory. Reader preference appends to `file.txt`, while writer preference clears it at startup.
- Use Ctrl+C to stop `pipe.c` and the writer-preference example. Both run continuously.

To compile all 31 programs and run the [regression checks](tests/regression.py), use `python3 tests/regression.py` from the repository root. Python 3 is only needed for testing.

## Concepts Covered

- **[Process Management](os_concepts/process_management/)** covers process creation with `fork()`, program replacement with `execl()`, parent-child relationships, process IDs and `wait()`.
- **[Thread Management](os_concepts/thread_management/)** covers `pthread_create()`, `pthread_join()`, passing arguments and collecting return values.
- **[Synchronization](os_concepts/synchronization/)** explores race conditions, mutexes and semaphores through shared counters, Dining Philosophers, Producer-Consumer and both reader and writer preference.
- **[Inter-Process Communication](os_concepts/inter_process_communication/pipes/)** demonstrates two-way communication using two unnamed pipes and communication between separate programs using a named pipe (FIFO).
- **[CPU Scheduling](os_concepts/scheduling/cpu_scheduling/)** compares FCFS, non-preemptive SJF and Round Robin. The separate priority scheduler runs the ready process with the lowest priority number first.
- **[Disk Scheduling](os_concepts/scheduling/disk_scheduling/)** compares total head movement for FCFS, SSTF, SCAN, C-SCAN, LOOK and C-LOOK. Use cylinder numbers from 0 to 199.
- **[Deadlock Management](os_concepts/deadlock_management/)** uses Banker's algorithm to list safe completion sequences. Run the executable with `--request` to evaluate one resource request instead. Enter the zero-based process index and request vector after the allocation, maximum demand and available resources.

## License

This project is distributed under the [MIT License](LICENSE).

## Author

**PS**

## Acknowledgements

Thank you to my instructors for their guidance, the authors of the textbooks and online resources I learned from, and the open-source community behind tools such as GCC and Git.
