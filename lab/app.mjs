import { mountGuide } from "./guide.mjs";
import { simulate, metrics, policies } from "./engine.mjs";
import { lessons, sources } from "./course.mjs";

const $ = (s) => document.querySelector(s),
  app = $("#app");
const colors = [
  "#7cc9ff",
  "#ccb1ff",
  "#ffda87",
  "#6adebe",
  "#ff9da5",
  "#c8d3e7",
];
const names = ["Video export", "Text editor", "Music player"];
const presets = {
  Desktop: [
    [0, 8, 2],
    [0, 2, 1],
    [0, 4, 3],
  ],
  "Long job first": [
    [0, 8, 2],
    [0, 2, 1],
    [0, 1, 3],
  ],
  "Late short jobs": [
    [0, 8, 2],
    [1, 2, 1],
    [1, 1, 3],
  ],
  "Idle CPU": [
    [2, 2, 2],
    [7, 3, 1],
    [8, 1, 3],
  ],
  "Quantum boundary": [
    [0, 6, 1],
    [2, 1, 2],
    [5, 1, 3],
  ],
};
const num = (i) => String(i + 1).padStart(2, "0");
const label = (id) =>
  id >= 0
    ? "P" + (id + 1)
    : { "-1": "Idle", "-2": "Switch", "-3": "Done", "-4": "Choose" }[id];
const token = (id) =>
  `<b class="token" style="--c:${colors[id]}">${label(id)}</b>`;
const options = (values, current) =>
  values
    .map((x) => `<option ${x == current ? "selected" : ""}>${x}</option>`)
    .join("");
const average = (jobs) =>
  jobs.reduce((sum, j) => sum + metrics(j)[2], 0) / jobs.length;
function read(key, fallback) {
  try {
    return JSON.parse(localStorage.getItem(key)) ?? fallback;
  } catch {
    return fallback;
  }
}
function save(key, value) {
  try {
    localStorage.setItem(key, JSON.stringify(value));
  } catch {}
}
const done = new Set(read("systems-progress", []));
let page,
  index,
  lesson,
  tab,
  rows,
  policy,
  q,
  cost,
  trace,
  t,
  choices,
  speed = 1,
  timer,
  best,
  io,
  selected;
const isLab = () => page === "lab";
function links(ids) {
  return ids
    .map((i) => {
      const [title, desc, url] = sources[i];
      return `<a class="row" href="${url}" target="_blank" rel="noopener"><span>${title}<small>${desc}</small></span>↗</a>`;
    })
    .join("");
}
function catalogue() {
  return (
    `<section class="catalog"><div class="line"><h2>Guided lessons</h2><span>${done.size} / 6 practiced</span></div>` +
    lessons
      .map(
        (l, i) =>
          `<a class="row" href="#lesson/${i + 1}"><strong>${done.has(i) ? "✓" : num(i)}</strong><span>${l.title}<small>${l.intro}</small></span><em>${l.time} min →</em></a>`,
      )
      .join("") +
    '<a class="row" href="#lab"><strong>07</strong><span>Scheduling playground<small>Build a workload and compare all five policies.</small></span>↗</a></section>'
  );
}
function init() {
  selected =
    index === 2
      ? "Long job first"
      : index === 4
        ? "Late short jobs"
        : "Desktop";
  rows = structuredClone(presets[selected]);
  policy = index === 2 ? "Manual" : index === 4 ? "SJF" : "RR";
  q = 2;
  cost = index === 5 ? 1 : 0;
  choices = [];
  io = 0;
  t = 0;
  best = null;
}
let sample = "HELLO";
document.addEventListener("visibilitychange", () => {
  if (document.hidden) stop();
});
let disposeGuide;
function route() {
  disposeGuide?.();
  disposeGuide = null;
  stop();
  const oldIndex = index;
  const oldTime = t;
  const parts = location.hash.slice(1).split("/");
  page = parts[0] || "home";
  index = page === "lesson" && lessons[+parts[1] - 1] ? +parts[1] - 1 : -1;
  tab = parts[2] || (index === 0 ? "guide" : "lab");
  lesson = lessons[index];
  if (!lesson && page === "lesson") page = "lessons";
  if (lesson) save("systems-last", index);
  document
    .querySelectorAll("nav a")
    .forEach((a) =>
      a.classList.toggle(
        "current",
        a.hash === "#" + (lesson ? "lessons" : page),
      ),
    );
  const returning = lesson && oldIndex === index;
  if (!returning) {
    init();
    sample = "HELLO";
  }
  document.title =
    "SystemsLab · " +
    (lesson?.title ||
      { lab: "Playground", library: "Library", lessons: "Lessons" }[page] ||
      "Operating systems");
  if (page === "lessons")
    app.innerHTML = `<div class="reading"><small class="eyebrow">OPERATING SYSTEMS</small><h1>CPU scheduling</h1><p>Follow the course in order or jump to an experiment. Each lesson includes an article, a simulation and practice with feedback.</p>${catalogue()}</div>`;
  else if (page === "library")
    app.innerHTML = `<div class="reading"><small class="eyebrow">CPU SCHEDULING</small><h1>Reading library</h1><p>Read the theory, inspect the C implementations and explore other ways to allocate processor time.</p><h2>Books &amp; articles</h2>${links([0, 1, 2, 3, 5])}<h2>Research</h2>${links([4, 6])}<h2>Course source code</h2>${codeLinks()}</div>`;
  else if (isLab()) {
    app.innerHTML =
      '<div class="intro"><small class="eyebrow">OPERATING SYSTEMS / CPU SCHEDULING</small><h1>Scheduling playground</h1></div><div class="layout"><aside id="settings"></aside><div id="workspace"></div></div><section id="compare"></section>';
    settings();
    mount();
  } else if (lesson) {
    lessonPage();
    if (returning && $("#seek")) seek(oldTime);
  } else {
    page = "home";
    const last = read("systems-last", 0);
    app.innerHTML = `<div class="layout home"><aside><small class="eyebrow">OPERATING SYSTEMS &nbsp; / &nbsp; MODULE 01</small>
    <h1>One CPU, <br>many programs.</h1><p>A video is exporting while you type. Who gets the next turn on the CPU?</p><p>Press play to follow the three tasks, or start the guided course.</p>
    <a class="primary" href="#lesson/${last + 1}">${last || done.size ? "Resume lesson " + num(last) : "Start learning"} →</a>
    <a class="secondary" href="#lab">Open playground ↗</a></aside><div id="workspace"></div></div>${catalogue()}`;
    mount();
    seek(6);
  }
  if (!disposeGuide) window.scrollTo(0, 0);
}
function codeLinks() {
  return ["cpu_scheduling.c", "priority_scheduling.c"]
    .map(
      (file) =>
        `<a class="row" href="../os_concepts/scheduling/cpu_scheduling/${file}" target="_blank">${file} ↗</a>`,
    )
    .join("");
}
function lessonPage() {
  const tabs = [
    ...(index === 0 ? [["guide", "Guide"]] : []),
    ["lab", "Simulation"],
    ["article", "Article"],
    ["practice", "Practice"],
    ["references", "References"],
  ];
  app.innerHTML = `<div class="trail"><a href="#lessons">CPU scheduling</a> / Chapter ${num(index)}</div>
  <div class="tabs">${tabs.map(([key, title]) => `<a class="${key === tab ? "active" : ""}" href="#lesson/${index + 1}/${key}">${title}</a>`).join("")}</div>
  <div class="lesson"><div class="rail">${[...lessons, { title: "Playground" }].map((l, i) => `<a aria-label="${l.title}" title="${l.title}" href="${i === 6 ? "#lab" : "#lesson/" + (i + 1)}" class="${i === index ? "active" : ""}">${done.has(i) && index !== i ? "✓" : i + 1}</a>`).join("")}</div>
  <div id="content"></div></div>
  <footer><a href="${index ? "#lesson/" + index : "#lessons"}">← ${index ? "Previous" : "All lessons"}</a><a href="#lesson/${index + 1}/practice">Practice</a><a href="${index === 5 ? "#lab" : "#lesson/" + (index + 2)}">${index === 5 ? "Playground" : "Next lesson"} →</a></footer>`;
  const content = $("#content");
  if (index === 0 && tab === "guide") {
    disposeGuide = mountGuide(content);
    return;
  }
  if (tab === "article" || tab === "references" || tab === "practice") {
    content.className = "reading";
    content.innerHTML = "<h1>" + lesson.title + "</h1>";
    if (tab === "article")
      content.innerHTML +=
        lesson.article +
        `<h3>Further reading</h3>${links(lesson.refs)}<a class="primary" href="#lesson/${index + 1}">Try the simulation →</a>`;
    if (tab === "references")
      content.innerHTML +=
        links(lesson.refs) +
        "<h3>Compare with the course code</h3>" +
        codeLinks();
    if (tab === "practice") {
      content.innerHTML += `<form id="quiz"><fieldset><legend>${lesson.q}</legend>${lesson.answers.map((a, i) => `<label class="answer"><input required type="radio" name="choice" value="${i}"> ${a}</label>`).join("")}</fieldset><button class="primary">Check answer</button><p role="status"></p></form>`;
      $("#quiz").onsubmit = (e) => {
        e.preventDefault();
        const right =
          Number(new FormData(e.target).get("choice")) === lesson.correct;
        if (right) {
          done.add(index);
          save("systems-progress", [...done]);
        }
        $("#quiz p").textContent =
          (right ? "Correct. " : "Try again. ") + lesson.why;
      };
    }
    return;
  }
  content.className = "layout";
  content.innerHTML = `<aside><small class="eyebrow">GUIDED LAB &nbsp; / &nbsp; ${lesson.time} MIN</small><h1>${lesson.title}</h1><p>${lesson.intro}</p><p class="task">${lesson.action}</p><div id="settings"></div><a class="secondary" href="#lesson/${index + 1}/article">Read the article →</a></aside><div id="workspace"></div>`;
  settings();
  mount();
}
function settings() {
  const el = $("#settings");
  if (index === 0) {
    el.innerHTML =
      '<label class="switch"><input type="checkbox"> Allow preemption</label><p id="delay"></p><label>Simulated keyboard<input id="sample" maxlength="12" autocomplete="off" placeholder="Type a short message"></label><small>Type to queue input at time zero.</small>';
    $("#sample").value = sample;
    $("#sample").oninput = (e) => {
      sample = e.target.value;
      seek(0);
    };
    $("input").checked = policy === "RR";
    $("input").onchange = (e) => {
      policy = e.target.checked ? "RR" : "FCFS";
      mount();
    };
    return;
  }
  if (index === 1 || index === 2 || index === 3) return;
  el.innerHTML =
    (isLab()
      ? `<label>Workload<select id="scenario">${options(Object.keys(presets), selected)}<option disabled>Custom</option></select></label>`
      : "") +
    `<label>Policy<select id="policy">${Object.entries(policies)
      .map(
        ([key, name]) =>
          `<option value="${key}" ${policy === key ? "selected" : ""}>${key === "Priority" ? name : key + " · " + name}</option>`,
      )
      .join("")}</select></label>
  <div class="line"><label>Quantum<select id="q" ${policy !== "RR" ? "disabled" : ""}>${options([1, 2, 3, 4, 5, 6, 8, 10, 20], q)}</select></label>
  <label>Switch cost<select id="cost">${options([0, 1, 2, 3], cost)}</select></label></div>` +
    (isLab()
      ? `<h3>Processes</h3><form id="jobs"><div class="inputs"><span>ID</span><span>Arrival</span><span>Burst</span><span>Priority</span><span></span>
  ${rows.map((row, i) => token(i) + row.map((v, k) => `<input type="number" aria-label="P${i + 1} ${["arrival", "burst", "priority"][k]}" required min="${k ? 1 : 0}" max="${k === 2 ? 10 : 20}" value="${v}">`).join("") + `<button type="button" aria-label="Remove P${i + 1}" data-remove="${i}" ${rows.length === 1 ? "disabled" : ""}>×</button>`).join("")}</div>
  <div class="line"><button type="button" id="add" ${rows.length === 6 ? "disabled" : ""}>+ Process</button><button class="primary">Apply</button></div><small>Arrival 0–20 · Burst 1–20 · Priority 1–10 (1 is highest). All times in units.</small></form>`
      : "");
  $("#policy").onchange = (e) => {
    policy = e.target.value;
    $("#q").disabled = policy !== "RR";
    mount();
  };
  $("#q").onchange = (e) => {
    q = +e.target.value;
    mount();
  };
  $("#cost").onchange = (e) => {
    cost = +e.target.value;
    mount();
  };
  if (!isLab()) return;
  $("#scenario").onchange = (e) => {
    selected = e.target.value;
    rows = structuredClone(presets[selected]);
    settings();
    mount();
  };
  $("#scenario").value = selected;
  $("#jobs").oninput = () => {
    stop();
    $("#workspace").inert = true;
    $("#compare").inert = true;
    $("#workspace").classList.add("pending");
    $("#scenario").value = "Custom";
    $("#jobs .primary").textContent = "Apply edits";
  };
  const update = (change) => {
    if (!$("#jobs").reportValidity()) return;
    const values = [...document.querySelectorAll("#jobs input")].map(
      (x) => +x.value,
    );
    rows = rows.map((_, i) => values.slice(i * 3, i * 3 + 3));
    change();
    selected = "Custom";
    settings();
    mount();
  };
  $("#jobs").onsubmit = (e) => {
    e.preventDefault();
    update(() => {});
  };
  $("#add").onclick = () => update(() => rows.push([0, 3, 1]));
  el.querySelectorAll("[data-remove]").forEach(
    (b) => (b.onclick = () => update(() => rows.splice(+b.dataset.remove, 1))),
  );
}

const art = [
  '<path d="M10 13h100v54H10z M21 13v54 M99 13v54"/><path stroke-dasharray="4 5" d="M15 14v52M105 14v52" stroke-width="5"/><path fill="currentColor" stroke="none" d="M23 64 48 36 64 54 75 44 97 64Z"/><circle cx="78" cy="28" r="6" fill="currentColor"/>',
  '<rect x="13" y="10" width="94" height="60" rx="4"/><path d="M25 25h66M25 36h58M25 47h38M70 42v11" />',
  [16, 30, 46, 26, 56, 38, 12, 24, 46, 58, 28, 40, 18, 26]
    .map(
      (h, i) => `<path stroke-width="5" d="M${8 + i * 8} ${40 - h / 2}v${h}"/>`,
    )
    .join(""),
];
function stop() {
  clearInterval(timer);
  timer = null;
  $("#machine")?.classList.remove("playing");
  if ($("#play")) $("#play").textContent = "▶ Play";
}
function mount() {
  stop();
  const w = $("#workspace");
  if (isLab()) {
    if ($("#jobs .primary").textContent === "Apply edits") {
      if (!$("#jobs").reportValidity()) return;
      $("#jobs").requestSubmit();
      return;
    }
    w.inert = false;
    $("#compare").inert = false;
    w.classList.remove("pending");
  }
  if (index === 1) {
    ioView();
    return;
  }
  trace = simulate(rows, policy, q, cost, choices);
  t = index === 2 ? trace.frames.length - 1 : 0;
  w.innerHTML = `<section class="board"><div class="line"><strong>LabOS <span>/</span> 1 logical CPU</strong><small id="clock"></small></div>
  <div id="machine"></div><div class="line"><strong>Execution history</strong><small>${policy}${policy === "RR" ? " · q = " + q : ""}</small></div>
  <div class="history" id="history"></div><input id="seek" aria-label="Simulation time" type="range" min="0" max="${trace.frames.length - 1}" value="0">
  <div class="reason" id="why" role="status"></div>
  <div class="controls"><button id="back">◀ Back</button><button id="play">▶ Play</button><button id="event">Next event</button><button id="step">Next tick ▶</button><select aria-label="Playback speed" id="speed">${[0.25, 0.5, 1, 2, 4].map((v) => `<option value="${v}" ${v === speed ? "selected" : ""}>${v}×</option>`).join("")}</select><button id="reset">↺ Reset</button></div>
  </section><div id="results"></div>`;
  $("#seek").oninput = (e) => seek(+e.target.value);
  $("#back").onclick = () => seek(t - 1);
  $("#step").onclick = () => seek(t + 1);
  $("#reset").onclick = () => {
    choices = [];
    mount();
  };
  $("#play").onclick = toggle;
  $("#event").onclick = () => {
    const next = trace.frames.find(
      (frame) =>
        frame.t > t &&
        (frame.id !== trace.frames[frame.t - 1].id ||
          frame.reason.includes("arrived") ||
          frame.reason.includes("expired")),
    );
    seek(next?.t ?? trace.frames.length - 1);
  };
  $("#speed").onchange = (e) => {
    speed = +e.target.value;
    if (timer) {
      stop();
      toggle();
    }
  };
  if (isLab()) compare();
  draw();
}
function toggle() {
  if (timer) {
    stop();
    return;
  }
  if (t === trace.frames.length - 1) t = 0;
  $("#play").textContent = "Ⅱ Pause";
  timer = setInterval(() => {
    t++;
    draw();
  }, 850 / speed);
  draw();
}
function seek(value) {
  stop();
  t = Math.min(trace.frames.length - 1, Math.max(0, value));
  draw();
}
function draw() {
  const f = trace.frames[t],
    end = t === trace.frames.length - 1;
  if (end) stop();
  if (index === 0) {
    const start = trace.jobs[1].start;
    $("#delay").textContent =
      (policy === "RR" ? "Round Robin" : "FCFS") +
      " · " +
      (t < start
        ? "Editor waiting for " + t + " units"
        : "Editor first ran at t = " + start);
  }
  const desktop = page === "home" || index === 0;
  const cards = rows
    .map(([arrival, burst], i) => {
      const running = i === f.id;
      const state = running
        ? "Running"
        : arrival > t
          ? "Upcoming"
          : f.left[i]
            ? "Ready"
            : "Finished";
      const progress = Math.round((100 * (burst - f.left[i])) / burst);
      return `<div style="--c:${colors[i]}" class="process ${running ? "running" : ""}"><div>${token(i)} ${desktop ? names[i] : ""}</div>
    ${desktop ? `<svg viewBox="0 0 120 80" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round">${art[i]}</svg>` : ""}
    <small>${desktop ? [progress + "% exported", "Editor", f.left[2] + " units left"][i] : f.left[i] + " / " + burst + " left"}</small>
    <div class="bar"><i style="width:${progress}%"></i></div><small class="state">${state}</small></div>`;
    })
    .join("");
  const wires = rows
    .map((_, i) => {
      const from = ((i + 0.5) * 100) / rows.length;
      if (i !== f.id && !f.queue.includes(i)) return "";
      const dest = i === f.id ? 18.5 : 80;
      const bend = i === f.id ? 72 : 32;
      return `<path class="${i === f.id ? "hot" : ""}" style="stroke:${i === f.id ? colors[i] : "#97a5c4"}" d="M${from} 0 V${bend - 14} Q${from} ${bend} ${from + (dest - from) * 0.16} ${bend} H${dest + (from - dest) * 0.16} Q${dest} ${bend} ${dest} ${bend + 14} V100"/>`;
    })
    .join("");
  $("#machine").innerHTML =
    `<div class="apps ${rows.length > 3 ? "dense" : ""}">${cards}</div><svg class="wires" viewBox="0 0 100 100" preserveAspectRatio="none">${wires}</svg>
  <div class="flow"><div class="cpu" style="--c:${colors[f.id] || "#adb8cf"}"><svg width="34" height="34" viewBox="0 0 32 32" fill="none" stroke="currentColor" stroke-width="1.8"><rect x="6" y="6" width="20" height="20" rx="3"/><path d="M11 2v4m5-4v4m5-4v4M11 26v4m5-4v4m5-4v4M2 11h4m-4 5h4m-4 5h4M26 11h4m-4 5h4m-4 5h4"/></svg> CPU · ${label(f.id)}</div>
  <div class="dispatch">Dispatch<div></div></div><div class="queue"><small>Ready queue</small>${f.queue.map(token).join(" ") || "—"}</div></div>`;
  if (desktop) {
    const status = $(".process:nth-child(2) small");
    status.textContent =
      f.left[1] === 2 ? sample.length + " pending" : sample || "No input";
    status.title =
      f.left[1] === 2 ? "Pending input: " + sample : "Editor output";
  }
  $("#clock").textContent = "t = " + t;
  $("#seek").value = t;
  $("#why").textContent = f.reason;
  $("#back").disabled = t === 0;
  $("#step").disabled = end;
  $("#event").disabled = end;
  $("#play").disabled = trace.frames.length === 1;
  $("#machine").classList.toggle("playing", Boolean(timer));
  const blocks = [];
  for (const frame of trace.frames.slice(0, t)) {
    if (blocks.at(-1)?.id === frame.id) blocks.at(-1).width++;
    else blocks.push({ ...frame, width: 1 });
  }
  $("#history").innerHTML =
    blocks
      .map(
        (b) =>
          `<button title="${label(b.id)} · ${b.t}–${b.t + b.width}" data-time="${b.t}" style="flex:${b.width};min-width:${Math.max(36, 18 * b.width)}px;background-color:${colors[b.id] || "#adb8cf"}" class="${b.id === -2 ? "stripe" : ""}">${label(b.id)}</button>`,
      )
      .join("") +
    (blocks.length ? "" : "<small>Press Play or advance one tick</small>");
  const history = $("#history");
  history.scrollLeft = history.scrollWidth;
  history
    .querySelectorAll("button")
    .forEach((b) => (b.onclick = () => seek(+b.dataset.time)));
  if (index === 2) {
    if (f.id === -3) best = Math.min(best ?? Infinity, average(trace.jobs));
    $("#settings").innerHTML =
      (best != null ? "<p>Best mean wait · " + best.toFixed(2) + "</p>" : "") +
      (f.id === -4
        ? f.queue
            .map(
              (id) =>
                `<button class="answer" data-id="${id}">Run P${id + 1} · ${f.left[id]} unit${f.left[id] === 1 ? "" : "s"}</button>`,
            )
            .join("")
        : "") +
      '<button id="retry">↺ New attempt</button>';
    $("#settings")
      .querySelectorAll("[data-id]")
      .forEach(
        (b) =>
          (b.onclick = () => {
            choices.push(+b.dataset.id);
            mount();
          }),
      );
    $("#retry").onclick = () => {
      choices = [];
      mount();
    };
  }
  $("#results").innerHTML =
    end && f.id === -3
      ? results()
      : !end && page !== "home"
        ? '<button class="secondary" id="finish">Jump to last tick →</button>'
        : "";
  if ($("#finish")) $("#finish").onclick = () => seek(trace.frames.length - 1);
  $("#results")
    .querySelectorAll("[data-info]")
    .forEach(
      (b) => (b.onclick = () => ($("#explain").textContent = b.dataset.info)),
    );
}
function results() {
  const { jobs } = trace;
  return `<h3>Mean wait ${average(jobs).toFixed(2)} · Useful CPU ${((100 * jobs.reduce((a, j) => a + j.burst, 0)) / t).toFixed(1)}%</h3>
  <div class="table"><table><thead><tr><th>Job</th><th>Finish</th><th>Turnaround</th><th>Waiting</th><th>Response</th></tr></thead><tbody>
  ${jobs
    .map(
      (j) =>
        `<tr><td>${label(j.id)}</td>${metrics(j)
          .map(
            (v, i) =>
              `<td><button data-info="${label(j.id)} · ${["Last tick ends at " + v, "Finish − arrival = " + j.end + " − " + j.arrival, "Turnaround − burst = " + (j.end - j.arrival) + " − " + j.burst, "Start − arrival = " + j.start + " − " + j.arrival][i]} = ${v}">${v}</button></td>`,
          )
          .join("")}</tr>`,
    )
    .join(
      "",
    )}</tbody></table></div><p id="explain" role="status">Select a number to inspect its calculation.</p>`;
}
function compare() {
  $("#compare").innerHTML =
    `<h2>Compare this workload</h2><p>Same arrivals and switch cost. Round Robin uses a quantum of ${q}. Select a policy to replay it.</p><div class="table"><table><thead><tr><th>Policy</th><th>Mean wait</th><th>Mean turnaround</th><th>Mean response</th><th>Elapsed</th></tr></thead><tbody>${Object.keys(
      policies,
    )
      .map((key) => {
        const { jobs, frames } = simulate(rows, key, q, cost);
        return `<tr><td><button data-policy="${key}">${key}</button></td>${[2, 1, 3].map((i) => "<td>" + (jobs.reduce((a, j) => a + metrics(j)[i], 0) / jobs.length).toFixed(2) + "</td>").join("")}<td>${frames.length - 1}</td></tr>`;
      })
      .join("")}</tbody></table></div>`;
  $("#compare")
    .querySelectorAll("button")
    .forEach(
      (b) =>
        (b.onclick = () => {
          policy = b.dataset.policy;
          settings();
          mount();
          $("#workspace").scrollIntoView();
        }),
    );
}
function ioView() {
  const stages = [
    ["Running", "Ready", "The editor owns the CPU.", "Request disk read"],
    [
      "Blocked",
      "Running",
      "The editor needs data. Video uses the CPU.",
      "Complete disk read",
    ],
    [
      "Ready",
      "Running",
      "The data arrived. The editor can run again.",
      "Preempt video",
    ],
    ["Running", "Ready", "The editor resumes with the data.", "Finish editor"],
    [
      "Terminated",
      "Running",
      "The editor exited. Video runs again.",
      "Restart",
    ],
  ];
  const [editor, video, why, action] = stages[io];
  $("#workspace").innerHTML =
    `<section class="board"><div class="line"><strong>LabOS / Process states</strong>Step ${io + 1} of 5</div>
  <div class="states">${["Running", "Ready", "Blocked", "Terminated"].map((state) => `<div class="queue"><small>${state}</small>${editor === state ? token(1) + " Editor" : video === state ? token(0) + " Video" : "—"}</div>`).join("")}</div>
  <p role="status">${why}</p><div class="controls"><button id="prev" ${!io ? "disabled" : ""}>Back</button><button id="next">${action} →</button><button id="reset">Reset</button></div></section>`;
  $("#prev").onclick = () => {
    io--;
    ioView();
  };
  $("#next").onclick = () => {
    io = (io + 1) % 5;
    ioView();
  };
  $("#reset").onclick = () => {
    io = 0;
    ioView();
  };
}
window.addEventListener("hashchange", route);
route();
