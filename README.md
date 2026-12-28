# SystemsLab | Operating systems in C

These 31 C programs grew out of my operating systems coursework. Some use real Linux processes, threads and pipes. Others calculate what would happen under simplified scheduling and resource allocation rules. Several examples deliberately illustrate mistakes.

Browse the [source guide](os_concepts/README.md) for every program, its inputs and known limitations.

## Interactive CPU scheduling lab

With Node.js 20 or newer, run the following from the repository root. The lab has no npm dependencies.

```sh
node lab/server.mjs
```

Open [SystemsLab](http://127.0.0.1:5173/), [guided lessons](http://127.0.0.1:5173/#lessons) or the [playground](http://127.0.0.1:5173/#lab). Stop the server with Ctrl+C.

Try entering a word in the first simulation. Advance to the next event and then one tick. Disable preemption and repeat. Compare how long the editor waits. Each lesson has an article, practice with feedback and references. The browser stores completed practice and the last lesson locally.

The playground models one logical CPU, integer time, one CPU burst per job and optional fixed switching costs. The separate process-state exercise demonstrates blocking. The browser uses a JavaScript model and links to the original C programs for comparison. It does not run arbitrary C or measure the host scheduler.

Run `node --test lab/engine.test.mjs` for the scheduler checks. See [lab notes](lab/README.md) for architecture and examples.

## First C experiment

On Ubuntu or Ubuntu under WSL, install GCC with `sudo apt update && sudo apt install build-essential`. Run these commands from the repository root.

```bash
gcc -std=gnu11 -Wall -Wextra os_concepts/scheduling/cpu_scheduling/cpu_scheduling.c -o cpu.out
printf '3\n0 0 0\n8 1 1\n' | ./cpu.out
```

Three jobs arrive together. The first needs eight units of CPU time. The others need one each. **How long does the second job have to wait before it first runs?**

Look at P2's response time (RT). First come, first served makes it wait 8 units. Round Robin gives it a turn after 2. Shortest job first picks it immediately. Now change the arrivals to `0 1 1`. Can shortest job first interrupt a running job in this program?

## Explore

| Question | Examples |
| --- | --- |
| Who gets the CPU or disk next? | [Scheduling](os_concepts/README.md#scheduling) |
| Which process runs the next line? | [Processes](os_concepts/README.md#processes) |
| How can separate processes exchange bytes? | [Pipes](os_concepts/README.md#pipes) |
| How do workers share inputs and return results? | [Threads](os_concepts/README.md#threads) |
| How can two increments lose an update? | [Synchronization](os_concepts/README.md#synchronization) |
| Can every process finish with the resources available? | [Deadlock avoidance](os_concepts/README.md#deadlock-avoidance) |

## Running other examples

Compile one source file per executable. Include `-pthread` for threads and synchronization.

```bash
gcc -std=gnu11 -Wall -Wextra os_concepts/synchronization/mutex_examples/mutex_intro.c -pthread -o mutex.out
./mutex.out
```

Use a fresh working directory for file and FIFO demos. Some programs create, overwrite or remove files. Read the [source guide](os_concepts/README.md) before running them. Thread and process output order can vary between runs.

## Contributing

Fork the repository, make changes on a branch and open a pull request with a Linux or WSL test case. Include the expected behavior and explain any ordering assumptions.

## Credits

By PS. Thanks to my educators and the open-source community. Distributed under the [MIT License](LICENSE).

## Regression checks

Run `python3 tests/regression.py` on Ubuntu or WSL with GCC and Python 3. It builds every example in a temporary directory and exercises selected scheduling, resource allocation, file, FIFO and synchronization cases.
