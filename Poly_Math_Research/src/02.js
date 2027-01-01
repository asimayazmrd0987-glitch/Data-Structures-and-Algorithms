section("Physics and motion");
add(
  "Projectile path",
  "How high is a thrown ball at each time?",
  "Split velocity into horizontal and vertical components. Advance by equal time steps and subtract half of g·t² from height.",
  "Rows [horizontal m, vertical m] from launch through landing at equal height. No air drag.",
  { speedMps: 10, angleDeg: 45, g: 10, intervals: 2 },
  [
    [0, 0],
    [5, 2.5],
    [10, 0],
  ],
  (s, a, g, n) => {
    natural(n);
    positive(s, g);
    check(a > 0 && a <= 90);
    const r = (a * Math.PI) / 180,
      u = s * Math.sin(r);
    return range(n + 1).map((i) => {
      const t = (2 * u * i) / (g * n);
      return [s * Math.cos(r) * t, Math.max(0, t * (u - (g * t) / 2))];
    });
  },
);
add(
  "Symplectic spring",
  "How does a suspended mass oscillate about equilibrium?",
  "Update velocity from the spring force. Use the new velocity to advance displacement.",
  "Displacement in metres after each step. Undamped model. Keep h√(k/m) below 2, preferably much smaller.",
  { massKg: 1, kNm: 1, initialM: 1, stepS: 0.5, steps: 3 },
  [0.75, 0.3125, -0.203125],
  (m, k, x, h, n) => {
    natural(n);
    positive(m, k, h);
    check(h * Math.sqrt(k / m) < 2);
    let v = 0;
    return range(n).map(() => {
      v -= (h * k * x) / m;
      return (x += h * v);
    });
  },
);
add(
  "Heat diffusion",
  "How does a hot spot spread along a rod?",
  "Hold both ends fixed. At each tick move each interior temperature toward its two neighbors using only the previous row.",
  "Final temperatures. The dimensionless ratio diffusivity·Δt/Δx² must be between 0 and 0.5.",
  { temperatures: [0, 0, 100, 0, 0], ratio: 0.25, steps: 2 },
  [0, 25, 37.5, 25, 0],
  (x, r, n) => {
    natural(n);
    budget(n, x.length);
    check(x.length >= 3 && r >= 0 && r <= 0.5);
    for (let j = 0; j < n; j++)
      x = x.map((v, i) =>
        i === 0 || i === x.length - 1
          ? v
          : v + r * (x[i - 1] + x[i + 1] - 2 * v),
      );
    return x;
  },
);
add(
  "Newton cooling",
  "When will a warm drink reach a chosen temperature?",
  "Divide the target excess above ambient by the initial excess. Take the negative natural logarithm and divide by the cooling rate.",
  "Minutes under constant ambient conditions and a fitted positive rate.",
  { startC: 80, roomC: 20, targetC: 35, ratePerMin: 0.1 },
  13.8629436112,
  (s, a, t, k) => {
    positive(k);
    check(s >= t && t > a);
    return -Math.log((t - a) / (s - a)) / k;
  },
);
add(
  "Elastic collision",
  "How do two carts exchange velocity?",
  "Find the mass-weighted centre velocity. Reflect each incoming velocity about it.",
  "Two signed velocities in m/s. Assumes a one-dimensional elastic impact.",
  { mass1: 2, mass2: 1, v1: 3, v2: 0 },
  [1, 4],
  (a, b, u, v) => {
    positive(a, b);
    const c = (a * u + b * v) / (a + b);
    return [2 * c - u, 2 * c - v];
  },
);
add(
  "Parallel resistance",
  "What is the equivalent resistance of several paths?",
  "Convert each resistance to conductance. Sum conductances and invert.",
  "Ohms for positive ideal resistors wired in parallel.",
  { ohms: [6, 3, 2] },
  1,
  (x) => {
    positive(...x);
    return 1 / sum(x.map((v) => 1 / v));
  },
);
add(
  "RC charging",
  "How does a capacitor approach the supply voltage?",
  "Form the time constant R·C. Evaluate supply·(1 − exp(−t/RC)) at each time.",
  "Volts across an initially empty ideal capacitor.",
  { volts: 5, ohms: 1000, farads: 0.001, timesS: [0, 1, 2] },
  [0, 3.160602794, 4.323323584],
  (v, r, c, t) => {
    positive(r, c);
    check(Math.min(...t) >= 0);
    return t.map((x) => -v * Math.expm1(-x / (r * c)));
  },
);
add(
  "Refraction",
  "Which way does a ray bend at a boundary?",
  "Multiply the sine of the incident angle by the ratio of refractive indices. Invert the sine if a transmitted ray exists.",
  "Degrees from the normal. An error flags total internal reflection.",
  { fromIndex: 1, toIndex: 1.5, degrees: 30 },
  19.471220634,
  (a, b, d) => {
    positive(a, b);
    check(d >= 0 && d <= 90);
    const s = (a * Math.sin((d * Math.PI) / 180)) / b;
    check(s <= 1, "Total internal reflection. No transmitted ray.");
    return (Math.asin(s) * 180) / Math.PI;
  },
);
add(
  "Damped pendulum",
  "How does a pendulum slow down?",
  "Compute angular acceleration from gravity and drag. Advance angular speed before angle.",
  "Angles in radians after each tick. Small time steps reduce numerical error.",
  {
    lengthM: 1,
    angleRad: 1.5707963267948966,
    drag: 0.2,
    g: 10,
    stepS: 0.1,
    steps: 1,
  },
  [1.47079632679],
  (l, a, b, g, h, n) => {
    positive(l, g, h);
    natural(n);
    check(b >= 0 && b * h < 1 && h * Math.sqrt(g / l) < 1);
    let w = 0;
    return range(n).map(() => {
      w -= h * ((g * Math.sin(a)) / l + b * w);
      return (a += h * w);
    });
  },
);
add(
  "Wave superposition",
  "Where do overlapping wave recordings cancel?",
  "Align two equally spaced recordings sample by sample. Add signed amplitudes.",
  "Combined amplitude for a linear medium with synchronized recordings.",
  { first: [1, 0, -1, 0], second: [-1, 1, 1, 0] },
  [0, 1, 0, 0],
  (x, y) => {
    pair(x, y);
    return x.map((v, i) => v + y[i]);
  },
);
