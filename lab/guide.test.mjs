import test from "node:test";
import assert from "node:assert/strict";
import {
  inspect,
  workload,
  demand,
  manualTurn,
  shared,
  uninterrupted,
  restored,
  checkpoint,
} from "./guide-model.mjs";
import { simulate } from "./engine.mjs";

test("each slice size uses the same ready order and workload as the simulator", () => {
  for (let q = 0; q <= 8; q++) {
    const path = workload(q);
    const { frames } = simulate(
      demand.map((n) => [0, n, 1]),
      q ? "RR" : "FCFS",
      q || 1,
    );
    assert.equal(path.length, 14);
    for (const frame of frames) {
      const view = inspect(path, frame.t);
      assert.deepEqual(view.remaining, frame.left);
      assert.deepEqual(view.queue, frame.queue);
      assert.equal(view.active, frame.id < 0 ? -1 : frame.id);
      assert.ok(view.buffer >= 0 && view.buffer <= 6);
    }
  }
});
test("the editor displays text after one unit of CPU work", () => {
  for (const [path, tick] of [
    [shared, 3],
    [uninterrupted, 9],
  ]) {
    assert.equal(inspect(path, tick - 1).firstKey, -1);
    assert.equal(inspect(path, tick).firstKey, tick - 1);
  }
});
test("buffer drains before the first empty tick and shorter turns prevent stalls", () => {
  assert.equal(inspect(uninterrupted, 6).buffer, 0);
  assert.equal(inspect(uninterrupted, 6).stalls, 0);
  assert.equal(inspect(uninterrupted, 7).stalls, 1);
  assert.equal(inspect(shared, 14).stalls, 0);
  assert.equal(inspect(shared, 14).firstKey + 1, 3);
});
test("timer interrupt preserves the export and lets the editor run", () => {
  assert.deepEqual(restored.slice(0, 4), uninterrupted.slice(0, 4));
  assert.equal(inspect(restored, 5).firstKey, 4);
  assert.equal(inspect(restored, 8).active, 0);
  assert.equal(inspect(restored, 8).remaining[0], 4);
  assert.deepEqual(inspect(restored, 14).remaining, [0, 0, 0]);
});
test("each scheduler choice replays the same checkpoint for one tick", () => {
  const results = [0, 1, 2].map((id) => {
    assert.deepEqual(manualTurn(id).slice(0, 4), checkpoint);
    return inspect(manualTurn(id), 5);
  });
  assert.deepEqual(
    results.map((f) => f.remaining[0]),
    [3, 4, 4],
  );
  assert.deepEqual(
    results.map((f) => f.firstKey),
    [-1, 4, -1],
  );
  assert.deepEqual(
    results.map((f) => f.buffer),
    [1, 1, 5],
  );
});
