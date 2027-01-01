section("Water, land and field measurements");
function nonnegative(...xs) {
  check(
    xs.every((x) => x >= 0),
    "Use zero or positive values.",
  );
}
function fraction(x) {
  check(x > 0 && x <= 1, "Use a fraction above 0 and at most 1.");
}
add(
  "Irrigation shortfall",
  "How much water must a pump supply after rainfall?",
  "Subtract usable rain from target depth. Multiply the remaining millimetres by area and divide by delivery efficiency.",
  "Litres to pump. Assumes uniform application and a known target, with no carryover between periods.",
  { areaM2: 120, targetMM: 12, usableRainMM: 5, efficiency: 0.8 },
  1050,
  (a, t, r, e) => {
    positive(a);
    nonnegative(t, r);
    fraction(e);
    return (a * Math.max(0, t - r)) / e;
  },
);
add(
  "Pump electricity",
  "What electricity would lift the irrigation water?",
  "Convert litres to cubic metres. Multiply by water density, gravity and lift, then divide by efficiency and joules per kWh.",
  "Electrical kWh. Uses 1000 kg/m³ and 9.81 m/s². Include friction in the effective head.",
  { litres: 1050, headM: 20, efficiency: 0.7 },
  0.08175,
  (v, h, e) => {
    nonnegative(v, h);
    fraction(e);
    return (v * 9.81 * h) / (e * 3600000);
  },
);
add(
  "Field area",
  "How large is an irregular plot from a boundary walk?",
  "Shift coordinates to the first vertex. Sum signed triangle cross-products around the boundary and halve the absolute value.",
  "Square metres. Supply ordered [east,north] points in metres on a simple polygon. Crossing edges invalidate the area.",
  {
    vertices: [
      [0, 0],
      [15, 0],
      [15, 8],
      [0, 8],
    ],
  },
  120,
  (p) => {
    check(p.length >= 3);
    for (const row of p) {
      series(row);
      check(row.length === 2);
    }
    const [a, b] = p[0];
    return (
      Math.abs(
        sum(
          p.map(([x, y], i) => {
            const [u, v] = p[(i + 1) % p.length];
            return (x - a) * (v - b) - (y - b) * (u - a);
          }),
        ),
      ) / 2
    );
  },
);
add(
  "Contour elevation",
  "How high might an unsurveyed point be?",
  "Weight each measured elevation by inverse squared distance. If gauges coincide with the target, average only those readings.",
  "Estimated metres. Close neighbors dominate and sharp terrain breaks can be missed.",
  { distanceM: [10, 20], heightM: [100, 150] },
  110,
  (x, y) => {
    pair(x, y);
    nonnegative(...x);
    const d = Math.min(...x);
    if (!d) return mean(y.filter((_, i) => x[i] === 0));
    const w = x.map((v) => (d / v) ** 2);
    return dot(w, y) / sum(w);
  },
);
add(
  "Harvest moisture correction",
  "How much grain mass remains after drying?",
  "Preserve the mass of dry solids. Divide that mass by the target dry fraction.",
  "Final kg, assuming only water leaves. Both moisture fractions are measured on a wet basis.",
  { harvestKg: 1000, initialWater: 0.25, targetWater: 0.15 },
  882.352941176,
  (m, a, b) => {
    nonnegative(m, b);
    check(b <= a && a < 1);
    return (m * (1 - a)) / (1 - b);
  },
);
add(
  "Stream mixing",
  "What temperature follows the meeting of two streams?",
  "Compute a flow-weighted mean of the two inlet temperatures.",
  "Mixed °C after complete mixing. Assumes equal density and heat capacity with no external heat exchange.",
  { flowA: 3, tempA: 12, flowB: 1, tempB: 20 },
  14,
  (a, t, b, u) => {
    nonnegative(a, b);
    positive(a + b);
    return (a * t + b * u) / (a + b);
  },
);
add(
  "Leak estimation",
  "How much unexplained water use occurred overnight?",
  "Subtract the initial meter reading and documented use from the final reading. Divide the remainder by elapsed time.",
  "Unexplained L/hour. A positive value alone cannot establish a leak. A negative value suggests inconsistent records.",
  { startL: 1000, endL: 1060, knownL: 20, hours: 8 },
  5,
  (a, b, k, h) => {
    nonnegative(a, k);
    check(b >= a);
    positive(h);
    return (b - a - k) / h;
  },
);
add(
  "Irrigation uniformity",
  "How evenly does a sprinkler cover a plot?",
  "Calculate the average deviation from mean catch depth. Subtract its ratio to the mean from one and scale by 100.",
  "Christiansen uniformity percentage for equal-area cups. Very uneven patterns can give negative values.",
  { catchMM: [8, 10, 12, 10] },
  90,
  (x) => {
    counts(x);
    const m = mean(x);
    return 100 * (1 - mean(x.map((v) => Math.abs(v - m))) / m);
  },
);
add(
  "Solar shadow height",
  "How tall is a tree compared with a reference pole?",
  "Use similar triangles. Scale the pole height by the ratio of the two shadow lengths.",
  "Metres. Measure upright objects simultaneously on level ground.",
  { poleM: 2, poleShadowM: 1.5, treeShadowM: 9 },
  12,
  (p, s, t) => {
    positive(p, s, t);
    return (p * t) / s;
  },
);
add(
  "Wildlife transect density",
  "How many sightings occur per square kilometre of surveyed land?",
  "Multiply route length by twice the viewing distance to get strip area. Divide total sightings by total area.",
  "Sightings per km². Assumes nonoverlapping strips, no duplicate sightings and complete detection within each strip.",
  { lengthKm: [2, 3], eachSideM: 50, sightings: [4, 6] },
  20,
  (x, w, y) => {
    pair(x, y);
    positive(w, ...x);
    nonnegative(...y);
    check(y.every(Number.isInteger));
    return (sum(y) * 1000) / (2 * w * sum(x));
  },
);

// Compose the three existing examples so the field worksheet shares their checks.
function fieldPlan(area, target, rain, delivery, head, pump) {
  const compute = (name, data) =>
    run(
      catalog.find((i) => i.name === name),
      data,
    );
  const litres = compute("Irrigation shortfall", {
    areaM2: area,
    targetMM: target,
    usableRainMM: rain,
    efficiency: delivery,
  });
  const energy = compute("Pump electricity", {
    litres,
    headM: head,
    efficiency: pump,
  });
  return [litres, energy];
}
