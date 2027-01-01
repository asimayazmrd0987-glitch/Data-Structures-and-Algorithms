section("Decisions and scheduling");
add(
  "Interval scheduling",
  "How many non-overlapping classes fit in a room?",
  "Sort by finish time. Accept the next class starting at or after the last finish.",
  "Chosen zero-based indices in time order. Assumes equal value and no setup time.",
  {
    slots: [
      [1, 4],
      [2, 3],
      [3, 5],
      [5, 6],
    ],
  },
  [1, 2, 3],
  (x) => {
    x.forEach((v) => {
      series(v);
      check(v.length === 2 && v[0] < v[1]);
    });
    let end = -Infinity;
    return range(x.length)
      .sort((a, b) => x[a][1] - x[b][1])
      .filter((i) => {
        if (x[i][0] < end) return false;
        end = x[i][1];
        return true;
      });
  },
);
add(
  "Zero-one knapsack",
  "How much research value can fit into a field bag?",
  "Keep the best value for every capacity. Scan capacities downward for each item to prevent reuse.",
  "Maximum additive value. Use positive integer weights and capacity in the same units.",
  { weights: [2, 3, 4], values: [3, 4, 6], capacity: 5 },
  7,
  (w, v, k) => {
    pair(w, v);
    natural(k);
    budget(k, w.length);
    const dp = Array(k + 1).fill(0);
    w.forEach((a, i) => {
      natural(a);
      for (let j = k; j >= a; j--) dp[j] = Math.max(dp[j], dp[j - a] + v[i]);
    });
    return dp[k];
  },
);
add(
  "Minimum packs",
  "How few refill packs exactly meet a target?",
  "Build optimal counts from zero upward. For every size try adding one pack to a smaller reachable target.",
  "Fewest packs or −1 if impossible. Repeated use allowed.",
  { sizes: [1, 3, 4], target: 6 },
  2,
  (x, k) => {
    natural(k);
    budget(x.length, k);
    x.forEach((v) => natural(v));
    const dp = Array(k + 1).fill(Infinity);
    dp[0] = 0;
    for (let i = 1; i <= k; i++)
      for (const v of x) if (i >= v) dp[i] = Math.min(dp[i], 1 + dp[i - v]);
    return isFinite(dp[k]) ? dp[k] : -1;
  },
);
add(
  "Largest remainder allocation",
  "How can indivisible kits follow proportional demand?",
  "Compute exact quotas, allocate whole parts and give remaining units to the largest fractions.",
  "Integer kits per group. Equal remainders favor earlier groups. Weights must express comparable needs.",
  { weights: [5, 3, 2], kits: 7 },
  [4, 2, 1],
  (x, k) => {
    counts(x);
    natural(k);
    const s = sum(x),
      q = x.map((v) => (v * k) / s),
      a = q.map(Math.floor);
    const order = range(x.length).sort((i, j) => q[j] - a[j] - (q[i] - a[i]));
    for (const i of order.slice(0, k - sum(a))) a[i]++;
    return a;
  },
);
add(
  "Single-server queue",
  "How long will each visitor wait?",
  "Start service at the later of arrival or previous finish. Record delay and advance the finish time.",
  "Waiting times in arrival order. One server, no interruptions, times in minutes.",
  { arrival: [0, 1, 4, 9], duration: [3, 4, 1, 2] },
  [0, 2, 3, 0],
  (x, y) => {
    pair(x, y);
    check(Math.min(...x, ...y) >= 0);
    let end = 0;
    return x.map((v, i) => {
      check(!i || v >= x[i - 1]);
      const start = Math.max(v, end);
      end = start + y[i];
      return start - v;
    });
  },
);
add(
  "Load balancing",
  "How can independent tasks be shared across workers?",
  "Sort jobs by decreasing duration. Give each job to the least loaded worker.",
  "Total assigned minutes per worker. This heuristic assumes identical workers and can miss the optimum.",
  { minutes: [8, 7, 6, 5, 4], workers: 2 },
  [17, 13],
  (x, n) => {
    natural(n, 100);
    positive(...x);
    const loads = Array(n).fill(0);
    for (const t of sorted(x).reverse())
      loads[loads.indexOf(Math.min(...loads))] += t;
    return loads;
  },
);
add(
  "Weighted decision matrix",
  "Which option scores highest under stated preferences?",
  "Multiply normalized benefit ratings by their weights and divide by total weight.",
  "Scores in option order. Use the same rating scale with larger always better. Change weights to test sensitivity.",
  {
    weights: [2, 1],
    options: [
      [5, 2],
      [3, 4],
    ],
  },
  [4, 10 / 3],
  (w, x) => {
    counts(w);
    natural(x.length);
    const s = sum(w);
    return x.map((row) => {
      pair(w, row);
      return dot(w, row) / s;
    });
  },
);
add(
  "Pareto frontier",
  "Which choices offer a useful cost-quality tradeoff?",
  "Remove an option when another is no more expensive and no worse in quality, with one strict improvement.",
  "Indices of nondominated options. Equal alternatives remain. Other criteria could change the result.",
  { cost: [2, 4, 5, 6], quality: [2, 5, 4, 7] },
  [0, 1, 3],
  (x, y) => {
    pair(x, y);
    budget(x.length, x.length);
    return range(x.length).filter(
      (i) =>
        !x.some(
          (v, j) => v <= x[i] && y[j] >= y[i] && (v < x[i] || y[j] > y[i]),
        ),
    );
  },
);
add(
  "Learning curve",
  "How might practice change time per task?",
  "Double cumulative experience at a time. Scale unit time by the learning ratio on each doubling using a power law.",
  "Minutes per repetition from a hypothetical constant learning rate. Real people plateau and fatigue.",
  { firstMin: 40, ratio: 0.8, repetitions: [1, 2, 4, 8] },
  [40, 32, 25.6, 20.48],
  (t, r, x) => {
    positive(t, r, ...x);
    check(r <= 1);
    return x.map((n) => t * n ** Math.log2(r));
  },
);
add(
  "Regret minimization",
  "Which plan limits the worst missed opportunity?",
  "Find the best payoff in each scenario. Subtract each plan’s payoff, then retain its largest gap.",
  "Worst regret per plan. Prefer smaller values. Rows are plans and columns are shared scenarios with higher payoffs preferred.",
  {
    payoffs: [
      [8, 2],
      [6, 6],
      [1, 9],
    ],
  },
  [7, 3, 7],
  (x) => {
    natural(x.length);
    x.forEach((row) => pair(x[0], row));
    const best = x[0].map((_, j) => Math.max(...x.map((row) => row[j])));
    return x.map((row) => Math.max(...row.map((v, j) => best[j] - v)));
  },
);
