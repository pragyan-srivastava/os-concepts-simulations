# Operating Systems Concepts and Implementations

This repository contains C code examples demonstrating fundamental concepts and algorithms in Operating Systems. These examples were initially developed during my studies to deepen my understanding of OS principles. The code has been organized, de-duplicated, and refined for clarity and correctness, aiming to provide a valuable resource for students and enthusiasts.

## Table of Contents

- [Project Structure](#project-structure)
- [How to Compile and Run](#how-to-compile-and-run)
  - [Prerequisites](#prerequisites)
  - [General Compilation](#general-compilation)
  - [Running Examples](#running-examples)
- [Concepts Covered](#concepts-covered)
- [Collaborators Note](#collaborators-note)
- [License](#license)
- [Author](#author)
- [Acknowledgements](#acknowledgements)

## Project Structure

The code examples are organized into thematic directories based on core OS concepts. Within each category, you'll find C files implementing various algorithms or demonstrations related to that topic.

```
.
├── deadlock_management/
│   └── bankers_algorithm.c          # Implementation of the Banker's Algorithm
├── inter_process_communication/
│   └── pipes/                       # Examples using pipes (unnamed and named FIFOs) for IPC
│       ├── pipe.c                   # Bi-directional IPC using unnamed pipes
│       ├── fifo_writer.c            # Writer process for a named pipe (FIFO)
│       └── fifo_reader.c            # Reader process for a named pipe (FIFO)
├── process_management/
│   ├── exec_family.c                # Examples demonstrating exec() family of calls
│   ├── fork_examples/               # Examples demonstrating fork() system calls
│   │   ├── 1-fork.c                 # Basic fork() usage
│   │   ├── 1A.c                     # Parent with two children (arithmetic, file read)
│   │   ├── 1B.c                     # Process ladder hierarchy
│   │   ├── 2-multiple-fork.c        # Effect of multiple fork() calls
│   │   ├── 3-multiple-fork.c        # Selective fork() for complex trees
│   │   ├── 4-multiple-fork.c        # Complex fork() tree with visualization
│   │   ├── 5-async-fork.c           # Asynchronous execution after fork()
│   │   └── 7-pid-process.c          # Demonstrates getpid() and getppid()
│   └── wait_fork.c                  # Demonstrates wait() system calls
├── scheduling/
│   ├── cpu_scheduling/              # CPU scheduling algorithms
│   │   ├── cpu_scheduling.c         # FCFS, SJF, Round Robin
│   │   └── priority_scheduling.c    # Non-preemptive Priority Scheduling
│   └── disk_scheduling/             # Disk scheduling algorithms
│       └── disk_scheduling.c        # FCFS, SSTF, SCAN, C-SCAN, LOOK, C-LOOK
├── synchronization/
│   ├── dining_philosophers.c        # Solution to the Dining Philosophers Problem
│   ├── mutex_examples/              # Demonstrations of race conditions and mutex solutions
│   │   ├── manual_lock.c            # Incorrect manual lock (illustrates flaws)
│   │   ├── multiple_threads.c       # Race condition and mutex resolution
│   │   ├── mutex_intro.c            # Correct mutex usage
│   │   └── race_conditions.c        # Classic race condition example
│   ├── producer_consumer.c          # Solution to the Producer-Consumer Problem
│   └── reader_writer/               # Solutions to the Readers-Writers Problem
│       ├── reader_writer_readers_preference.c # Reader-preference solution
│       └── reader_writer_writers_preference.c # Writer-preference solution
└── thread_management/
    ├── basic_threads/               # Fundamental thread creation and management
    │   ├── 1-creating_thread.c      # Basic thread creation
    │   ├── 2-two_threads_different_tasks.c # Two threads performing different tasks
    │   ├── 3-creating_2_threads.c   # Creating and joining two threads
    │   └── 4-delay_in_threads.c     # Concurrent execution with delays
    ├── thread_passing_data.c        # How to safely pass data to threads
    └── thread_returning_data.c      # How to safely return data from threads
```

## How to Compile and Run

### Prerequisites

These examples are written in C and are intended to be compiled and run on a Unix-like environment. They were developed and tested primarily on **WSL (Windows Subsystem for Linux) with Ubuntu**.

You will need:
-   A C compiler (e.g., GCC).
-   `make` (optional, but recommended for larger projects).

To install GCC and make on Ubuntu/WSL:
```bash
sudo apt update
sudo apt install build-essential
```

### General Compilation

Most `.c` files can be compiled using GCC from your terminal.

For single-file examples:
```bash
gcc -o program_name source_file.c -pthread -lm
```
-   `-o program_name`: Specifies the output executable name.
-   `source_file.c`: The C source file.
-   `-pthread`: **Crucial for multi-threading examples.** Links the POSIX threads library.
-   `-lm`: **Crucial for examples using math functions.** Links the math library (e.g., for `abs` or `pow` in some algorithms).

For `fifo_writer.c` and `fifo_reader.c`, compile them separately and run them in different terminal windows:
```bash
gcc -o fifo_writer fifo_writer.c
gcc -o fifo_reader fifo_reader.c
```

### Running Examples

After compilation, you can run the executable:
```bash
./program_name
```
Some programs will require user input (e.g., number of processes, resource values). Follow the prompts in the terminal.

For the FIFO example, run `fifo_reader` in one terminal and `fifo_writer` in another.

## Concepts Covered

This repository covers key Operating Systems concepts, including:

-   **Process Management:** `fork()`, `exec()` family, `wait()`, Process IDs (PID), process hierarchy.
-   **Thread Management:** `pthread_create()`, `pthread_join()`, passing and returning data from threads, basic concurrency.
-   **Synchronization:** Race Conditions, Mutexes (`pthread_mutex_t`), Semaphores (`sem_t`), classic IPC/Synchronization Problems (Dining Philosophers, Producer-Consumer, Readers-Writers).
-   **Inter-Process Communication (IPC):** Unnamed Pipes, Named Pipes (FIFOs).
-   **Scheduling:** CPU Scheduling Algorithms (FCFS, SJF, Round Robin, Priority), Disk Scheduling Algorithms (FCFS, SSTF, SCAN, C-SCAN, LOOK, C-LOOK).
-   **Deadlock Management:** Banker's Algorithm.

## Collaborators Note

Contributions are welcome! If you'd like to improve existing examples, add new algorithms, or fix bugs, please feel free to contribute.

### How to Contribute

1.  **Fork** the repository.
2.  **Clone** your forked repository to your local machine.
3.  **Create a new branch** for your feature or bug fix: `git checkout -b feature/your-feature-name` or `git checkout -b bugfix/issue-description`.
4.  **Make your changes.**
    -   Adhere to the existing code style.
    -   Add clear and concise comments where necessary, explaining *why* something is done, especially for complex logic.
    -   Ensure your code compiles cleanly with `gcc -Wall -Wextra -pthread -lm` (or similar for specific examples) within a Unix-like environment (preferably WSL/Linux).
    -   Test your changes thoroughly.
5.  **Commit your changes** with a descriptive commit message.
6.  **Push your branch** to your forked repository.
7.  **Create a Pull Request** to the `main` branch of the original repository.

### Local Development Environment

It is highly recommended to develop and test these examples in a **WSL (Windows Subsystem for Linux) Ubuntu environment** or a native Linux distribution. This ensures compatibility with the POSIX system calls used throughout the code.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Author

**PS**

## Acknowledgements

-   My educators for their guidance.
-   Online resources and textbooks that helped in understanding these complex topics.
-   The open-source community for providing tools like GCC and Git.

---
This `README.md` aims to provide a clear and helpful overview of the repository.