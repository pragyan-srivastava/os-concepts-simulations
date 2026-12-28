// One logical CPU. Each frame is the state at the beginning of a time unit.
export const policies = {
  FCFS: "First come, first served",
  SJF: "Shortest job first",
  SRTF: "Shortest remaining time",
  RR: "Round Robin",
  Priority: "Priority (non-preemptive)",
};

export function simulate(
  rows,
  policy = "RR",
  quantum = 2,
  cost = 0,
  choices = [],
) {
  const jobs = rows.map(([arrival, burst, priority], id) => ({
    id,
    arrival,
    burst,
    priority,
    left: burst,
  }));
  const frames = [],
    ready = [];
  let running = null,
    slice = 0,
    last = null,
    switching = 0,
    paid = false,
    decisions = 0;
  const snapshot = (t, id, reason) =>
    frames.push({
      t,
      id,
      reason,
      queue: ready.map((j) => j.id),
      left: jobs.map((j) => j.left),
    });
  const rank = (j) =>
    policy === "SJF"
      ? j.burst
      : policy === "SRTF"
        ? j.left
        : policy === "Priority"
          ? j.priority
          : 0;
  for (let t = 0; t < 5000; t++) {
    let reason = "";
    const entering = jobs.filter((j) => j.arrival === t);
    ready.push(...entering);
    if (entering.length)
      reason = entering.map((j) => "P" + (j.id + 1)).join(", ") + " arrived. ";
    if (running?.left === 0) {
      reason += "P" + (running.id + 1) + " finished. ";
      running = null;
    }
    if (
      running &&
      ((policy === "RR" && slice === quantum) ||
        (policy === "SRTF" && ready.some((j) => j.left < running.left)))
    ) {
      reason +=
        policy === "RR" ? "Time slice expired. " : "A shorter job is ready. ";
      ready.push(running);
      running = null;
    }
    if (!running && !ready.length) {
      if (jobs.every((j) => !j.left)) {
        snapshot(t, -3, reason + "All jobs complete.");
        return { frames, jobs };
      }
      snapshot(t, -1, reason + "CPU idle until the next arrival.");
      last = null;
      continue;
    }
    if (!running) {
      if (policy !== "RR")
        ready.sort(
          (a, b) => rank(a) - rank(b) || a.arrival - b.arrival || a.id - b.id,
        );
      if (policy === "Manual" && choices[decisions] === undefined) {
        snapshot(t, -4, reason + "Choose a ready job.");
        return { frames, jobs };
      }
      const index =
        policy === "Manual"
          ? ready.findIndex((j) => j.id === choices[decisions])
          : 0;
      if (index < 0) throw Error("Task is not ready");
      if (cost && last !== null && last !== ready[index].id && !paid) {
        switching = cost;
        paid = true;
      }
      if (switching > 0) {
        switching--;
        snapshot(
          t,
          -2,
          reason + "Switching tasks. No application work this tick.",
        );
        continue;
      }
      paid = false;
      running = ready.splice(index, 1)[0];
      decisions++;
      slice = 0;
      running.start ??= t;
      reason += "P" + (running.id + 1) + " dispatched.";
    }
    snapshot(
      t,
      running.id,
      reason || "P" + (running.id + 1) + " continues running.",
    );
    running.left--;
    if (!running.left) running.end = t + 1;
    slice++;
    last = running.id;
  }
  throw Error("Trace exceeds the lab limit");
}
export function metrics(j) {
  const turnaround = j.end - j.arrival;
  return [j.end, turnaround, turnaround - j.burst, j.start - j.arrival];
}
