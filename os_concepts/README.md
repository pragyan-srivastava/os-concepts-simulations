# C source guide

See the [project README](../README.md) for build instructions. Paths below are relative to this directory. Use small, valid inputs. Several programs assume successful input, allocation and system calls.

## Scheduling

- [CPU scheduling](scheduling/cpu_scheduling/cpu_scheduling.c) reads a process count, all arrival times, then all burst times without prompts. It runs FCFS, Round Robin (quantum 2) and non-preemptive SJF. Use 1-1000 processes with nonnegative arrivals and positive bursts. The latest arrival plus total burst time must fit in a signed int.
- [Priority scheduling](scheduling/cpu_scheduling/priority_scheduling.c) accepts 1-10 processes, one arrival, burst and priority triple per process. Smaller numbers win. Ties favor earlier arrivals, then input order. A running job finishes before the next selection.
- [Disk scheduling](scheduling/disk_scheduling/disk_scheduling.c) reads a request count, cylinder sequence and initial head position. It prints total head movement for FCFS, SSTF, SCAN, C-SCAN, LOOK and C-LOOK. Use cylinders 0-199. Sweeps start upward. SCAN reaches 199 even if all requests are already served. C-SCAN also counts the return to 0.

For a single CPU burst, turnaround (TAT) is completion (CT) minus arrival (AT). Waiting (WT) is turnaround minus burst (BT). Response (RT) is first start minus arrival.

**Round Robin ordering.** Jobs enter in arrival order, with input order breaking ties. Jobs arriving exactly at a slice boundary join before the expired job returns to the queue. A circular queue reuses slots.

## Processes

- [Basic fork](process_management/fork_examples/1-fork.c) compares the child's zero return with the child PID returned to the parent.
- [Two children](process_management/fork_examples/1A.c) takes two integers. One child adds them and another reads `file1.txt` and `file2.txt`. Supply both in the working directory.
- [Process ladder](process_management/fork_examples/1B.c) takes a depth. Only the child continues to the next level. Start with 3.
- [Repeated forks](process_management/fork_examples/2-multiple-fork.c) illustrates separate copies of a counter. [Conditional forks](process_management/fork_examples/3-multiple-fork.c) and [nested forks](process_management/fork_examples/4-multiple-fork.c) print greetings. Sketch the trees and predict 3 and 7 greetings respectively if all forks succeed.
- Compare [interleaved counting](process_management/fork_examples/5-async-fork.c) with [waiting for the child](process_management/wait_fork.c). The latter delays the parent's 6-10 until the child finishes 1-5.
- [Process IDs](process_management/fork_examples/7-pid-process.c) prints process and parent IDs.
- [Program replacement](process_management/exec_family.c) runs `execl` with `/bin/ls -l`. Other variants appear in comments. A successful call retains the PID and never returns.

## Pipes

[Parent and child chat](inter_process_communication/pipes/pipe.c) uses two one-way pipes. Alternate short messages starting with the parent. Stop with Ctrl+C.

For the named pipe, compile from the repository root and run the two executables in separate terminals sharing a fresh working directory with no existing `myfifo`.

```bash
gcc os_concepts/inter_process_communication/pipes/fifo_reader.c -o /tmp/os-reader.out
gcc os_concepts/inter_process_communication/pipes/fifo_writer.c -o /tmp/os-writer.out
```

Start [the reader](inter_process_communication/pipes/fifo_reader.c) with `/tmp/os-reader.out`, then [the writer](inter_process_communication/pipes/fifo_writer.c) with `/tmp/os-writer.out`. Send one short line at a time. Type `exit` in the writer to close and unlink the FIFO. The reader uses NUL separators to handle messages split across reads or delivered together.

## Threads

- [One worker](thread_management/basic_threads/1-creating_thread.c) creates and joins a thread.
- [Two tasks](thread_management/basic_threads/2-creating_2_threads.c) shares two input integers for addition and multiplication.
- [Worker IDs](thread_management/basic_threads/3-creating_2_threads.c) passes distinct IDs to the same routine. [Delayed workers](thread_management/basic_threads/4-delay_in_threads.c) each sleep for three seconds.
- [Passing data](thread_management/thread_passing_data.c) allocates a separate prime array index for each worker to free.
- [Returning data](thread_management/thread_returning_data.c) retrieves five heap-allocated dice results with `pthread_join` and frees them. The caller assumes each result is non-null.

## Synchronization

- [Unsynchronized increments](synchronization/mutex_examples/race_conditions.c) and [a manual flag](synchronization/mutex_examples/manual_lock.c) contain data races. C gives no defined result, even if a run prints the expected count. Checking a flag and setting it later allows both workers to enter.
- [Per-increment locking](synchronization/mutex_examples/mutex_intro.c) protects 400000 increments. [Local accumulation](synchronization/mutex_examples/multiple_threads.c) combines three local totals under a mutex for 300000. The workloads differ.
- [Producer-consumer](synchronization/producer-consumer.c) uses two producers, two consumers and a five-slot circular buffer. Semaphores count free and occupied slots. A mutex protects buffer updates.
- [Dining philosophers](synchronization/dining_philosophers.c) limits admission to four of five workers and acquires lower-numbered forks first. Main joins all five workers after two meals each.
- [Reader preference](synchronization/reader_writer/reader_writer_readers_preference.c) appends to `file.txt`. The program creates the file if missing and reads in chunks.
- [Writer preference](synchronization/reader_writer/reader_writer_writers_preference.c) **truncates file.txt at startup** and runs until Ctrl+C. Once a writer registers, existing readers finish but new readers wait until no writer is active or waiting. Sustained writes can starve readers.

## Deadlock avoidance

[Banker's safety check](deadlock_management/bankers_algorithm.c) reads process and resource type counts (1-10 each), allocation and maximum matrices, then the available vector. Use nonnegative values with allocation at most maximum. Start with three processes because the number of sequences can grow factorially.

It prints every safe completion order by trying a process whose remaining needs fit, releasing its allocation and backtracking. An empty list means the state is unsafe under the declared maxima. That alone does not prove a current deadlock.

Run with `--request` to check one request instead. After the usual inputs, enter a zero-based process index and one amount per resource type. Requests exceeding remaining need are invalid. A request waits if resources are unavailable or the provisional allocation is unsafe. A grant prints one safe sequence.
