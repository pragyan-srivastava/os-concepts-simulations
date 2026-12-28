import { test } from "node:test";
import assert from "node:assert/strict";
import { simulate, metrics, policies } from "./engine.mjs";
const order = (...args) =>
  simulate(...args)
    .frames.slice(0, -1)
    .map((f) => f.id);
test("quantum boundary arrival enters once before requeue", () => {
  assert.deepEqual(
    order(
      [
        [0, 6],
        [2, 1],
        [5, 1],
      ],
      "RR",
    ),
    [0, 0, 1, 0, 0, 2, 0, 0],
  );
});
test("priority, SJF and SRTF", () => {
  const rows = [
    [0, 4, 2],
    [1, 1, 3],
    [1, 2, 1],
  ];
  assert.deepEqual(order(rows, "Priority"), [0, 0, 0, 0, 2, 2, 1]);
  assert.deepEqual(order(rows, "SJF"), [0, 0, 0, 0, 1, 2, 2]);
  assert.deepEqual(order(rows, "SRTF"), [0, 1, 2, 2, 0, 0, 0]);
});
test("arrival during switch and idle gaps", () => {
  assert.deepEqual(
    order(
      [
        [1, 1],
        [1, 2],
        [3, 1],
      ],
      "SRTF",
      2,
      1,
    ),
    [-1, 0, -2, 2, -2, 1, 1],
  );
  assert.deepEqual(
    order(
      [
        [0, 3],
        [6, 1],
      ],
      "RR",
      1,
      1,
    ),
    [0, 0, 0, -1, -1, -1, 1],
  );
});
test("manual choices pause the simulation", () => {
  const s = simulate(
    [
      [0, 8],
      [0, 1],
    ],
    "Manual",
    2,
    0,
    [1],
  );
  assert.equal(s.frames.at(-1).id, -4);
  assert.deepEqual(s.frames.at(-1).queue, [0]);
});
test("work conservation, timing and complete ready queue", () => {
  for (const policy of Object.keys(policies))
    for (let a = 0; a < 8; a++)
      for (let b = 1; b < 7; b++)
        for (const cost of [0, 1, 3]) {
          const { jobs, frames } = simulate(
            [
              [a, b, 1],
              [3, 4, 3],
              [0, 7, 2],
              [1, 2, 1],
            ],
            policy,
            b,
            cost,
          );
          for (const job of jobs) {
            const ticks = frames.filter((f) => f.id === job.id);
            assert.equal(ticks.length, job.burst);
            assert.equal(job.start, ticks[0].t);
            assert.equal(job.end, ticks.at(-1).t + 1);
            assert.equal(
              metrics(job)[2],
              frames.filter((f) => f.queue.includes(job.id)).length,
            );
          }
          for (const f of frames) {
            const ready = jobs.filter(
              (j) => j.arrival <= f.t && j.end > f.t && j.id !== f.id,
            );
            assert.deepEqual(
              [...f.queue].sort(),
              ready.map((j) => j.id),
            );
          }
        }
});
