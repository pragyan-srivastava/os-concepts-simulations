import {
  capacity,
  checkpoint,
  demand,
  inspect,
  manualTurn,
  restored,
  shared,
  uninterrupted,
  workload,
} from "./guide-model.mjs";

const names = ["Video export", "Text editor", "Music player"];
const tint = ["#74caff", "#c7adff", "#ffd37a"];
const pad = (n) => String(n).padStart(2, "0");
const choices = (group, answers) =>
  answers
    .map(
      (text, i) =>
        `<button class="answer" data-group="${group}" data-choice="${i}">${text}</button>`,
    )
    .join("") + `<p class="feedback" role="status" id="${group}-feedback"></p>`;

const scenes = [
  ["One CPU, many programs", ""],
  [
    "What runs at the same time?",
    `<p>The export advances, the music plays, and the editor responds. This computer has just <b>one logical CPU</b>. What do you think is happening?</p>
  ${choices("predict", ["All three run simultaneously", "The CPU switches between tasks", "Each app finishes before the next starts"])}`,
  ],
  [
    "Look beneath the apps",
    `<p>A program is a set of instructions. A <b>process</b> is one running instance, with its own memory and execution state.</p>
  <p>Our model gives each process one thread. Follow the blue path. P1 owns the CPU. P2 and P3 are ready to run as soon as the scheduler chooses them.</p>
  <details><summary>What is a thread?</summary>A thread is one sequence of execution inside a process. A real app can have several threads that share its memory.</details>`,
  ],
  [
    "Slow down time",
    `<p>Use <b>Next tick</b> to advance one unit. Watch the queue when P1 has used two units. Slowing playback changes what you see, never the schedule.</p>
  <p>With P1 on this CPU, can P2 execute instructions on it at that instant?</p>
  ${choices("parallel", ["Yes", "No"])}
  <details><summary>Compare with two CPUs</summary><p>These example rows share the same clock. Two CPUs let different tasks run at the same instant.</p>
  <div class="g-compare">CPU 1 <b>P1</b><b>P1</b><b>P3</b><b>P3</b> CPU 2 <b>P2</b><b>P2</b><b>P1</b><b>P1</b></div></details>`,
  ],
  [
    "Why is the editor frozen?",
    `<p>Now P1 keeps the CPU for eight units. Type a message below. Your input arrives at time zero, but the editor must run to display it.</p>
  <label>Pending input<input id="g-input" autocomplete="off" maxlength="12" value="HELLO"></label>
  <button data-action="sample" class="secondary">Send sample input</button>
  <p>Press Play. The audio device can play six buffered units before it needs P3. What happens when that reserve runs out?</p>
  <button class="primary" data-go="5">Try preemption →</button>`,
  ],
  [
    "Take back the CPU",
    `<p>Replay the same workload from <b>t = 4</b>. A timer gives the kernel control before the export finishes.</p>
  <ol class="g-steps"><li>Interrupt P1</li><li>Save its execution state</li><li>Dispatch the editor</li><li>Refill the audio buffer</li><li>Resume P1 with four units left</li></ol>
  <button class="primary" data-action="interrupt">Trigger timer interrupt</button>
  <p class="feedback" id="kernel-note" role="status"></p>
  <details><summary>Does every interrupt switch tasks?</summary>No. The kernel may resume the same task. Here it chooses another runnable task. We omit the cost of switching until chapter 6.</details>`,
  ],
  [
    "You decide who runs",
    `<p>Return to the interrupt at t = 4. The <b>CPU scheduler</b> is kernel code that selects a runnable task. Try giving each task the next unit, starting from the same state.</p>
  ${choices(
    "dispatch",
    names.map((n, i) => "P" + (i + 1) + " · " + n),
  )}
  <button data-action="undo" class="secondary">Reset decision</button>`,
  ],
  [
    "Tune the time slice",
    `<p>A time slice is the maximum uninterrupted turn in this Round Robin model. Shorter turns bring other tasks back sooner.</p>
  <label class="switch"><input type="checkbox" checked id="g-preempt"> Allow preemption</label>
  <label>Time slice <output id="g-qval"></output><input type="range" min="1" max="8" id="g-q"></label>
  <p class="task">Challenge: show the text by t = 3 and finish the export without an audio stall. Check your prediction by running to the end.</p>
  <button data-action="finish" class="primary">Run to end</button>
  <p id="challenge" role="status" class="feedback"></p>
  <details><summary>Model assumptions</summary>All jobs arrive at zero. Video needs 8 units, editor 2, music 4. The first editor tick displays the entire message. Each music tick adds 4 units after consumption, up to 6. One empty tick counts as one stall. No switch overhead.</details>`,
  ],
  [
    "One CPU, shared progress",
    `<p id="recap"></p><p><b>Concurrency</b> means several tasks make progress over overlapping periods. <b>Parallelism</b> means simultaneous execution.</p>
  <p>When the OS interrupts an unfinished runnable task to let another run, that’s <b>preemption</b>. But where does the interrupted task go?</p>
  <a class="primary" href="#lesson/2">Explore process states →</a>
  <a class="secondary" href="#lesson/1/practice">Check your understanding</a>
  <button data-go="3">Replay the slow-motion view</button>`,
  ],
];

const art = [
  '<svg viewBox="0 0 150 82" aria-hidden="true"><rect x="8" y="5" width="134" height="72" rx="4" fill="#1d304a" stroke="currentColor" stroke-width="2"/><path d="M22 75 60 31 83 56 101 41 130 75" fill="#468bc2"/><path d="M22 75 51 48 78 75M67 75 99 54 130 75" fill="currentColor"/><circle cx="105" cy="24" r="8" fill="currentColor"/><path d="M15 9V75M135 9V75" stroke="currentColor" stroke-width="6" stroke-dasharray="6 5"/></svg>',
  '<div class="g-doc"><i></i><i></i><span id="g-output"></span><b></b><input id="g-live" aria-label="Try typing in the simulated editor" placeholder="Type here" maxlength="12" autocomplete="off"></div>',
  '<div class="g-wave">' +
    [25, 42, 65, 45, 78, 97, 55, 35, 63, 82, 42, 25, 39, 60, 28, 18]
      .map(
        (v, i) => `<i style="height:${v}%;animation-delay:-${i * 0.17}s"></i>`,
      )
      .join("") +
    "</div>",
];
const chip =
  '<svg width="30" height="30" viewBox="0 0 32 32" fill="none" stroke="currentColor" stroke-width="1.8" aria-hidden="true"><rect x="6" y="6" width="20" height="20" rx="3"/><rect x="11" y="11" width="10" height="10"/><path d="M11 2v4m5-4v4m5-4v4M11 26v4m5-4v4m5-4v4M2 11h4m-4 5h4m-4 5h4M26 11h4m-4 5h4m-4 5h4"/></svg>';
function markup() {
  return `<div class="g-notes">${scenes.map(([title, html], i) => `<section class="g-scene" tabindex="-1"><div>${i ? `<small class="eyebrow">CHAPTER 01 &nbsp; / &nbsp; ${pad(i + 1)} OF 09</small><h2>${title}</h2>${html}${i < 8 && i !== 4 ? `<button class="g-more" data-go="${i + 1}">Continue ↓</button>` : ""}` : ""}</div></section>`).join("")}</div>
  <div class="g-stage"><div class="g-box">
  <div class="g-intro"><h1>One CPU, many programs</h1><p>How can you type, listen to music and export video at the same time?</p></div>
  <div class="board g-board">
  <div class="line"><strong>LabOS <span>/</span> 1 logical CPU</strong><small id="g-clock"></small></div>
  <div class="g-apps">${names
    .map(
      (
        name,
        i,
      ) => `<div class="g-window" style="--color:${tint[i]}"><div class="g-title"><b>P${i + 1}</b> ${name}</div>
  <div class="g-art">${art[i]}</div><small class="g-data"></small><div class="g-meter"><i></i></div><small class="g-state"></small></div>`,
    )
    .join("")}</div>
  <div class="g-diagram"><svg class="g-wires" viewBox="0 0 600 74" preserveAspectRatio="none" aria-hidden="true"></svg>
  <div class="g-flow"><div class="g-core">${chip}<strong id="g-cpu"></strong></div>
  <div class="g-route">Dispatch<div></div></div><div class="g-ready"><small>Ready queue</small><div id="g-queue"></div></div></div>
  <div class="line g-caption"><span>Execution history</span><span id="g-mode"></span></div><div id="g-track"></div><input id="g-seek" type="range" min="0" max="14" aria-label="Simulation time"></div>
  <div id="g-event"></div>
  <div class="g-controls"><button data-action="reset" aria-label="Reset scene">↺ Reset</button><button data-action="back">‹ Back</button><button data-action="play">Play</button><button data-action="next">Next tick ›</button><select aria-label="Playback speed" id="g-speed">${[0.25, 0.5, 1, 2, 4].map((x) => `<option value="${x}">${x}×</option>`).join("")}</select></div>
  </div>
  <div class="g-nav"><button data-action="prevScene" aria-label="Previous scene">↑</button><select aria-label="Jump to scene" id="g-jump">${scenes.map(([name], i) => `<option value="${i}">${pad(i + 1)} · ${name}</option>`).join("")}</select><button data-action="nextScene">Scroll to explore ↓</button></div>
  </div></div>`;
}

const defaults = [0, 3, 0, 0, 0, 4, 4, 0, 6];
const speeds = [4, 1, 1, 0.5, 1, 1, 1, 1, 1];
const kernel = [
  "P1 has used four of its eight units. The editor is still waiting.",
  "The hardware timer interrupts P1. The CPU enters kernel mode.",
  "The kernel preserves the instruction pointer and registers. P1 is still runnable.",
  "P2 processes the input in its first tick. It has one tick left.",
  "P2 finishes. P3 runs its first tick and replenishes the buffer.",
  "P3 finishes its turn. P1 resumes where it stopped, with four units left.",
];
const state = () => ({
  times: [...defaults],
  speed: [...speeds],
  phase: 0,
  pick: null,
  quantum: 2,
  preempt: true,
  word: "HELLO",
  answers: {},
  scene: 0,
});
const saved = state();

export function mountGuide(root) {
  window.scrollTo(0, 0);
  const s = saved;
  root.className = "guide";
  root.innerHTML = markup();
  const find = (sel) => root.querySelector(sel);
  const all = (sel) => [...root.querySelectorAll(sel)];
  const action = (name) => find('[data-action="' + name + '"]');
  const notes = all(".g-scene"),
    windows = all(".g-window");
  const stage = find(".g-stage"),
    board = find(".g-board");
  const reduce = matchMedia("(prefers-reduced-motion: reduce)");
  const narrow = matchMedia("(max-width: 950px)");
  let current = -1,
    timer,
    raf,
    visible = true,
    previousWire = "";
  const controller = new AbortController();
  const listen = (el, event, fn) =>
    el.addEventListener(event, fn, { signal: controller.signal });
  const order = () =>
    current === 4
      ? uninterrupted
      : current === 5
        ? restored
        : current === 6
          ? s.pick === null
            ? checkpoint
            : manualTurn(s.pick)
          : current === 7
            ? workload(s.preempt ? s.quantum : 0)
            : shared;
  const stop = () => {
    clearInterval(timer);
    timer = null;
    board.classList.remove("playing");
    action("play").textContent = "▶ Play";
  };
  function drawWires(active, queue) {
    const signature = active + ":" + queue.join(",");
    if (signature === previousWire) return;
    previousWire = signature;
    find(".g-wires").innerHTML = [...queue, ...(active >= 0 ? [active] : [])]
      .map((id) => {
        const hot = id === active;
        const from = [94, 300, 506][id],
          to = hot ? 111 : 480,
          y = hot ? 52 : 20;
        const dx = Math.sign(to - from) * Math.min(10, Math.abs(to - from) / 2);
        const d = `M${from} 0 V${y - 10} Q${from} ${y} ${from + dx} ${y} H${to - dx} Q${to} ${y} ${to} ${y + 10} V70`;
        return `<g style="color:${hot ? tint[id] : "#91a1bd"}"><path d="${d}" fill="none" stroke="currentColor" stroke-width="${hot ? 2.6 : 1.4}" vector-effect="non-scaling-stroke"/><path fill="currentColor" d="M${to - 5} 66h10l-5 8Z"/>${hot ? `<circle class="g-signal" r="4" fill="white"><animateMotion dur="1.1s" repeatCount="indefinite" path="${d}"/></circle>` : ""}</g>`;
      })
      .join("");
  }
  function draw() {
    const path = order(),
      t = s.times[current];
    // At the timer boundary show the interrupted job before dispatching its successor.
    const f = inspect(current === 5 && s.phase === 0 ? uninterrupted : path, t);
    const kernelBusy = current === 5 && [1, 2].includes(s.phase);
    const decision = current === 6;
    const active = kernelBusy ? -1 : f.active;
    const queue = kernelBusy ? [1, 2, 0] : f.queue;
    const ended = t === path.length;
    const locked = decision || current === 5;
    const player = find(".g-controls");
    player.hidden = locked;
    find("#g-seek").hidden = locked || current < 2;
    find("#g-seek").value = t;
    find("#g-track").setAttribute(
      "aria-label",
      "Completed CPU units: " +
        f.history.map((id) => "P" + (id + 1)).join(", "),
    );
    if (ended || locked) stop();
    action("next").disabled = ended;
    action("back").disabled = t === 0;
    find("#g-clock").textContent = "t = " + t;
    find("#g-speed").value = s.speed[current];
    find("#g-qval").value = s.preempt ? s.quantum + " units" : "Off";
    find("#g-q").disabled = !s.preempt;
    const display = f.firstKey !== -1;
    find("#g-output").textContent = display ? s.word : "";
    find("#g-live").hidden = current !== 0;
    const data = [
      100 * (1 - f.remaining[0] / demand[0]) + "% exported",
      !s.word
        ? "No input"
        : display
          ? "Input displayed"
          : s.word.length + " pending",
      "Buffer " + f.buffer + " / " + capacity,
    ];
    if (current === 0) data[1] = "Try typing here";
    const fills = [
      1 - f.remaining[0] / 8,
      1 - f.remaining[1] / 2,
      f.buffer / capacity,
    ];
    windows.forEach((el, i) => {
      el.classList.toggle("executing", active === i);
      el.classList.toggle("drained", i === 2 && !f.buffer);
      el.querySelector(".g-data").textContent = data[i];
      el.querySelector(".g-state").textContent = !f.remaining[i]
        ? "Finished"
        : active === i
          ? "Running"
          : "Ready";
      el.querySelector(".g-meter i").style.width = 100 * fills[i] + "%";
    });
    drawWires(active, queue);
    find(".g-core").style.setProperty("--color", tint[active] || "#ced8f2");
    find("#g-cpu").textContent = kernelBusy
      ? "Kernel"
      : decision
        ? "Select task"
        : ended
          ? "CPU idle"
          : "CPU · P" + (active + 1);
    find(".g-route").classList.toggle(
      "hand-off",
      active >= 0 && t > 0 && f.history.at(-1) !== active,
    );
    find("#g-queue").innerHTML =
      queue
        .map((id) => `<b style="--color:${tint[id]}">P${id + 1}</b>`)
        .join(" ") || "—";
    const track = find("#g-track");
    const segments = [];
    for (const id of f.history) {
      if (segments.at(-1)?.id === id) segments.at(-1).length++;
      else segments.push({ id, length: 1 });
    }
    let start = 0;
    track.innerHTML = segments
      .map(({ id, length }) => {
        const end = start + length;
        const block = `<span style="--color:${tint[id]};width:${(100 * length) / 14}%" title="P${id + 1} · ${start}–${end}">P${id + 1}</span>`;
        start = end;
        return block;
      })
      .join("");
    find("#g-mode").textContent = decision
      ? "Your decision"
      : current === 5
        ? "Timer interrupt"
        : current === 4 || (current === 7 && !s.preempt)
          ? "No preemption"
          : "Round Robin · q = " + (current === 7 ? s.quantum : 2);
    let reason = ended
      ? "All 14 units completed."
      : active < 0
        ? ""
        : names[active] + " is running.";
    if (!ended && active >= 0 && t && f.history.at(-1) !== active) {
      const prev = f.history.at(-1);
      reason =
        "P" +
        (prev + 1) +
        (f.remaining[prev] ? " used its slice. " : " finished. ") +
        "P" +
        (active + 1) +
        " starts its turn.";
    }
    if (current === 0)
      reason = "Three apps share one processor. Scroll down to see how.";
    if (current === 4)
      reason =
        (!s.word
          ? "Type or send sample input"
          : display
            ? "Input displayed at t = 9."
            : "Waiting for the editor · " + s.word) +
        " · " +
        (f.buffer ? "Audio buffered" : "Audio buffer empty");
    if (current === 5) {
      reason = kernel[s.phase];
      action("interrupt").textContent = [
        "Trigger timer interrupt",
        "Save context",
        "Run editor",
        "Run music",
        "Resume video",
        "Replay",
      ][s.phase];
      all(".g-steps li").forEach((li, i) =>
        li.classList.toggle("reached", i < s.phase),
      );
      find("#kernel-note").textContent = reason;
    }
    if (decision)
      reason =
        s.pick === null
          ? "Paused before dispatch. Choose a task."
          : "P" + (s.pick + 1) + " ran from 4 to 5. Choose again to compare.";
    if (current === 7) {
      const summary =
        (display ? "Text shown at t = " + (f.firstKey + 1) : "Input pending") +
        " · Empty audio ticks: " +
        f.stalls;
      reason = summary;
      find("#challenge").textContent = ended
        ? (f.firstKey + 1 <= 3 && !f.stalls
            ? "Challenge complete. "
            : "Try a shorter turn. ") + summary
        : "";
    }
    find("#g-event").textContent = reason;
    find("#recap").textContent =
      [
        "The apps appeared simultaneous, but the trace shows one task per interval.",
        "Your prediction was right. The CPU switched among tasks.",
        "The editor ran before video finished because the OS could interrupt P1.",
      ][s.answers.predict] ||
      "The timeline shows that all three tasks can advance on one CPU.";
    for (const button of all("[data-group]")) {
      const { group, choice } = button.dataset;
      button.setAttribute(
        "aria-pressed",
        String((group === "dispatch" ? s.pick : s.answers[group]) === +choice),
      );
    }
  }
  function play() {
    stop();
    if (s.times[current] === order().length) s.times[current] = 0;
    timer = setInterval(() => {
      s.times[current]++;
      draw();
    }, 850 / s.speed[current]);
    board.classList.add("playing");
    action("play").textContent = "Ⅱ Pause";
    draw();
  }
  function change(i) {
    stop();
    current = s.scene = i;
    root.dataset.step = i;
    find("#g-jump").value = i;
    action("nextScene").textContent =
      i === 8 ? "Restart ↑" : i === 0 ? "Scroll to explore ↓" : "Next ↓";
    action("prevScene").disabled = i === 0;
    notes.forEach((note, j) => note.classList.toggle("in-view", j === i));
    draw();
    if (
      !reduce.matches &&
      visible &&
      !document.hidden &&
      i === 0 &&
      !s.times[i]
    )
      play();
  }
  // Use the same anchor for natural scroll, jumps and restoring a scene.
  // On phones the sticky stage is in flow, so its height cancels out.
  const anchor = () =>
    narrow.matches
      ? stage.offsetHeight + innerHeight * 0.18
      : innerHeight * 0.46;
  function scroll() {
    raf = null;
    const a = anchor();
    const next = notes.reduce(
      (n, el, i) => (el.getBoundingClientRect().top <= a ? i : n),
      0,
    );
    if (current !== next) change(next);
    const progress = (i) =>
      Math.max(
        0,
        Math.min(
          1,
          1 - (notes[i].getBoundingClientRect().top - a) / (innerHeight * 0.42),
        ),
      );
    const p = (i) => (reduce.matches ? Number(current >= i) : progress(i));
    root.style.setProperty("--split", p(1));
    root.style.setProperty("--reveal", p(2));
    root.style.setProperty("--wire", p(2));
    root.style.setProperty("--focus", p(4) - p(5));
  }
  function schedule() {
    if (!raf) raf = requestAnimationFrame(scroll);
  }
  function jump(i) {
    const el = notes[i];
    if (!el) return;
    const top =
      i === 0
        ? root.getBoundingClientRect().top - 12
        : el.getBoundingClientRect().top -
          (narrow.matches ? stage.offsetHeight + 12 : innerHeight * 0.13);
    window.scrollBy({ top, behavior: reduce.matches ? "instant" : "smooth" });
    el.focus({ preventScroll: true });
  }
  function choose(group, n) {
    s.answers[group] = n;
    const messages = {
      predict: [
        "It looks simultaneous. Slow the trace down to check.",
        "Now check your prediction against the timeline.",
        "Watch whether the editor runs before export reaches 100%.",
      ],
      parallel: [
        "Watch the editor counter while P1 runs. One CPU executes one task at a time.",
        "Exactly. Overlapping progress is concurrency. Simultaneous execution is parallelism.",
      ],
      dispatch: [
        "Export reaches 62.5%. The text still waits and one audio unit remains.",
        "The text appears. Video stays at 50% and one audio unit remains.",
        "The buffer rises to five units. The text still waits.",
      ],
    };
    if (group === "dispatch") {
      s.pick = n;
      s.times[6] = 5;
    }
    find("#" + group + "-feedback").textContent = messages[group][n];
    if (current >= 0) draw();
  }
  function reset() {
    stop();
    s.times[current] = 0;
    draw();
  }
  listen(root, "click", (e) => {
    const b = e.target.closest("button");
    if (!b) return;
    if (b.dataset.go !== undefined) return jump(+b.dataset.go);
    if (b.dataset.group) {
      const i = notes.indexOf(b.closest(".g-scene"));
      if (i !== current) {
        change(i);
        jump(i);
      }
      return choose(b.dataset.group, +b.dataset.choice);
    }
    const name = b.dataset.action;
    const note = b.closest(".g-scene");
    if (note && notes.indexOf(note) !== current) {
      change(notes.indexOf(note));
      jump(current);
    }
    switch (name) {
      case "prevScene":
        return jump(current - 1);
      case "nextScene":
        return jump((current + 1) % 9);
      case "play":
        return timer ? stop() : play();
      case "reset":
        return reset();
      case "sample":
        find("#g-live").value = find("#g-input").value = s.word = "HELLO";
        return reset();
      case "back":
        stop();
        s.times[current] = Math.max(0, s.times[current] - 1);
        break;
      case "next":
        stop();
        s.times[current] = Math.min(order().length, s.times[current] + 1);
        break;
      case "finish":
        stop();
        s.times[7] = 14;
        break;
      case "interrupt":
        s.phase = (s.phase + 1) % 6;
        s.times[5] = [4, 4, 4, 5, 7, 8][s.phase];
        break;
      case "undo":
        s.pick = null;
        s.times[6] = 4;
        find("#dispatch-feedback").textContent = "";
        break;
    }
    draw();
  });
  find("#g-seek").oninput = (event) => {
    stop();
    s.times[current] = Number(event.target.value);
    draw();
  };
  find("#g-live").oninput = (e) => {
    s.word = e.target.value;
    find("#g-input").value = s.word;
  };
  find("#g-live").value = s.word === "HELLO" ? "" : s.word;
  find("#g-input").value = s.word;
  find("#g-q").value = s.quantum;
  find("#g-preempt").checked = s.preempt;
  find("#g-input").oninput = (e) => {
    s.word = e.target.value;
    find("#g-live").value = s.word;
    s.times[4] = 0;
    stop();
    draw();
  };
  find("#g-q").oninput = (e) => {
    s.quantum = +e.target.value;
    s.times[7] = 0;
    stop();
    draw();
  };
  find("#g-preempt").onchange = (e) => {
    s.preempt = e.target.checked;
    s.times[7] = 0;
    stop();
    draw();
  };
  find("#g-speed").onchange = (e) => {
    s.speed[current] = +e.target.value;
    if (timer) play();
  };
  find("#g-jump").onchange = (e) => jump(+e.target.value);
  listen(window, "scroll", schedule);
  listen(window, "resize", schedule);
  listen(document, "visibilitychange", () => {
    if (document.hidden) stop();
  });
  const observer = new IntersectionObserver(([entry]) => {
    visible = entry.isIntersecting;
    if (!visible) stop();
  });
  observer.observe(board);
  const sizes = new ResizeObserver(schedule);
  sizes.observe(root);
  listen(root, "focusin", (event) => {
    if (event.target.matches(".g-scene input,.g-scene summary")) {
      const i = notes.indexOf(event.target.closest(".g-scene"));
      if (i >= 0 && i !== current) {
        window.scrollBy(
          0,
          notes[i].getBoundingClientRect().top -
            (narrow.matches ? stage.offsetHeight + 12 : innerHeight * 0.13),
        );
        scroll();
      }
    }
  });
  for (const [group, n] of Object.entries(s.answers)) {
    if (group !== "dispatch" || s.pick !== null) choose(group, n);
  }
  const resume = s.scene;
  scroll();
  if (resume) {
    window.scrollBy(
      0,
      notes[resume].getBoundingClientRect().top -
        (narrow.matches ? stage.offsetHeight + 12 : innerHeight * 0.13),
    );
    scroll();
  }
  return () => {
    stop();
    controller.abort();
    observer.disconnect();
    sizes.disconnect();
    cancelAnimationFrame(raf);
  };
}
