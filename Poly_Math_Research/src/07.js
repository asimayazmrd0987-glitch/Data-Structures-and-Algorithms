section("Networks and routes");
// Directed edge lists use zero-based nodes. Costs are optional for unweighted methods.
function graph(n, edges, start = 0, weighted = false) {
  natural(n, 300);
  natural(start + 1, n);
  const g = range(n).map(() => []);
  for (const e of edges) {
    series(e);
    check(
      e.length === (weighted ? 3 : 2),
      "Use one row per edge as in the example.",
    );
    const [a, b, w] = e;
    natural(a + 1, n);
    natural(b + 1, n);
    g[a].push([b, w]);
  }
  return g;
}
add(
  "Breadth-first distances",
  "How many direct links separate each station from the origin?",
  "Queue the origin. Visit unmarked outgoing neighbors one layer at a time.",
  "Hop counts in node order, −1 for unreachable. Edges are directed pairs.",
  {
    nodes: 5,
    edges: [
      [0, 1],
      [0, 2],
      [1, 3],
      [2, 3],
    ],
    start: 0,
  },
  [0, 1, 1, 2, -1],
  (n, e, s) => {
    const g = graph(n, e, s),
      q = [s],
      d = Array(n).fill(-1);
    d[s] = 0;
    for (const a of q)
      for (const [b] of g[a])
        if (d[b] < 0) {
          d[b] = d[a] + 1;
          q.push(b);
        }
    return d;
  },
);
add(
  "Dijkstra routing",
  "What is the fastest route to each station?",
  "Settle the closest unvisited node. Relax all outgoing travel times and repeat.",
  "Minimum costs, −1 if unreachable. Use directed [from,to,nonnegative cost] rows.",
  {
    nodes: 4,
    edges: [
      [0, 1, 8],
      [0, 2, 2],
      [2, 1, 1],
      [1, 3, 4],
    ],
    start: 0,
  },
  [0, 3, 2, 7],
  (n, e, s) => {
    const g = graph(n, e, s, true),
      d = Array(n).fill(Infinity),
      seen = new Set();
    d[s] = 0;
    check(e.every((row) => row[2] >= 0));
    for (let k = 0; k < n; k++) {
      let a = -1;
      for (let i = 0; i < n; i++)
        if (!seen.has(i) && (a < 0 || d[i] < d[a])) a = i;
      seen.add(a);
      for (const [b, w] of g[a]) d[b] = Math.min(d[b], d[a] + w);
    }
    return d.map((v) => (isFinite(v) ? v : -1));
  },
);
add(
  "Kruskal spanning tree",
  "How cheaply can all sites be connected?",
  "Sort undirected links by cost. Join different components, skipping links that create cycles.",
  "Total minimum connection cost. Use [site,site,cost] rows for a connected network.",
  {
    nodes: 4,
    edges: [
      [0, 1, 4],
      [1, 2, 1],
      [0, 2, 2],
      [2, 3, 5],
    ],
  },
  8,
  (n, e) => {
    graph(n, e, 0, true);
    const p = range(n);
    function root(i) {
      while (p[i] !== i) i = p[i];
      return i;
    }
    let total = 0,
      links = 0;
    for (const [a, b, w] of [...e].sort((x, y) => x[2] - y[2])) {
      const u = root(a),
        v = root(b);
      if (u !== v) {
        p[u] = v;
        total += w;
        links++;
      }
    }
    check(links === n - 1, "Disconnected network.");
    return total;
  },
);
add(
  "Topological order",
  "In which order can prerequisite tasks be done?",
  "Queue tasks with no prerequisites. Remove each finished task and release newly available ones.",
  "One valid order for [prerequisite,task] pairs. Cycles prevent completion.",
  {
    nodes: 4,
    edges: [
      [0, 1],
      [0, 2],
      [1, 3],
      [2, 3],
    ],
  },
  [0, 1, 2, 3],
  (n, e) => {
    const g = graph(n, e),
      d = Array(n).fill(0);
    for (const [, b] of e) d[b]++;
    const q = range(n).filter((i) => !d[i]);
    for (const a of q) for (const [b] of g[a]) if (--d[b] === 0) q.push(b);
    check(q.length === n, "Circular dependency.");
    return q;
  },
);
add(
  "Connected components",
  "Which habitat patches are isolated?",
  "Add both directions for each corridor. Flood each unmarked region using a stack.",
  "Component number for each patch. Connectivity ignores distance and corridor quality.",
  {
    nodes: 6,
    edges: [
      [0, 1],
      [2, 3],
      [3, 4],
    ],
  },
  [0, 0, 1, 1, 1, 2],
  (n, e) => {
    const g = graph(n, e),
      labels = Array(n).fill(-1);
    let id = 0;
    for (const [a, b] of e) g[b].push([a]);
    for (const i of range(n))
      if (labels[i] < 0) {
        const stack = [i];
        labels[i] = id;
        while (stack.length)
          for (const [b] of g[stack.pop()])
            if (labels[b] < 0) {
              labels[b] = id;
              stack.push(b);
            }
        id++;
      }
    return labels;
  },
);
add(
  "Bipartite test",
  "Can conflicting sessions fit into two time slots?",
  "Give each session the opposite color of its neighbors. Detect contradictory assignments.",
  "1 means possible, 0 impossible. Each undirected pair represents one conflict.",
  {
    nodes: 3,
    edges: [
      [0, 1],
      [1, 2],
      [2, 0],
    ],
  },
  0,
  (n, e) => {
    const g = graph(n, e),
      colors = Array(n).fill(0);
    for (const [a, b] of e) g[b].push([a]);
    for (const i of range(n))
      if (!colors[i]) {
        const q = [i];
        colors[i] = 1;
        for (const a of q)
          for (const [b] of g[a]) {
            if (colors[b] === colors[a]) return 0;
            if (!colors[b]) {
              colors[b] = -colors[a];
              q.push(b);
            }
          }
      }
    return 1;
  },
);
add(
  "Floyd-Warshall",
  "How quickly can any pair of stations connect?",
  "Initialize direct travel times. Try every station as an intermediate stop for every pair.",
  "Matrix of minimum directed costs. Use nonnegative [from,to,cost] rows. −1 marks unreachable.",
  {
    nodes: 3,
    edges: [
      [0, 1, 2],
      [1, 2, 3],
      [0, 2, 8],
    ],
  },
  [
    [0, 2, 5],
    [-1, 0, 3],
    [-1, -1, 0],
  ],
  (n, e) => {
    natural(n, 80);
    graph(n, e, 0, true);
    const r = range(n),
      d = r.map((i) => r.map((j) => (i === j ? 0 : Infinity)));
    for (const [a, b, w] of e) {
      check(w >= 0);
      d[a][b] = Math.min(d[a][b], w);
    }
    for (const k of r)
      for (const i of r)
        for (const j of r) d[i][j] = Math.min(d[i][j], d[i][k] + d[k][j]);
    return d.map((row) => row.map((v) => (isFinite(v) ? v : -1)));
  },
);
add(
  "PageRank",
  "Which pages receive attention through incoming links?",
  "Start uniformly, pass a fraction along links and spread remaining mass uniformly. Distribute dangling mass to all pages.",
  "Approximate node shares after fixed rounds. Scores depend on the link model.",
  {
    nodes: 3,
    edges: [
      [0, 1],
      [1, 0],
      [2, 1],
    ],
    damping: 0.8,
    rounds: 1,
  },
  [1 / 3, 0.6, 1 / 15],
  (n, e, d, t) => {
    const g = graph(n, e);
    natural(t, 500);
    budget(t, n + e.length);
    check(d >= 0 && d < 1);
    let p = Array(n).fill(1 / n);
    for (let k = 0; k < t; k++) {
      const q = Array(n).fill((1 - d) / n);
      let sink = 0;
      g.forEach((adj, a) => {
        if (!adj.length) sink += p[a];
        for (const [b] of adj) q[b] += (d * p[a]) / adj.length;
      });
      p = q.map((v) => v + (d * sink) / n);
    }
    return p;
  },
);
add(
  "Great-circle distance",
  "How far apart are two observation sites?",
  "Convert degrees to radians and apply the haversine formula. Multiply central angle by mean Earth radius.",
  "Approximate kilometres on a sphere. Coordinates are [latitude,longitude], not road distances.",
  { first: [0, 0], second: [0, 90] },
  10007.54339801,
  (x, y) => {
    for (const p of [x, y])
      check(p.length === 2 && Math.abs(p[0]) <= 90 && Math.abs(p[1]) <= 180);
    const [a, b, c, d] = [...x, ...y].map((v) => (v * Math.PI) / 180);
    const h =
      Math.sin((a - c) / 2) ** 2 +
      Math.cos(a) * Math.cos(c) * Math.sin((b - d) / 2) ** 2;
    return 12742 * Math.asin(Math.sqrt(Math.min(1, h)));
  },
);
add(
  "Nearest neighbor tour",
  "What is a quick route to inspect every monitoring site?",
  "Start at site zero. Repeatedly visit the closest unused coordinate, then return home.",
  "Sequence of indices for planar [x,y] points. Greedy tours can miss a shorter route.",
  {
    sites: [
      [0, 0],
      [3, 0],
      [1, 0],
      [3, 2],
    ],
  },
  [0, 2, 1, 3, 0],
  (p) => {
    natural(p.length, 500);
    p.forEach((v) => {
      series(v);
      check(v.length === 2);
    });
    const left = new Set(range(p.length).slice(1)),
      path = [0];
    while (left.size) {
      const [x, y] = p[path.at(-1)];
      const dist = (i) => Math.hypot(x - p[i][0], y - p[i][1]);
      const next = [...left].reduce((a, b) => (dist(a) <= dist(b) ? a : b));
      left.delete(next);
      path.push(next);
    }
    return [...path, 0];
  },
);
