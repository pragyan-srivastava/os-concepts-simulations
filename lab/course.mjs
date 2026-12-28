export const sources = [
  [
    "Operating Systems: Three Easy Pieces",
    "Arpaci-Dusseau & Arpaci-Dusseau · Free textbook, chapters 4–10",
    "https://pages.cs.wisc.edu/~remzi/OSTEP/",
  ],
  [
    "Scheduling: Introduction",
    "OSTEP · Chapter 7, workload assumptions and turnaround",
    "https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-sched.pdf",
  ],
  [
    "CPU Scheduling",
    "John Bell · University of Illinois Chicago lecture notes",
    "https://www.cs.uic.edu/~jbell/CourseNotes/OperatingSystems/6_CPU_Scheduling.html",
  ],
  [
    "CPU Scheduling in Operating Systems",
    "GeeksforGeeks · Review the terms and algorithms",
    "https://www.geeksforgeeks.org/operating-systems/cpu-scheduling-in-operating-systems/",
  ],
  [
    "Lottery Scheduling: Flexible Proportional-Share Resource Management",
    "Waldspurger & Weihl · OSDI 1994 research paper",
    "https://www.usenix.org/conference/osdi-94/lottery-scheduling-flexible-proportional-share-resource-management",
  ],
  [
    "Scheduling: Proportional Share",
    "OSTEP · Chapter 9, tickets and fairness",
    "https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-sched-lottery.pdf",
  ],
  [
    "Surplus Fair Scheduling",
    "OSDI 2000 research paper on proportional sharing across CPUs",
    "https://www.usenix.org/conference/osdi-2000/presentation/surplus-fair-scheduling-proportional-share-cpu-scheduling-algorith",
  ],
];
export const lessons = [
  {
    title: "One CPU, three tasks",
    time: 4,
    intro:
      "You type a letter during a video export. The keyboard event arrives, but the editor needs CPU time to display it.",
    action:
      "Step forward until the editor runs. Then reset and turn off preemption. How long does your input wait?",
    article: `<h2>Why does typing feel instant?</h2><p>One logical CPU runs one of our tasks at a time. Over a longer interval, several tasks make progress. That is concurrency. Running two tasks at the same instant would require parallel execution.</p>
<h3>Who takes back control?</h3><p>A hardware timer can interrupt application code. The kernel can save the current execution state, select a different runnable thread and restore its state. This is preemption when the first task was still runnable. An interrupt can also return to the same task.</p>
<h3>Read the trace</h3><p>Each app here represents a process with one runnable thread. Video needs eight time units, the editor two and music four. All arrive at zero. With a two-unit time slice, the editor first runs at 2. With the video allowed to finish first, the editor starts at 8. The editor displays the queued text after its first unit of work. The diagram models CPU work, not actual device playback.</p>`,
    q: "Which task needs CPU time to display the pending keystroke?",
    answers: ["P1 · Video export", "P2 · Text editor", "P3 · Music player"],
    correct: 1,
    why: "The editor must process the input event and update its document.",
    refs: [0, 2],
  },
  {
    title: "Life of a process",
    time: 4,
    intro:
      "A process may need data before it can continue. What should the CPU do during a disk read?",
    action:
      "Request a disk read, then complete it. Watch where the editor goes before it runs again.",
    article: `<h2>Ready and blocked</h2><p>A program is stored instructions. A process is an instance with memory, execution state and resources. The scheduler chooses from runnable threads. We use a single thread per process.</p><h3>Follow a file read</h3><p>The editor runs until it requests data that is not in memory. It blocks. The CPU can work on video while the disk reads. When the device signals completion the editor becomes ready, even if another task still owns the CPU.</p><p>A CPU burst is a stretch of execution between waits or termination. A blocked interval is not time in the ready queue. If every task blocks, the CPU may idle.</p>`,
    q: "The disk finishes while another task runs. What state can the editor enter immediately?",
    answers: ["Terminated", "Blocked", "Ready"],
    correct: 2,
    why: "Data is available. The scheduler still has to dispatch the editor.",
    refs: [0, 2],
  },
  {
    title: "You are the scheduler",
    time: 4,
    intro:
      "Three jobs arrive together. Choose the order yourself. Once a job starts it runs to completion.",
    action:
      "Try the longest job first. Reset and beat your previous average waiting time.",
    article: `<h2>The price of going first</h2><p>With bursts 8, 2 and 1, running the longest first means the other jobs wait 8 and 10 units. Average waiting is (0 + 8 + 10) / 3 = 6.</p><p>Reverse the order and the waits become 0, 1 and 3. The mean falls to 1.33. Both schedules finish at 11. Shortening the wait changes who benefits without changing CPU speed.</p><h3>A limit to shortest first</h3><p>With continuing arrivals, new short jobs could repeatedly pass a long job. Averages over completed work can hide starvation.</p>`,
    q: "For bursts 8, 2 and 1 arriving together, which order minimizes average waiting?",
    answers: ["1 → 2 → 8", "8 → 2 → 1", "2 → 8 → 1"],
    correct: 0,
    why: "Placing the shortest burst first reduces the delay imposed on all later jobs.",
    refs: [1, 3],
  },
  {
    title: "Measuring performance",
    time: 5,
    intro:
      "A task can respond quickly but finish much later. Follow the video task through several turns.",
    action: "Run to the end. Select a result to see how it was calculated.",
    article: `<h2>Three different clocks</h2><p>Arrival (AT) is when a job enters the workload. Burst (BT) is its CPU demand. Completion (CT) is when its last unit finishes.</p><h3>Response time</h3><p>First start − arrival. A task starting immediately has zero response time even if it waits later.</p><h3>Turnaround time</h3><p>Completion − arrival. It measures the entire elapsed lifetime in the experiment.</p><h3>Waiting time</h3><p>Sum all ready intervals. With a single burst and no I/O, waiting = turnaround − burst. A task arriving at 2, running from 5 to 7 and 10 to 13 has response 3, turnaround 11 and waiting 6.</p>`,
    q: "A job arrives at 2, starts at 5, completes at 13 and uses 5 CPU units. How long was it ready but waiting?",
    answers: ["3 units", "6 units", "11 units"],
    correct: 1,
    why: "13 − 2 − 5 = 6, assuming no I/O.",
    refs: [1, 2],
  },
  {
    title: "Scheduling policies",
    time: 8,
    intro:
      "A long job starts alone. Two short jobs arrive one unit later. Can a shorter job interrupt the running one?",
    action: "Compare SJF with SRTF on the same arrivals. Then try Round Robin.",
    article: `<h2>When does the CPU change hands?</h2><p><b>FCFS</b> takes the earliest arrival and lets it finish. A long job can hold up a convoy of shorter jobs.</p><p><b>SJF</b> chooses the shortest available burst when the CPU becomes free. It cannot interrupt a job already running. Real burst lengths usually require prediction.</p><p><b>SRTF</b> compares remaining work on each arrival. A strictly shorter job preempts the current one. Equal remaining times keep the running job.</p><p><b>Round Robin</b> rotates the ready queue after a time quantum. Our lab admits arrivals at the boundary before returning the expired task to the tail.</p><p><b>Priority</b> here chooses the lowest priority number and runs to completion. A stream of higher-priority jobs can starve another job. Aging can increase a waiting task’s priority.</p><p>Except for queue rotation and the running SRTF job, ties use arrival then input order.</p>`,
    q: "P1 has 7 units left when a 1-unit job arrives. Which policy immediately favors the shorter job?",
    answers: ["FCFS", "SJF", "SRTF"],
    correct: 2,
    why: "SRTF compares remaining work even while a job is executing.",
    refs: [1, 3, 4],
  },
  {
    title: "The cost of switching",
    time: 5,
    intro:
      "The kernel saves and restores execution state when it switches tasks. That work consumes time too.",
    action:
      "Set switch cost to 1. Compare a quantum of 1 with 4. Look for striped switch intervals.",
    article: `<h2>Where does CPU time go?</h2><p>A timer interrupt lets kernel code run. The scheduler chooses a task and the dispatcher restores its registers and instruction pointer. Switching can also disrupt cache locality.</p><p>We charge a fixed cost only when changing directly between distinct jobs. Initial dispatch, resuming after idle and continuing the same job cost zero. Arrivals during overhead are eligible at dispatch.</p><h3>Useful CPU fraction</h3><p>Divide total application work by elapsed time. With a full quantum of 2 followed by 1 unit of overhead every time, the fraction approaches 2/3. Actual traces depend on early finishes and whether another job is available. A busy CPU can spend time on overhead.</p>`,
    q: "A job is the only runnable task when its quantum expires. Must a different task run?",
    answers: ["No", "Yes"],
    correct: 0,
    why: "The same job can continue. The lab charges no task-switch cost for that case.",
    refs: [0, 2, 5, 6],
  },
];
