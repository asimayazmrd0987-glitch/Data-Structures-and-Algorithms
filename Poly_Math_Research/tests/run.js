// Run with node tests/run.js from the repository root. No package install.
const fs = require("node:fs"),
  vm = require("node:vm"),
  assert = require("node:assert/strict");
const source = [
  "catalog",
  ...Array.from({ length: 12 }, (_, i) => String(i + 1).padStart(2, "0")),
]
  .map((f) => fs.readFileSync("src/" + f + ".js", "utf8"))
  .join("\n");
const { catalog, run, fieldPlan } = vm.runInNewContext(
  source + "\n;({catalog,run,fieldPlan})",
);
function close(a, b) {
  if (Array.isArray(b)) {
    assert(Array.isArray(a));
    assert.equal(a.length, b.length);
    b.forEach((v, i) => close(a[i], v));
  } else
    assert(Math.abs(a - b) < 1e-7 * Math.max(1, Math.abs(b)), a + " vs " + b);
}
const byName = (name) => catalog.find((item) => item.name === name);
function test(name, fields) {
  const item = byName(name);
  return run(item, { ...item.sample, ...fields });
}
assert.equal(new Set(catalog.map((i) => i.name)).size, 120);
for (const item of catalog) {
  try {
    const before = JSON.stringify(item.sample);
    close(run(item, item.sample), item.expected);
    assert.equal(JSON.stringify(item.sample), before);
    assert.throws(() => run(item, {}));
  } catch (e) {
    console.error(item.name);
    throw e;
  }
}
for (const [name, input] of [
  ["Gaussian elimination", { row2: [4, 2, 14] }],
  ["Heat diffusion", { ratio: 0.51 }],
  [
    "Topological order",
    {
      edges: [
        [1, 0],
        [0, 1],
      ],
    },
  ],
  ["Dijkstra routing", { edges: [[0, 1, -1]] }],
  ["Refraction", { fromIndex: 2, toIndex: 1, degrees: 75 }],
  ["Pearson correlation", { x: [2, 2, 2] }],
  ["Wind and migration", { crosswind: [60, 0] }],
  ["Reservoir balance", { inflow: [5] }],
  ["Running variance", { data: [1] }],
  ["Median filter", { width: 2 }],
  ["Habitat random walk", { weights: [[0]] }],
  ["Call localization", { rightMinusLeftS: 2 }],
])
  assert.throws(() => test(name, input), undefined, name);
close(test("Foraging with memory", { recent: [] }), 3);
close(test("Foraging with memory", { reachM: 0 }), -1);
close(test("Bisection", { area: 0 }), 0);
close(test("Minimum packs", { sizes: [2], target: 3 }), -1);
close(test("Peak detection", { signal: [0, 0, 0] }), []);
for (let i = 1; i <= 50; i++) {
  const inflow = test("Rain capture", { roofM2: i }),
    demand = [5, 10, 20];
  let last = 50;
  test("Reservoir balance", { inflow, demand }).forEach(
    ([stored, spill, missing], j) => {
      close(last + inflow[j], stored + spill + demand[j] - missing);
      last = stored;
    },
  );
  const [u, v] = test("Elastic collision", { mass1: i });
  close(i * u + v, 3 * i);
  close(i * u * u + v * v, 9 * i);
  close(
    test("Largest remainder allocation", { kits: i }).reduce((a, b) => a + b),
    i,
  );
  close(
    test("Habitat random walk", { moves: i }).reduce((a, b) => a + b),
    1,
  );
  close(test("Heat diffusion", { temperatures: [i, i, i] }), [i, i, i]);
}
close(fieldPlan(test("Field area", {}), 12, 5, 0.8, 20, 0.7), [1050, 0.08175]);
close(fieldPlan(120, 12, 15, 0.8, 20, 0.7), [0, 0]);
close(
  test("Peak room demand", {
    bookings: [
      [0, 3],
      [3, 6],
    ],
  }),
  1,
);
close(test("Build critical path", { dependencies: [] }), [2, 5, 3, 4]);
close(
  test("Outage overlap", {
    incidents: [
      [3, 5],
      [0, 10],
      [5, 10],
    ],
  }),
  10,
);
close(test("Maximum delivery flow", { links: [[0, 1, 5]] }), 0);
close(
  test("Maximum delivery flow", {
    links: [
      [0, 3, 5],
      [0, 3, 7],
    ],
  }),
  12,
);
close(test("Error budget", { failures: 104 }), -4);
close(test("Expiry priority", { daysLeft: [-1, -1, -1] }), [0, 0, 0]);
close(test("Contour elevation", { distanceM: [0, 0] }), 125);
for (const [name, input] of [
  ["Token bucket", { arrivalSeconds: [3, 2] }],
  ["Backlog drain time", { arrivalsPerMin: 80 }],
  [
    "Build critical path",
    {
      dependencies: [
        [0, 1],
        [1, 0],
      ],
    },
  ],
  ["Pump electricity", { efficiency: 0 }],
  ["Maximum delivery flow", { source: 3 }],
  ["Service coverage", { minutes: [[2, 3], [5]] }],
  ["Parcel bin packing", { limitKg: 1 }],
  ["Latency threshold compliance", { withinLimit: [101, 0] }],
])
  assert.throws(() => test(name, input), undefined, name);
for (let i = 1; i <= 50; i++) {
  const vertices = [
    [0, 0],
    [i, 0],
    [i, i + 1],
    [0, i + 1],
  ];
  close(test("Field area", { vertices: vertices.reverse() }), i * (i + 1));
  const loads = test("Parcel bin packing", {
    weightsKg: [i, 1, i + 1, i],
    limitKg: i + 2,
  });
  assert(loads.every((v) => v <= i + 2));
  close(
    loads.reduce((a, b) => a + b, 0),
    3 * i + 2,
  );
  // Compare maximum flow with every cut on a four-node graph.
  const links = [
    [0, 1, i],
    [0, 2, 12],
    [1, 2, 5],
    [1, 3, 9],
    [2, 3, 3 + (i % 7)],
  ];
  const cuts = [[0], [0, 1], [0, 2], [0, 1, 2]].map((set) =>
    links.reduce(
      (a, [u, v, w]) => a + (set.includes(u) && !set.includes(v) ? w : 0),
      0,
    ),
  );
  close(test("Maximum delivery flow", { links }), Math.min(...cuts));
}
console.log(
  "120 reference examples, input checks, boundary cases and 50 rounds of conservation tests passed.",
);
