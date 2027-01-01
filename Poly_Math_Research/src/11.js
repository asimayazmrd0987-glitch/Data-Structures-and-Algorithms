section("Logistics and public services");
add(
  "Bus fleet sizing",
  "How many buses maintain the requested departure frequency?",
  "Combine outbound, inbound and terminal minutes. Divide by minutes between departures and round up.",
  "Minimum buses for one repeating route with identical cycles and no disruptions. Terminal time includes both ends.",
  { outbound: 37, inbound: 41, terminal: 12, headway: 8 },
  12,
  (a, b, c, h) => {
    positive(a, b, h);
    nonnegative(c);
    return Math.ceil((a + b + c) / h);
  },
);
add(
  "Passenger waiting time",
  "How long does a randomly arriving passenger wait?",
  "Weight the expected half-gap wait by each gap’s share of total time.",
  "Mean minutes under uniform random arrivals over complete gaps with space on every bus.",
  { gapsMin: [5, 15, 10] },
  35 / 6,
  (x) => {
    positive(...x);
    return dot(x, x) / (2 * sum(x));
  },
);
add(
  "Peak room demand",
  "How many rooms are needed for overlapping bookings?",
  "Create arrival and departure events, sort departures first at ties, then track peak simultaneous occupancy.",
  "Minimum identical rooms. Bookings use [start,end] in a shared timeline. No cleaning time is included.",
  {
    bookings: [
      [1, 4],
      [2, 6],
      [4, 7],
      [5, 8],
    ],
  },
  3,
  (x) => {
    const events = [];
    for (const row of x) {
      series(row);
      check(row.length === 2 && row[0] < row[1]);
      events.push([row[0], 1], [row[1], -1]);
    }
    events.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    let n = 0,
      peak = 0;
    for (const [, delta] of events) peak = Math.max(peak, (n += delta));
    return peak;
  },
);
add(
  "Parcel bin packing",
  "How can parcels be grouped into capacity-limited boxes?",
  "Place the largest remaining parcel into the first box with enough free capacity. Open another box if necessary.",
  "Total weight per box. First-fit decreasing is a heuristic and ignores physical dimensions.",
  { weightsKg: [6, 4, 5, 3, 2], limitKg: 10 },
  [10, 10],
  (x, k) => {
    positive(k, ...x);
    budget(x.length, x.length);
    check(Math.max(...x) <= k, "A parcel exceeds the limit.");
    const loads = [];
    for (const v of sorted(x).reverse()) {
      const i = loads.findIndex((s) => s + v <= k);
      if (i < 0) loads.push(v);
      else loads[i] += v;
    }
    return loads;
  },
);
add(
  "Stock replenishment",
  "How much stock restores coverage until the next supply cycle?",
  "Add expected demand during the lead time and review interval to the reserve. Deduct available and incoming units.",
  "Whole units to order. Assumes steady demand and reliable incoming deliveries.",
  {
    daily: 12,
    leadDays: 3,
    reviewDays: 4,
    reserve: 10,
    onHand: 30,
    incoming: 20,
  },
  44,
  (d, l, r, b, h, i) => {
    nonnegative(d, l, r, b, h, i);
    return Math.max(0, Math.ceil(d * (l + r) + b - h - i));
  },
);
add(
  "Expiry priority",
  "Which stock batches should fill an order first?",
  "Skip expired batches. Sort the rest by remaining shelf life and draw from the earliest expiry first.",
  "Units drawn per batch in original order. Zero days means usable today. A short total signals unmet demand.",
  { units: [8, 4, 10], daysLeft: [5, -1, 2], order: 12 },
  [2, 0, 10],
  (x, d, k) => {
    pair(x, d);
    nonnegative(...x, k);
    check([...x, k].every(Number.isInteger));
    const out = x.map(() => 0);
    for (const i of range(x.length).sort((a, b) => d[a] - d[b]))
      if (d[i] >= 0) {
        out[i] = Math.min(x[i], k);
        k -= out[i];
      }
    return out;
  },
);
add(
  "Weighted depot location",
  "Where should a collection point sit along a straight road?",
  "Sort stops by distance and accumulate their demand until half the total is reached.",
  "One weighted median in km that minimizes demand-weighted absolute distance. Assumes uniform travel cost per kilometre.",
  { km: [2, 8, 11, 17], loads: [2, 6, 1, 1] },
  8,
  (x, w) => {
    pair(x, w);
    counts(w);
    const half = sum(w) / 2;
    let s = 0;
    for (const i of range(x.length).sort((a, b) => x[a] - x[b]))
      if ((s += w[i]) >= half) return x[i];
  },
);
add(
  "Service coverage",
  "Which neighborhoods are too far from their nearest service point?",
  "Find the shortest travel time in each neighborhood row and flag it if it exceeds the limit.",
  "One flag per neighborhood. 1 means beyond the limit, 0 means covered. Assumes each listed facility is available.",
  {
    minutes: [
      [9, 21],
      [18, 25],
      [16, 15],
    ],
    limit: 15,
  },
  [0, 1, 0],
  (m, k) => {
    nonnegative(k);
    natural(m.length);
    return m.map((row) => {
      pair(row, m[0]);
      nonnegative(...row);
      return Number(Math.min(...row) > k);
    });
  },
);
add(
  "Route fuel demand",
  "How much fuel does a mixed route require?",
  "Divide each segment distance by its own distance per litre and add the fuel amounts.",
  "Total litres. Include idling separately when consumption data exclude it.",
  { segmentKm: [60, 40], kmPerL: [15, 10] },
  8,
  (x, y) => {
    pair(x, y);
    nonnegative(...x);
    positive(...y);
    return sum(x.map((v, i) => v / y[i]));
  },
);
add(
  "Maximum delivery flow",
  "How much can pass through a network of limited routes?",
  "Use breadth-first search to find paths with spare capacity. Send the smallest available amount along each path and add reverse capacity for later corrections.",
  "Maximum units per period. Rows are directed [from,to,whole capacity]. Parallel routes add together. Up to 40 nodes.",
  {
    nodes: 4,
    links: [
      [0, 1, 3],
      [0, 2, 2],
      [1, 2, 1],
      [1, 3, 2],
      [2, 3, 3],
    ],
    source: 0,
    sink: 3,
  },
  5,
  (n, e, s, t) => {
    natural(n, 40);
    graph(n, e, s, true);
    natural(t + 1, n);
    check(s !== t);
    const r = range(n).map(() => Array(n).fill(0));
    for (const [a, b, w] of e) {
      natural(w, 1e8);
      r[a][b] += w;
    }
    let total = 0;
    while (true) {
      const parent = Array(n).fill(-1),
        q = [s];
      parent[s] = s;
      for (const a of q)
        for (let b = 0; b < n; b++)
          if (parent[b] < 0 && r[a][b] > 0) {
            parent[b] = a;
            q.push(b);
          }
      if (parent[t] < 0) return total;
      let flow = Infinity;
      for (let b = t; b !== s; b = parent[b])
        flow = Math.min(flow, r[parent[b]][b]);
      for (let b = t; b !== s; b = parent[b]) {
        r[parent[b]][b] -= flow;
        r[b][parent[b]] += flow;
      }
      total += flow;
    }
  },
);
