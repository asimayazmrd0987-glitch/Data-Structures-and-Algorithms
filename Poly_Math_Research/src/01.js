section("Numerical mathematics");
add(
  "Bisection",
  "How wide is a square with a known area?",
  "Bracket the side between zero and max(1, area). Halve the interval 80 times, keeping the half containing the root.",
  "Side length in the original distance unit. This bracket assumes a nonnegative area.",
  { area: 49 },
  7,
  (area) => {
    check(area >= 0);
    if (!area) return 0;
    let l = 0,
      r = Math.max(1, area);
    for (let i = 0; i < 80; i++) {
      const m = (l + r) / 2;
      if (m * m < area) l = m;
      else r = m;
    }
    return (l + r) / 2;
  },
);
add(
  "Newton cube root",
  "What side fits a cube of a given volume?",
  "Start above the root. Replace x by (2x + volume/x²)/3 until the estimate settles.",
  "Side length. Volume must be positive.",
  { volume: 125 },
  5,
  (v) => {
    positive(v);
    let x = Math.max(1, v);
    for (let i = 0; i < 120; i++) x = (2 * x + v / x / x) / 3;
    return x;
  },
);
add(
  "Trapezoidal integration",
  "How much water passed a flow meter?",
  "Average consecutive rates. Multiply each by the time interval and add.",
  "Litres, assuming linear changes between equally spaced samples.",
  { litresPerSecond: [0, 2, 4, 2], seconds: 2 },
  14,
  (x, h) => {
    positive(h);
    check(x.length > 1);
    return h * (sum(x) - (x[0] + x.at(-1)) / 2);
  },
);
add(
  "Simpson integration",
  "How far did a vehicle move?",
  "Weight endpoint speeds once and interior speeds alternately four and two times. Multiply by step/3.",
  "Metres. Use an odd number of equally spaced readings, at least three.",
  { metresPerSecond: [0, 1, 4], seconds: 1 },
  8 / 3,
  (x, h) => {
    positive(h);
    check(x.length >= 3 && x.length % 2 === 1);
    return (
      (h *
        sum(
          x.map(
            (v, i) => v * (i === 0 || i === x.length - 1 ? 1 : i % 2 ? 4 : 2),
          ),
        )) /
      3
    );
  },
);
add(
  "Central differences",
  "How quickly is a sensor reading changing?",
  "Subtract the reading before each interior point from the one after it. Divide by twice the time step.",
  "Rates per second at interior points. Noise can dominate small differences.",
  { readings: [0, 1, 4, 9, 16], seconds: 1 },
  [2, 4, 6],
  (x, h) => {
    positive(h);
    check(x.length >= 3);
    return x.slice(2).map((v, i) => (v - x[i]) / (2 * h));
  },
);
add(
  "Linear interpolation",
  "What was the temperature between two readings?",
  "Find the fraction of time elapsed. Add that fraction of the observed change to the starting temperature.",
  "Degrees Celsius. Query time must fall between the two times.",
  { start: 2, end: 6, firstC: 12, lastC: 20, time: 3 },
  14,
  (a, b, x, y, t) => {
    check(a < b && t >= a && t <= b);
    return x + ((y - x) * (t - a)) / (b - a);
  },
);
add(
  "Horner evaluation",
  "How can a meter apply a polynomial calibration efficiently?",
  "Read coefficients from highest power down. Multiply the running total by the input before adding each coefficient.",
  "Calibrated reading. Validity depends on the fitted calibration range.",
  { coefficients: [2, -3, 5], input: 4 },
  25,
  (c, x) => c.reduce((a, v) => a * x + v, 0),
);
add(
  "Gaussian elimination",
  "What two quantities satisfy simultaneous measurements?",
  "Choose the larger first pivot. Eliminate the first variable in row two and back-substitute.",
  "Returns [x,y] for rows [a,b,c] meaning ax + by = c. Nearly dependent rows are sensitive to noise.",
  { row1: [2, 1, 7], row2: [1, -1, 2] },
  [3, 1],
  (p, q) => {
    check(p.length === 3 && q.length === 3);
    if (Math.abs(p[0]) < Math.abs(q[0])) [p, q] = [q, p];
    const [a, b, c] = p,
      [d, e, f] = q;
    check(a !== 0 && a * e !== b * d, "No unique solution.");
    const y = (f - (c * d) / a) / (e - (b * d) / a);
    return [(c - b * y) / a, y];
  },
);
add(
  "Golden section search",
  "Where should a depot sit along a line to minimize total travel distance?",
  "Bracket all locations. Compare total distances at two interior points and trim the more expensive end repeatedly.",
  "One minimizing coordinate. Even-sized samples can have many optimal points.",
  { locations: [1, 2, 6, 7, 20] },
  6,
  (x) => {
    let a = Math.min(...x),
      b = Math.max(...x);
    const cost = (t) => sum(x.map((v) => Math.abs(v - t)));
    for (let i = 0; i < 80; i++) {
      const d = (b - a) * 0.38196601125;
      if (cost(a + d) < cost(b - d)) b -= d;
      else a += d;
    }
    return (a + b) / 2;
  },
);
add(
  "Runge-Kutta integration",
  "How does a tank fill when the drain rate rises with level?",
  "Estimate the slope inflow − k·volume at the start, twice at mid-step and once at the end. Combine in ratio 1:2:2:1.",
  "Litres after each step. Use k in inverse minutes and k·step ≤ 1.",
  { initialL: 0, inflowLmin: 10, k: 1, minutes: 1, steps: 2 },
  [6.25, 8.59375],
  (v, q, k, h, n) => {
    natural(n);
    positive(h);
    check(Math.min(v, q, k) >= 0 && k * h <= 1);
    const f = (x) => q - k * x;
    return range(n).map(() => {
      const a = f(v),
        b = f(v + (h * a) / 2),
        c = f(v + (h * b) / 2),
        d = f(v + h * c);
      return (v += (h * (a + 2 * b + 2 * c + d)) / 6);
    });
  },
);
