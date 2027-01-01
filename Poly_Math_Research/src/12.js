section("Software operations and reliability");
add(
  "Error budget",
  "How many failed requests remain within a service target?",
  "Compute the maximum whole failures allowed at the target success percentage and subtract observed failures.",
  "Remaining failed requests for a fixed total. A negative value means the budget is exceeded. Enter the target as a percent with up to four decimals.",
  { requests: 100000, failures: 43, targetPercent: 99.9 },
  57,
  (n, f, p) => {
    natural(n, 1e9);
    check(
      Number.isInteger(f) &&
        f >= 0 &&
        f <= n &&
        p >= 0 &&
        p <= 100 &&
        Math.abs(p * 10000 - Math.round(p * 10000)) < 1e-7,
    );
    return Math.floor((n * (1000000 - Math.round(p * 10000))) / 1000000) - f;
  },
);
add(
  "Outage overlap",
  "How much downtime occurred across overlapping incident reports?",
  "Sort incident intervals by start and count only time extending beyond the latest covered endpoint.",
  "Total minutes in the union of [start,end] intervals for the same service. Use a common time origin.",
  {
    incidents: [
      [0, 10],
      [4, 12],
      [20, 25],
    ],
  },
  17,
  (x) => {
    for (const row of x) {
      series(row);
      check(row.length === 2 && row[0] <= row[1]);
    }
    let end = -Infinity,
      total = 0;
    for (const [a, b] of [...x].sort((a, b) => a[0] - b[0])) {
      total += Math.max(0, b - Math.max(a, end));
      end = Math.max(end, b);
    }
    return total;
  },
);
add(
  "Replica sizing",
  "How many application instances can handle the observed CPU load?",
  "Divide average observed CPU utilization by the target. Multiply by current replicas, round up, then clamp to deployment limits.",
  "Suggested replicas under proportional scaling and equal CPU requests. Real autoscalers also handle missing metrics, tolerance and stabilization.",
  { cpuPercent: [80, 90, 70], targetPercent: 60, minimum: 2, maximum: 10 },
  4,
  (x, t, l, h) => {
    nonnegative(...x);
    positive(t);
    natural(h);
    natural(l, h);
    return Math.min(h, Math.max(l, Math.ceil(sum(x) / t)));
  },
);
add(
  "Backlog drain time",
  "When will the queued jobs be processed?",
  "Subtract arriving jobs per minute from combined worker throughput. Divide the initial queue by that surplus.",
  "Minutes to clear a steady fluid queue. No finite clearance time exists when arrivals match or exceed processing with a backlog.",
  { queued: 900, workers: 4, eachPerMin: 20, arrivalsPerMin: 50 },
  30,
  (q, n, r, a) => {
    natural(n);
    nonnegative(q, r, a);
    if (!q) return 0;
    check(n * r > a, "The queue cannot drain at this rate.");
    return q / (n * r - a);
  },
);
add(
  "Retry backoff",
  "When would successive retries happen?",
  "Double the wait after each failed attempt up to a cap and accumulate elapsed time.",
  "Seconds since the first failure, excluding request durations. Real deployments can randomize delays to spread retries.",
  { baseSeconds: 1, capSeconds: 5, retries: 5 },
  [1, 3, 7, 12, 17],
  (d, m, n) => {
    positive(d, m);
    natural(n);
    let t = 0;
    return range(n).map(() => {
      t += Math.min(d, m);
      d = Math.min(2 * d, m);
      return t;
    });
  },
);
add(
  "LRU cache simulation",
  "Which file requests hit a memory cache?",
  "Refresh a requested key by moving it to the newest position. Evict the oldest key whenever capacity is exceeded.",
  "1 for a hit and 0 for a miss in request order. Each numeric key occupies one slot in an initially empty cache.",
  { requests: [1, 2, 1, 3, 2, 3], slots: 2 },
  [0, 0, 1, 0, 0, 1],
  (x, n) => {
    natural(n);
    const keys = new Set();
    return x.map((v) => {
      const hit = keys.delete(v);
      keys.add(v);
      if (keys.size > n) keys.delete(keys.values().next().value);
      return Number(hit);
    });
  },
);
add(
  "Token bucket",
  "Which requests fit the permitted burst and sustained rate?",
  "Refill tokens between arrivals up to capacity. Admit each request only if one token is available, then spend it.",
  "1 means admitted and 0 means delayed or rejected. The bucket starts full. Use sorted nonnegative arrival times.",
  { arrivalSeconds: [0, 0, 0, 0.5, 1, 2], burst: 2, perSecond: 1 },
  [1, 1, 0, 0, 1, 1],
  (x, k, r) => {
    natural(k);
    nonnegative(r);
    let t = 0,
      tokens = k;
    return x.map((v) => {
      check(v >= t, "Sort arrival times first.");
      tokens = Math.min(k, tokens + (v - t) * r);
      t = v;
      if (tokens < 1) return 0;
      tokens--;
      return 1;
    });
  },
);
add(
  "Storage runway",
  "How many full days fit before disk usage exceeds a chosen limit?",
  "Compute remaining capacity below the limit and divide by median daily growth. Round down.",
  "Whole days at the median positive trend. Growth samples may include cleanup days. Recheck after a change in workload.",
  {
    totalGB: 500,
    usedGB: 360,
    limitPercent: 90,
    dailyDeltaGB: [3, 4, 25, 5, 4],
  },
  22,
  (c, u, l, x) => {
    positive(c);
    nonnegative(u, l);
    check(l <= 100 && u <= c);
    const available = (c * l) / 100 - u;
    if (available <= 0) return 0;
    const rate = median(x);
    check(rate > 0, "No positive median growth to project.");
    return Math.floor(available / rate);
  },
);
add(
  "Latency threshold compliance",
  "What share of requests meets a response-time limit?",
  "Sum counts of requests at or below the threshold across all windows and divide by all requests.",
  "Percentage meeting the limit. Windows carry weight proportional to request volume. Count only comparable requests.",
  { withinLimit: [90, 9], totals: [100, 20] },
  82.5,
  (x, y) => {
    pair(x, y);
    counts(y);
    check(
      x.every(
        (v, i) =>
          v >= 0 && v <= y[i] && Number.isInteger(v) && Number.isInteger(y[i]),
      ),
    );
    return (100 * sum(x)) / sum(y);
  },
);
add(
  "Build critical path",
  "How fast can a CI pipeline finish with enough parallel workers?",
  "Process dependencies in topological order. Each stage waits for its latest prerequisite to finish, then adds its own duration.",
  "Earliest finish minute per stage. The maximum is total time with unlimited workers. Dependency pairs are [before,after].",
  {
    minutes: [2, 5, 3, 4],
    dependencies: [
      [0, 1],
      [0, 2],
      [1, 3],
      [2, 3],
    ],
  },
  [2, 7, 5, 11],
  (x, e) => {
    nonnegative(...x);
    const n = x.length,
      g = graph(n, e),
      d = Array(n).fill(0),
      f = [...x];
    for (const [, j] of e) d[j]++;
    const q = range(n).filter((i) => d[i] === 0);
    for (const i of q)
      for (const [j] of g[i]) {
        f[j] = Math.max(f[j], f[i] + x[j]);
        if (--d[j] === 0) q.push(j);
      }
    check(q.length === n, "A circular dependency blocks the build.");
    return f;
  },
);
