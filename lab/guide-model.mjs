import { simulate } from "./engine.mjs";

// Each entry is one unit of completed CPU work. The audio device consumes
// one buffered unit per wall tick, independently of the running process.
export const demand = [8, 2, 4];
export const capacity = 6;
export function workload(quantum = 2) {
  const { frames } = simulate(
    demand.map((n) => [0, n, 1]),
    quantum ? "RR" : "FCFS",
    quantum || 1,
  );
  return frames.slice(0, -1).map((frame) => frame.id);
}

export function inspect(order, time) {
  const history = order.slice(0, time);
  const remaining = [...demand];
  let buffer = capacity,
    stalls = 0;
  for (const id of history) {
    remaining[id]--;
    if (buffer) buffer--;
    else stalls++;
    if (id === 2) buffer = Math.min(capacity, buffer + 4);
  }
  const active = order[time] ?? -1;
  const queue = remaining
    .map((_, i) => i)
    .filter((i) => remaining[i] && i !== active);
  // Future first appearances give the actual service order for the
  // fixed all-arrive-at-zero scenarios. Unassigned manual tasks stay in ID order.
  const rank = (i) =>
    order.indexOf(i, time) < 0 ? Infinity : order.indexOf(i, time);
  queue.sort((a, b) => rank(a) - rank(b));
  return {
    active,
    remaining,
    queue,
    buffer,
    stalls,
    history,
    firstKey: history.indexOf(1),
  };
}

export const uninterrupted = workload(0);
export const shared = workload(2);
// Interrupt at tick 4. Only the suffix changes. Run editor, music, then resume video.
export const restored = [0, 0, 0, 0, 1, 1, 2, 2, 0, 0, 2, 2, 0, 0];
export const checkpoint = restored.slice(0, 4);
export function manualTurn(id) {
  return [...checkpoint, id];
}
