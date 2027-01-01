section("Cross-disciplinary field models");
add(
  "Wind and migration",
  "Can a bird hold a straight course in crosswinds?",
  "Cancel crosswind with part of the airspeed vector. Add tailwind to the remaining forward speed, then divide distance by ground speed.",
  "Hours per leg. Speeds in km/h, negative tailwind means headwind. Assumes steady airspeed and no rest stops.",
  { legsKm: [60, 60], airspeed: 50, crosswind: [30, 0], tailwind: [-10, 10] },
  [2, 1],
  (x, v, c, t) => {
    pair(x, c);
    pair(x, t);
    positive(v, ...x);
    return x.map((d, i) => {
      check(Math.abs(c[i]) <= v, "Crosswind prevents this course.");
      const speed = Math.sqrt(v * v - c[i] ** 2) + t[i];
      check(speed > 0, "No forward progress.");
      return d / speed;
    });
  },
);
add(
  "Habitat random walk",
  "Where might an animal be after several moves?",
  "Spread probability from each patch along outgoing corridors in proportion to their weights. Repeat without random sampling.",
  "Final patch probabilities. Each row gives relative outgoing weights, including any stay weight. The animal has no memory.",
  {
    weights: [
      [1, 1, 0],
      [1, 0, 1],
      [0, 1, 1],
    ],
    start: 0,
    moves: 2,
  },
  [0.5, 0.25, 0.25],
  (x, s, n) => {
    const k = x.length;
    natural(k, 100);
    natural(s + 1, k);
    natural(n);
    budget(n, k * k);
    const transition = x.map((row) => {
      series(row);
      check(row.length === k);
      counts(row);
      const z = sum(row);
      return row.map((v) => v / z);
    });
    let p = range(k).map((i) => Number(i === s));
    for (let t = 0; t < n; t++)
      p = range(k).map((j) => sum(p.map((v, i) => v * transition[i][j])));
    return p;
  },
);
add(
  "Patch occupancy",
  "How much habitat remains occupied as local colonies disappear?",
  "Add colonization from occupied to empty patches and subtract local losses each season.",
  "Occupied fraction after each season. Equal patch sizes and uniform connectivity are simplifying assumptions.",
  { occupied: 0.5, colonization: 0.6, loss: 0.1, seasons: 2 },
  [0.6, 0.684],
  (p, c, l, n) => {
    natural(n);
    check(Math.min(p, c, l) >= 0 && Math.max(p, c, l) <= 1);
    return range(n).map(() => (p += c * p * (1 - p) - l * p));
  },
);
add(
  "Light under a canopy",
  "How much light reaches different forest layers?",
  "Accumulate leaf area index from top to bottom. Multiply incident light by exp(−extinction × cumulative index).",
  "Light below each layer in input units. Ignores gaps and reflected light.",
  { incident: 800, extinction: 0.5, layerIndex: [1, 1, 2] },
  [485.22452777, 294.30355294, 108.26822659],
  (a, k, x) => {
    check(Math.min(a, k, ...x) >= 0);
    let s = 0;
    return x.map((v) => a * Math.exp(-k * (s += v)));
  },
);
add(
  "Body size scaling",
  "How might energy demand change with animal mass?",
  "Divide each mass by a reference mass. Raise that ratio to a chosen exponent and multiply by the reference rate.",
  "Modeled watts. This illustrative scaling exponent must be fitted for the group under study.",
  { referenceKg: 1, referenceW: 2, exponent: 0.75, massesKg: [1, 16, 81] },
  [2, 16, 54],
  (m, p, e, x) => {
    positive(m, p, ...x);
    return x.map((v) => p * (v / m) ** e);
  },
);
add(
  "Call localization",
  "Where along a line did a bird call originate?",
  "Convert the arrival delay at the right microphone relative to the left into a distance difference. Solve the two path lengths.",
  "Metres from the left sensor. Source must lie on the segment, clocks synchronized and sound speed uniform.",
  { separationM: 34, soundMps: 340, rightMinusLeftS: 0.05 },
  8.5,
  (d, v, t) => {
    positive(d, v);
    check(
      Math.abs(v * t) <= d,
      "Delay exceeds the travel time between sensors.",
    );
    return (d - v * t) / 2;
  },
);
add(
  "Track straightness",
  "How direct was an animal’s recorded path?",
  "Sum Euclidean segment lengths. Divide endpoint displacement by total path length.",
  "Straightness from 0 to 1 for planar points. Sparse sampling can hide turns.",
  {
    points: [
      [0, 0],
      [3, 0],
      [3, 4],
    ],
  },
  5 / 7,
  (x) => {
    check(x.length >= 2);
    x.forEach((p) => {
      series(p);
      check(p.length === 2);
    });
    const dist = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1]);
    return dist(x[0], x.at(-1)) / sum(x.slice(1).map((p, i) => dist(p, x[i])));
  },
);
add(
  "Crowd flow",
  "Why might more people in a corridor reduce throughput?",
  "Let walking speed fall linearly to zero at the assumed jam density. Multiply density by speed and width.",
  "Illustrative people per second. This idealized curve is unsuitable for real evacuation or building design.",
  { peoplePerM2: [0, 1, 2, 3, 4], jam: 4, freeMps: 1.5, widthM: 2 },
  [0, 2.25, 3, 2.25, 0],
  (x, j, v, w) => {
    positive(j, v, w);
    check(Math.min(...x) >= 0 && Math.max(...x) <= j);
    return x.map((d) => d * v * (1 - d / j) * w);
  },
);
add(
  "Survey detection",
  "How easily might repeated visits miss a species?",
  "Multiply the probabilities of missing it on all visits. Subtract from one.",
  "Chance of at least one detection given presence. Assumes independent visits and no false detections.",
  { detectionChances: [0.5, 0.4, 0.5] },
  0.85,
  (x) => {
    check(Math.min(...x) >= 0 && Math.max(...x) <= 1);
    return 1 - x.reduce((a, v) => a * (1 - v), 1);
  },
);
add(
  "Foraging energy balance",
  "Is a richer but distant food patch worth the flight?",
  "Subtract round-trip travel energy from each reward. Divide by travel plus feeding time.",
  "Net joules per second per patch. Negative scores imply energy loss. Danger and competition are omitted.",
  {
    oneWayM: [10, 50, 100],
    rewardJ: [60, 150, 200],
    speedMps: 10,
    flightW: 5,
    feedingS: 3,
  },
  [10, 100 / 13, 100 / 23],
  (x, y, v, p, h) => {
    pair(x, y);
    positive(v, h);
    check(Math.min(p, ...x, ...y) >= 0);
    return x.map((d, i) => {
      const t = (2 * d) / v;
      return (y[i] - t * p) / (t + h);
    });
  },
);
