section("Statistics and prediction");
function centered(x) {
  const m = mean(x);
  return x.map((v) => v - m);
}
function median(x) {
  const a = sorted(x),
    i = Math.floor(x.length / 2);
  return x.length % 2 ? a[i] : (a[i - 1] + a[i]) / 2;
}
add(
  "Running variance",
  "How variable are repeated sensor readings?",
  "Update the mean with each new deviation. Accumulate the product of deviations from the old and new means.",
  "Returns [mean,sample variance] using Welford’s method. Requires two or more observations.",
  { data: [1, 2, 3, 4, 5] },
  [3, 2.5],
  (x) => {
    check(x.length > 1);
    let m = 0,
      s = 0;
    x.forEach((v, i) => {
      const d = v - m;
      m += d / (i + 1);
      s += d * (v - m);
    });
    return [m, s / (x.length - 1)];
  },
);
add(
  "Median absolute deviation",
  "How spread out are readings despite a large spike?",
  "Find the median. Take the median of absolute distances from it.",
  "Returns [median, raw MAD]. Repeated values may give zero even with a spike.",
  { data: [1, 2, 3, 4, 99] },
  [3, 1],
  (x) => {
    const m = median(x);
    return [m, median(x.map((v) => Math.abs(v - m)))];
  },
);
add(
  "Pearson correlation",
  "Do two measurements move together linearly?",
  "Centre both series. Divide the dot product by the product of their lengths.",
  "Correlation from −1 to 1. Constant inputs are undefined and association does not prove cause.",
  { x: [1, 2, 3], y: [4, 2, 1] },
  -0.981980506,
  (x, y) => {
    pair(x, y);
    const a = centered(x),
      b = centered(y);
    return dot(a, b) / Math.sqrt(dot(a, a) * dot(b, b));
  },
);
add(
  "Least squares line",
  "How can a sensor reading predict a reference value?",
  "Divide centred cross-products by centred input sum of squares. Recover the intercept from the means.",
  "Returns [slope,intercept] for y = slope·x + intercept. Extrapolation can mislead.",
  { x: [1, 2, 3], y: [3, 5, 7] },
  [2, 1],
  (x, y) => {
    pair(x, y);
    const a = centered(x),
      m = dot(a, centered(y)) / dot(a, a);
    return [m, mean(y) - m * mean(x)];
  },
);
add(
  "Quantile interpolation",
  "How long do the slowest service requests take?",
  "Sort durations. Interpolate at zero-based rank p·(n−1).",
  "Quantile in input units. Other percentile conventions may differ.",
  { durations: [2, 5, 8, 10], p: 0.9 },
  9.4,
  (x, p) => {
    check(p >= 0 && p <= 1);
    const a = sorted(x),
      r = p * (x.length - 1),
      i = Math.floor(r);
    return a[i] + (r - i) * (a[Math.ceil(r)] - a[i]);
  },
);
add(
  "Bayesian sensor update",
  "Given a warning, how probable is a real fault?",
  "Multiply prior fault chance by detection chance. Divide by total warning probability across fault and normal states.",
  "Posterior probability. Use representative rates between zero and one.",
  { prior: 0.1, detection: 0.9, falseAlarm: 0.05 },
  2 / 3,
  (p, d, f) => {
    check(Math.min(p, d, f) >= 0 && Math.max(p, d, f) <= 1);
    return (p * d) / (p * d + (1 - p) * f);
  },
);
add(
  "Nearest neighbor vote",
  "Which labeled group best matches a new reading?",
  "Order observations by absolute distance to the query. Count labels among the closest k.",
  "Numeric class ID. Tied votes favor the nearest represented class. One feature only.",
  { values: [2, 4, 6, 8, 10], labels: [0, 0, 1, 1, 1], query: 7, k: 3 },
  1,
  (x, y, q, k) => {
    pair(x, y);
    natural(k, x.length);
    const votes = new Map();
    for (const i of range(x.length)
      .sort((i, j) => Math.abs(x[i] - q) - Math.abs(x[j] - q))
      .slice(0, k))
      votes.set(y[i], (votes.get(y[i]) || 0) + 1);
    return [...votes].sort((a, b) => b[1] - a[1])[0][0];
  },
);
add(
  "Two-means clustering",
  "Do readings separate into two levels?",
  "Start centres at the extremes. Assign each point to its closer centre and recompute means up to 100 times.",
  "Returns two centres. A split can appear even in a single continuous distribution.",
  { readings: [1, 2, 3, 10, 12] },
  [2, 11],
  (x) => {
    let a = Math.min(...x),
      b = Math.max(...x);
    check(a < b);
    for (let i = 0; i < 100; i++) {
      const m = (a + b) / 2,
        l = mean(x.filter((v) => v <= m)),
        r = mean(x.filter((v) => v > m));
      if (l === a && r === b) break;
      a = l;
      b = r;
    }
    return [a, b];
  },
);
add(
  "Forecast error",
  "How far did demand estimates miss?",
  "Subtract predictions from observations. Average absolute errors and take the square root of mean squared error.",
  "Returns [MAE,RMSE] in original units. RMSE emphasizes large misses.",
  { actual: [3, 6, 9], predicted: [3, 3, 13] },
  [7 / 3, Math.sqrt(25 / 3)],
  (x, y) => {
    pair(x, y);
    const d = x.map((v, i) => v - y[i]);
    return [mean(d.map(Math.abs)), Math.sqrt(dot(d, d) / d.length)];
  },
);
add(
  "Isotonic regression",
  "How can a calibration curve be forced to never decrease?",
  "Merge neighboring blocks whenever their means fall out of order. Repeat until ordered, then expand.",
  "Fitted values for inputs already sorted by stimulus. Assumes a nondecreasing response.",
  { response: [2, 5, 3, 1, 8] },
  [2, 3, 3, 3, 8],
  (x) => {
    const blocks = [];
    for (const v of x) {
      blocks.push([v, 1]);
      while (blocks.length > 1) {
        const [a, n] = blocks.at(-2),
          [b, m] = blocks.at(-1);
        if (a / n <= b / m) break;
        blocks.splice(-2, 2, [a + b, n + m]);
      }
    }
    return blocks.flatMap(([s, n]) => Array(n).fill(s / n));
  },
);
