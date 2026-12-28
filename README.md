# Operating Systems in C

This repository contains 31 C programs I wrote during my college Operating Systems course. They cover process creation, threads, synchronization, inter-process communication, scheduling and deadlock avoidance.

Some examples use Linux system calls and POSIX threads. Others simulate scheduling and resource allocation algorithms. The race condition and manual lock examples deliberately demonstrate what can go wrong when threads share data.

## Repository structure

All C programs are under [os_concepts](os_concepts/). The [source guide](os_concepts/README.md) lists each file, its inputs and any known limitations.

| Directory | Programs | Topics |
| --- | ---: | --- |
| [Process management](os_concepts/process_management/) | 10 | Process creation, parent-child relationships, PIDs, `exec` and `wait` |
| [Thread management](os_concepts/thread_management/) | 6 | Creating and joining threads, passing arguments and returning results |
| [Synchronization](os_concepts/synchronization/) | 8 | Race conditions, mutexes, semaphores and classical synchronization problems |
| [Inter-process communication](os_concepts/inter_process_communication/pipes/) | 3 | Unnamed pipes and named pipes (FIFOs) |
| [Scheduling](os_concepts/scheduling/) | 3 | CPU and disk scheduling algorithms |
| [Deadlock management](os_concepts/deadlock_management/) | 1 | Banker's algorithm, safe sequences and resource requests |

## Getting started

Use Linux or Ubuntu on Windows Subsystem for Linux (WSL). On Ubuntu, install GCC and Python 3 with the following commands. Python is only needed for the regression tests.

```bash
sudo apt update
sudo apt install build-essential python3
```

Run the examples below from the repository root. Each C file builds into a separate executable.

### Processes

Start with [1-fork.c](os_concepts/process_management/fork_examples/1-fork.c) to see how a parent and child continue from the same call to `fork()`.

```bash
gcc -Wall -Wextra os_concepts/process_management/fork_examples/1-fork.c -o fork.out
./fork.out
```

The child receives zero from `fork()`. The parent receives the child's process ID. Either process can print first.

Compare [5-async-fork.c](os_concepts/process_management/fork_examples/5-async-fork.c) with [wait_fork.c](os_concepts/process_management/wait_fork.c) to see how waiting for the child changes the output order.

### Threads and synchronization

Use `-pthread` when compiling programs that use POSIX threads.

```bash
gcc -Wall -Wextra os_concepts/synchronization/mutex_examples/mutex_intro.c -pthread -o mutex.out
./mutex.out
```

Two threads increment a shared counter 200,000 times each. The mutex protects every increment, so the expected final count is 400,000.

The synchronization directory also includes Dining Philosophers, Producer-Consumer and Readers-Writers. The two Readers-Writers examples illustrate how giving preference to readers or writers affects access to a shared file.

### Inter-process communication

The [unnamed pipe example](os_concepts/inter_process_communication/pipes/pipe.c) uses two pipes so a parent and child can exchange messages. The FIFO example uses two separate programs.

```bash
gcc -Wall -Wextra os_concepts/inter_process_communication/pipes/fifo_reader.c -o reader.out
gcc -Wall -Wextra os_concepts/inter_process_communication/pipes/fifo_writer.c -o writer.out
```

1. Make sure the working directory has no existing file named `myfifo`.
2. Start `./reader.out` in one terminal.
3. Open a second terminal in the same directory and run `./writer.out`.
4. Enter a message in the writer and check the reader's output. Type `exit` in the writer to close the FIFO.

### CPU scheduling

The [CPU scheduling program](os_concepts/scheduling/cpu_scheduling/cpu_scheduling.c) compares First Come First Served (FCFS), Round Robin and non-preemptive Shortest Job First (SJF).

```bash
gcc -Wall -Wextra os_concepts/scheduling/cpu_scheduling/cpu_scheduling.c -o cpu.out
printf '3\n0 0 0\n8 1 1\n' | ./cpu.out
```

The first line gives the number of processes. The second gives their arrival times, and the third gives their CPU burst times.

In this example, all three processes arrive together. P1 needs eight units of CPU time, while P2 and P3 need one each. Compare P2's response time across the three policies.

| Policy | Time before P2 first runs |
| --- | ---: |
| FCFS | 8 |
| Round Robin with a quantum of 2 | 2 |
| SJF | 0 |

[Priority scheduling](os_concepts/scheduling/cpu_scheduling/priority_scheduling.c) runs separately. A smaller priority number indicates a higher priority.

### Disk scheduling

The [disk scheduling program](os_concepts/scheduling/disk_scheduling/disk_scheduling.c) compares FCFS, SSTF, SCAN, C-SCAN, LOOK and C-LOOK. Enter the number of requests, the request sequence and the initial head position. The program reports total head movement for each policy.

### Deadlock avoidance

[Banker's algorithm](os_concepts/deadlock_management/bankers_algorithm.c) uses the current allocation, maximum demand and available resources to find safe completion sequences.

```bash
gcc -Wall -Wextra os_concepts/deadlock_management/bankers_algorithm.c -o banker.out
./banker.out
```

Run `./banker.out --request` to check a specific resource request. Start with a small number of processes because the number of possible safe sequences can grow quickly.

## Notes on running the examples

- Output order can vary between runs when processes or threads execute concurrently.
- Use a scratch directory for file-based examples. The writer-preference program clears `file.txt` when it starts.
- Use Ctrl+C to stop continuous examples such as the unnamed pipe chat and writer-preference simulation.

## Regression tests

```bash
python3 tests/regression.py
```

The test suite compiles all 31 programs in a temporary directory and checks selected scheduling, resource allocation, file, FIFO and synchronization cases.

## Contributing

Suggestions, corrections and new examples are welcome. Please include a small test case and the expected behavior with your pull request.

## License

This project is available under the [MIT License](LICENSE).
