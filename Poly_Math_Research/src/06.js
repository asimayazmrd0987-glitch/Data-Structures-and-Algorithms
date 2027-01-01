section("Signals and patterns");
add(
  "Moving average",
  "How can daily noise be smoothed?",
  "Add each new value to a running total and remove the value leaving the window.",
  "Trailing means for complete windows. Wider windows respond later.",
  { data: [1, 3, 5, 3, 1], width: 3 },
  [3, 11 / 3, 3],
  (x, w) => {
    natural(w, x.length);
    let s = 0;
    return x.map((v, i) => (s += v - (i >= w ? x[i - w] : 0)) / w).slice(w - 1);
  },
);
add(
  "Median filter",
  "Can an isolated spike be removed without blurring every edge?",
  "Slide an odd window over the data. Replace each centre with its local median.",
  "Filtered interior samples only. Narrow real peaks can disappear too.",
  { data: [2, 2, 90, 3, 3], width: 3 },
  [2, 3, 3],
  (x, w) => {
    natural(w, x.length);
    check(w % 2 === 1);
    budget(w, x.length);
    return range(x.length - w + 1).map((i) => median(x.slice(i, i + w)));
  },
);
add(
  "Exponential smoothing",
  "How can a forecast emphasize recent demand?",
  "Initialize at the first sample. Move the estimate a fraction alpha toward each new reading.",
  "Smoothed levels. The last level gives a simple next-period forecast without trend.",
  { data: [10, 14, 12, 8], alpha: 0.5 },
  [10, 12, 12, 10],
  (x, a) => {
    check(a >= 0 && a <= 1);
    let m = x[0];
    return x.map((v) => (m += a * (v - m)));
  },
);
add(
  "Discrete convolution",
  "How does a short echo change a recording?",
  "Scale and shift the impulse response for each sample. Sum the overlapping contributions.",
  "Full linear convolution including the tail. Assumes a time-invariant response.",
  { signal: [1, 2, 1], kernel: [1, 0.5] },
  [1, 2.5, 2, 0.5],
  (x, k) => {
    budget(x.length, k.length);
    const y = Array(x.length + k.length - 1).fill(0);
    x.forEach((v, i) => k.forEach((a, j) => (y[i + j] += a * v)));
    return y;
  },
);
add(
  "Fourier magnitudes",
  "Which frequencies repeat in a signal?",
  "Project samples onto sine and cosine at each nonnegative frequency bin. Divide vector lengths by sample count.",
  "Bins k = 0 through floor(n/2), frequency k·sampleRate/n. Two-sided normalization, no doubling.",
  { samples: [1, 0, -1, 0] },
  [0, 0.5, 0],
  (x) => {
    const n = x.length;
    budget(n, n);
    return range(Math.floor(n / 2) + 1).map((k) => {
      const a = range(n).map((i) => (2 * Math.PI * k * i) / n);
      return Math.hypot(dot(x, a.map(Math.cos)), dot(x, a.map(Math.sin))) / n;
    });
  },
);
add(
  "Autocorrelation",
  "Does the same pattern return after a delay?",
  "Centre the sequence. Compare overlapping lagged copies and divide by total squared deviation.",
  "Normalized biased autocorrelation starting at lag zero. Constant series are undefined.",
  { data: [1, -1, 1, -1], maxLag: 2 },
  [1, -0.75, 0.5],
  (x, k) => {
    natural(k, x.length - 1);
    budget(k, x.length);
    const a = centered(x),
      s = dot(a, a);
    return range(k + 1).map((j) => dot(a.slice(j), a) / s);
  },
);
add(
  "Peak detection",
  "Where are distinct high points in a recording?",
  "Scan interior readings. Keep samples strictly above both neighbors and at least the threshold.",
  "Zero-based sample indices. Flat peaks and endpoints are excluded.",
  { signal: [0, 3, 1, 2, 0, 5, 0], threshold: 3 },
  [1, 5],
  (x, t) =>
    range(x.length).filter(
      (i) => x[i] >= t && x[i] > x[i - 1] && x[i] > x[i + 1],
    ),
);
add(
  "Scalar Kalman filter",
  "How can uncertain readings refine a drifting estimate?",
  "Add process variance, compute gain from relative uncertainty and correct the predicted value. Shrink variance after correction.",
  "Filtered estimates for a random walk with independent noise. Variances set how strongly observations count.",
  { observed: [2, 5], start: 0, variance: 1, process: 0, noise: 1 },
  [1, 7 / 3],
  (x, m, p, q, r) => {
    positive(r);
    check(Math.min(p, q) >= 0);
    return x.map((v) => {
      p += q;
      const k = p / (p + r);
      p *= 1 - k;
      return (m += k * (v - m));
    });
  },
);
add(
  "Dynamic time warping",
  "Do two gestures match despite different speeds?",
  "Fill a cost grid with absolute differences plus the cheapest preceding horizontal, vertical or diagonal path.",
  "Minimum total alignment cost. Longer signals can accumulate larger costs.",
  { first: [1, 2, 3], second: [1, 1, 2, 3] },
  0,
  (x, y) => {
    budget(x.length, y.length);
    let row = [0, ...y.map(() => Infinity)];
    for (const v of x) {
      const next = [Infinity];
      y.forEach((w, i) =>
        next.push(Math.abs(v - w) + Math.min(row[i], row[i + 1], next[i])),
      );
      row = next;
    }
    return row.at(-1);
  },
);
add(
  "Haar decomposition",
  "How can a signal be split into trend and detail?",
  "Pair adjacent values. Take half their sum and half their difference.",
  "Rows [average,detail]. Recover each pair by adding and subtracting detail. Use an even sample count.",
  { data: [2, 4, 8, 6] },
  [
    [3, -1],
    [7, 1],
  ],
  (x) => {
    check(x.length % 2 === 0);
    return range(x.length / 2).map((i) => [
      (x[2 * i] + x[2 * i + 1]) / 2,
      (x[2 * i] - x[2 * i + 1]) / 2,
    ]);
  },
);
