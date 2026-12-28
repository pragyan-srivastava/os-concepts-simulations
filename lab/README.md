# CPU scheduling lab

Run `node lab/server.mjs` from the repository root and open http://127.0.0.1:5173/. No build step or external services are required. The preview server exposes only the website files and the two linked C examples.

- `course.mjs` holds the six guided lessons, practice problems and reading list.
- `engine.mjs` computes deterministic snapshots. A frame at t shows the selected task for [t, t+1). History includes only completed intervals. Negative IDs represent idle, switch overhead, completion and a pending manual decision.
- `app.mjs` implements hash navigation, local practice progress, simulation controls and results. The keyboard input stays in memory. Editing it restarts the first workload at zero.
- `style.css` contains the responsive layouts and reduced-motion rules.

## Chapter 1 guide

Open [the guide](http://127.0.0.1:5173/#lesson/1) or [the standalone simulation](http://127.0.0.1:5173/#lesson/1/lab). Scroll or select one of nine scenes. Each scene keeps its own clock while the guide is open. Switching tabs restores the current scene in the same session. Reloading clears guide inputs.

The opening desktop illustrates immediate input. The frozen-editor experiment instead queues a whole message at time zero and displays it after the first editor tick. Audio is modeled silently. The device consumes one buffered unit per tick and the music task replenishes four, up to six. A stall is a tick that begins empty.

The guide model reuses the scheduler for FCFS and Round Robin. The interrupt walkthrough and manual choices use explicit teaching traces from the same tick-four checkpoint. The timer and context-saving steps do not advance simulated time. The two-CPU illustration is a static example.

## Reproducible checks

Run `node --test lab/engine.test.mjs lab/guide.test.mjs`. For browser checks, try the following.

1. In lesson 1 on the Simulation tab, enter a word. Under Round Robin the editor starts at 2 and displays the word at 3. Without preemption it starts at 8. Switch to Article and back to check that the tick is preserved.
2. In lesson 3, schedule P3, P2, P1. Average waiting is 1.33 units. Try the reverse order for 6.
3. In the playground, choose Quantum boundary with quantum 2 and no switch cost. Finish times are 8, 3 and 6. The equivalent input to cpu_scheduling.c is `3 0 2 5 6 1 1`.
4. Increase switching cost and inspect the striped intervals. Choose a comparison row's policy name to replay it. Click a result for its arithmetic.

The process-state example is a guided sequence, not an I/O device emulator. The comparison table always runs the same workload for all policies. The first dispatch and dispatch after idle are free. A job arriving during a switch can be chosen when the switch completes.
