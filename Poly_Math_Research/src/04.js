section("Environment and energy");
add(
  "Rain capture",
  "How much rainfall can a rooftop collect?",
  "Multiply each rainfall depth by roof area and collection efficiency.",
  "Litres per event before overflow. One millimetre over one square metre equals one litre.",
  { rainMM: [2, 5, 0], roofM2: 50, efficiency: 0.8 },
  [80, 200, 0],
  (x, a, e) => {
    positive(a);
    check(e <= 1 && Math.min(e, ...x) >= 0);
    return x.map((v) => v * a * e);
  },
);
add(
  "Reservoir balance",
  "When does stored water run short?",
  "Add inflow, spill above capacity, then meet demand from the remaining supply.",
  "Each row gives [stored,spill,unmet] in litres. Timing within a period matters.",
  { capacity: 100, start: 50, inflow: [80, 0, 10], demand: [20, 90, 5] },
  [
    [80, 30, 0],
    [0, 0, 10],
    [5, 0, 0],
  ],
  (k, s, x, y) => {
    pair(x, y);
    check(Math.min(k, s, ...x, ...y) >= 0 && s <= k);
    return x.map((v, i) => {
      const spill = Math.max(0, s + v - k),
        balance = Math.min(k, s + v) - y[i];
      s = Math.max(0, balance);
      return [s, spill, Math.max(0, -balance)];
    });
  },
);
add(
  "Soil moisture bucket",
  "How much rain stays in the root zone?",
  "Subtract potential water loss from rainfall plus stored moisture. Clamp to zero and soil capacity.",
  "Stored depth in mm after each day. Ignores groundwater exchange.",
  { capacityMM: 60, startMM: 30, rainMM: [0, 50, 0], lossMM: [5, 4, 8] },
  [25, 60, 52],
  (k, s, x, y) => {
    pair(x, y);
    check(Math.min(k, s, ...x, ...y) >= 0 && s <= k);
    return x.map((v, i) => (s = Math.min(k, Math.max(0, s + v - y[i]))));
  },
);
add(
  "Growing degree days",
  "How much warmth has accumulated this season?",
  "Average daily high and low. Subtract the base and accumulate only positive differences.",
  "Cumulative °C-days. The base depends on the plant and this model has no upper cutoff.",
  { lowC: [6, 10, 12], highC: [12, 20, 24], baseC: 10 },
  [0, 5, 13],
  (x, y, b) => {
    pair(x, y);
    let s = 0;
    return x.map((v, i) => {
      check(v <= y[i]);
      return (s += Math.max(0, (v + y[i]) / 2 - b));
    });
  },
);
add(
  "Solar yield",
  "How much energy could a rooftop array generate?",
  "Multiply rated power by equivalent full-sun hours and retained fraction.",
  "Daily kWh estimates. Does not simulate shading or inverter clipping.",
  { ratedKW: 3, sunHours: [4, 5, 2], retained: 0.8 },
  [9.6, 12, 4.8],
  (p, x, r) => {
    positive(p);
    check(Math.min(r, ...x) >= 0 && r <= 1 && Math.max(...x) <= 24);
    return x.map((h) => p * h * r);
  },
);
add(
  "Wind power",
  "Why do gusts matter for wind energy?",
  "Compute half the air density times swept area times speed cubed times conversion coefficient.",
  "Watts at each speed in a simplified below-rated regime. Real turbines have cutoffs.",
  { density: 1.2, areaM2: 10, speedsMps: [2, 4, 8], coefficient: 0.4 },
  [19.2, 153.6, 1228.8],
  (d, a, x, c) => {
    positive(d, a);
    check(Math.min(c, ...x) >= 0 && c <= 16 / 27);
    return x.map((v) => 0.5 * d * a * c * v ** 3);
  },
);
add(
  "Battery dispatch",
  "When does a solar home draw from the grid?",
  "Charge with surplus up to capacity. Cover deficits from storage before importing.",
  "Hourly [stored,import,export] in kWh. Assumes lossless storage with no power limit.",
  { capacity: 5, initial: 1, solar: [7, 0, 0], load: [1, 2, 4] },
  [
    [5, 0, 2],
    [3, 0, 0],
    [0, 1, 0],
  ],
  (k, s, x, y) => {
    pair(x, y);
    check(Math.min(k, s, ...x, ...y) >= 0 && s <= k);
    return x.map((v, i) => {
      const b = s + v - y[i];
      s = Math.min(k, Math.max(0, b));
      return [s, Math.max(0, -b), Math.max(0, b - k)];
    });
  },
);
add(
  "Weighted rainfall",
  "How much rain fell across an unevenly monitored valley?",
  "Multiply gauge depths by representative areas. Divide their sum by total area.",
  "Mean rainfall in mm. Assign disjoint coverage areas to avoid counting a region twice.",
  { depthMM: [5, 15, 20], areaKM2: [2, 1, 1] },
  11.25,
  (x, y) => {
    pair(x, y);
    counts(y);
    check(Math.min(...x) >= 0);
    return dot(x, y) / sum(y);
  },
);
add(
  "Degree-hour heat loss",
  "How much energy escapes through a wall?",
  "Multiply each positive indoor-outdoor difference by wall conductance and sum hourly readings.",
  "kWh of heat loss. No solar gains or thermal storage.",
  { insideC: 20, outsideC: [5, 10, 25], wattsPerK: 80 },
  2,
  (t, x, g) => {
    positive(g);
    return (g * sum(x.map((v) => Math.max(0, t - v)))) / 1000;
  },
);
add(
  "Stream discharge",
  "How much water crosses a river transect?",
  "Split the cross section into strips. Add width × average depth × mean velocity for each strip.",
  "Cubic metres per second. Signed velocities allow backflow.",
  { widthM: [2, 3], depthM: [1, 2], speedMps: [0.5, 1] },
  7,
  (w, d, v) => {
    pair(w, d);
    pair(w, v);
    positive(...w);
    check(Math.min(...d) >= 0);
    return sum(w.map((z, i) => z * d[i] * v[i]));
  },
);
