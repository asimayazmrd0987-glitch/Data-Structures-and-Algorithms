section("Ecology and animal behavior");
function counts(x) {
  check(
    Math.min(...x) >= 0 && sum(x) > 0,
    "Counts must be nonnegative with a positive total.",
  );
}
add(
  "Foraging with memory",
  "Which patch should a hungry bird inspect next?",
  "Skip recently visited indices and patches beyond reach. Choose the closest remaining patch.",
  "Zero-based patch index, or −1 if none. Assumes safety and hunger checks from the original guide already passed.",
  { distanceM: [8, 3, 5, 1], recent: [3, 1], reachM: 7 },
  2,
  (x, r, d) => {
    check(
      Math.min(d, ...x) >= 0 &&
        r.every((i) => Number.isInteger(i) && i >= 0 && i < x.length),
    );
    const seen = new Set(r);
    return x.reduce(
      (best, v, i) =>
        !seen.has(i) && v <= d && (best < 0 || v < x[best]) ? i : best,
      -1,
    );
  },
);
add(
  "Logistic growth",
  "How might a herd approach a habitat limit?",
  "Add r·N·(1 − N/K) each season using the previous count.",
  "Expected abundance per season. Use initial abundance up to capacity and growth from 0 to 1.",
  { initial: 50, capacity: 100, growth: 1, seasons: 3 },
  [75, 93.75, 99.609375],
  (x, k, r, n) => {
    positive(k);
    natural(n);
    check(x >= 0 && x <= k && r >= 0 && r <= 1);
    return range(n).map(() => (x += r * x * (1 - x / k)));
  },
);
add(
  "Predator and prey",
  "How do two animal populations affect one another?",
  "Calculate encounters as prey times predators. Update both populations simultaneously by Euler steps.",
  "Rows [prey,predators]. Coefficients are illustrative per time unit. Reduce the step if populations turn negative.",
  {
    prey: 40,
    predators: 10,
    growth: 0.5,
    hunt: 0.02,
    conversion: 0.01,
    loss: 0.3,
    step: 0.1,
    ticks: 2,
  },
  [
    [41.2, 10.1],
    [42.42776, 10.21312],
  ],
  (x, y, a, b, c, d, h, n) => {
    natural(n);
    positive(h);
    check(Math.min(x, y, a, b, c, d) >= 0);
    return range(n).map(() => {
      const meetings = x * y;
      x += h * (a * x - b * meetings);
      y += h * (c * meetings - d * y);
      check(x >= 0 && y >= 0, "Reduce the time step.");
      return [x, y];
    });
  },
);
add(
  "Shannon diversity",
  "How evenly are sightings distributed among species?",
  "Convert counts to shares. Sum −p ln p over positive shares.",
  "Diversity in nats. Compare surveys with similar sampling effort.",
  { sightings: [4, 4, 4, 4] },
  1.38629436112,
  (x) => {
    counts(x);
    const total = sum(x);
    return sum(
      x.filter(Boolean).map((v) => (-v / total) * Math.log(v / total)),
    );
  },
);
add(
  "Simpson diversity",
  "How likely are two independent sightings to differ in species?",
  "Square each species share. Subtract the sum from one.",
  "Probability under sampling with replacement. Common species weigh heavily.",
  { counts: [5, 3, 2] },
  0.62,
  (x) => {
    counts(x);
    const s = sum(x);
    return 1 - dot(x, x) / s ** 2;
  },
);
add(
  "Chapman estimator",
  "How many animals might live in a closed reserve?",
  "Add one to each survey count, multiply, divide by recaptures plus one, then subtract one.",
  "Estimated individuals. Requires retained marks and comparable capture chances. Few recaptures give high uncertainty.",
  { marked: 19, secondCatch: 14, recaptured: 4 },
  59,
  (a, b, c) => {
    [a, b, c].forEach((v) => natural(v, 1e9));
    check(c <= Math.min(a, b));
    return ((a + 1) * (b + 1)) / (c + 1) - 1;
  },
);
add(
  "Age projection",
  "How does age structure change a population forecast?",
  "Use adult fertility for new juveniles. Combine surviving juveniles and surviving adults for next season’s adults.",
  "Rows [juveniles,adults]. Assumes constant rates and no migration.",
  {
    young: 20,
    adults: 40,
    fertility: 1.5,
    mature: 0.5,
    survive: 0.75,
    years: 2,
  },
  [
    [60, 40],
    [60, 60],
  ],
  (j, a, f, m, s, n) => {
    natural(n);
    check(Math.min(j, a, f, m, s) >= 0 && Math.max(m, s) <= 1);
    return range(n).map(() => ([j, a] = [a * f, j * m + a * s]));
  },
);
add(
  "Habitat overlap",
  "How similar are two species lists?",
  "Remove repeated IDs. Divide the size of the intersection by the size of the union.",
  "Jaccard similarity from 0 to 1. Presence alone ignores abundance.",
  { siteA: [1, 2, 3], siteB: [2, 3, 4] },
  0.5,
  (a, b) => {
    const B = new Set(b);
    return (
      [...new Set(a)].filter((i) => B.has(i)).length /
      new Set([...a, ...b]).size
    );
  },
);
add(
  "Flock alignment",
  "What direction does a flock favor across the 360° boundary?",
  "Convert bearings to unit vectors. Average the components, then recover the angle and magnitude.",
  "Returns [bearing degrees, coherence]. Opposite headings may have no mean direction.",
  { bearings: [350, 30] },
  [10, 0.939692621],
  (x) => {
    const t = x.map((v) => (v * Math.PI) / 180),
      a = mean(t.map(Math.cos)),
      b = mean(t.map(Math.sin));
    check(Math.hypot(a, b) > 1e-10, "No clear mean direction.");
    return [((Math.atan2(b, a) * 180) / Math.PI + 360) % 360, Math.hypot(a, b)];
  },
);
add(
  "Distance dispersal",
  "How much seed rain reaches plots at different distances?",
  "Multiply source intensity by exp(−distance/scale) for each plot.",
  "Relative local intensity. This simple decay ignores wind and terrain.",
  { source: 100, scaleM: 10, plotsM: [0, 10, 20] },
  [100, 36.787944117, 13.533528324],
  (a, s, x) => {
    positive(s);
    check(Math.min(a, ...x) >= 0);
    return x.map((v) => a * Math.exp(-v / s));
  },
);
