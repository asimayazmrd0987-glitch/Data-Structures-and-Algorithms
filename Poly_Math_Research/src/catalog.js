"use strict";
// Each record carries an editable experiment and a reference answer.
const catalog = [];
let topic;
function section(name) {
  topic = name;
}
function add(name, question, steps, interpretation, sample, expected, solve) {
  catalog.push({
    topic,
    name,
    question,
    steps,
    interpretation,
    sample,
    expected,
    solve,
  });
}
function check(ok, message = "Check the input range in the method notes.") {
  if (!ok) throw Error(message);
}
function positive(...xs) {
  check(
    xs.every((x) => x > 0),
    "Use positive values.",
  );
}
function natural(n, maximum = 10000) {
  check(
    Number.isInteger(n) && n >= 1 && n <= maximum,
    "Use a whole number from 1 to " + maximum + ".",
  );
}
function series(x) {
  check(
    Array.isArray(x) && x.length && x.every(Number.isFinite),
    "Use a nonempty number list.",
  );
}
function pair(x, y) {
  series(x);
  series(y);
  check(x.length === y.length, "Match the two list lengths.");
}
const sum = (x) => x.reduce((a, b) => a + b, 0);
const mean = (x) => sum(x) / x.length;
const range = (n) => Array.from({ length: n }, (_, i) => i);
const sorted = (x) => [...x].sort((a, b) => a - b);
const dot = (x, y) => sum(x.map((v, i) => v * y[i]));
const budget = (n, m) => check(n * m <= 1e6, "Choose a smaller experiment.");
function run(item, data) {
  function validate(x, depth = 0) {
    if (Array.isArray(x)) {
      check(depth < 2 && x.length <= 10000, "Use short lists or matrices.");
      x.forEach((v) => validate(v, depth + 1));
    } else
      check(
        Number.isFinite(x) && Math.abs(x) <= 1e12,
        "Use finite numbers up to 10¹² in magnitude.",
      );
  }
  const keys = Object.keys(item.sample);
  check(
    data &&
      Object.keys(data).length === keys.length &&
      keys.every((k) => Object.hasOwn(data, k)),
    "Keep the original field names.",
  );
  const args = keys.map((k) => {
    validate(data[k]);
    check(
      Array.isArray(data[k]) === Array.isArray(item.sample[k]),
      "Keep the example's input types.",
    );
    if (
      Array.isArray(data[k]) &&
      !Array.isArray(item.sample[k][0]) &&
      !(k === "recent" && !data[k].length)
    )
      series(data[k]);
    return data[k];
  });
  const result = item.solve(...args);
  check(
    [result].flat(3).every(Number.isFinite),
    "No finite result. Check the units, denominator or step size.",
  );
  return result;
}
