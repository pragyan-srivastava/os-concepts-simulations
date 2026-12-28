# Operating Systems in C

31 programs from my operating systems coursework covering processes, threads, synchronization, IPC, scheduling and deadlock avoidance.

See the [source guide](os_concepts/README.md) for individual programs, inputs and known limitations.

## Quick start

From the repository root on Linux or WSL with GCC, run the CPU scheduling example.

```bash
gcc -Wall -Wextra os_concepts/scheduling/cpu_scheduling/cpu_scheduling.c -o cpu.out
printf '3\n0 0 0\n8 1 1\n' | ./cpu.out
```

The input gives the process count, arrival times and CPU burst times. The program compares FCFS, Round Robin and SJF.

Use `-pthread` when compiling thread and synchronization examples. Run `python3 tests/regression.py` to build all examples and run the regression checks.

[MIT License](LICENSE)
