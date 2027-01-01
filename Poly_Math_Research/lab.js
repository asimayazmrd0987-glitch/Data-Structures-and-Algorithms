"use strict";
const el = (id) => document.getElementById(id);
let current;
const topics = [...new Set(catalog.map((i) => i.topic))];
topics.forEach((t) => el("filter").add(new Option(t, t)));
const format = (n) => Number(n.toPrecision(8));
const slug = (item) => item.name.toLowerCase().replace(/[^a-z0-9]+/g, "-");
function menu() {
  const term = el("search").value.toLowerCase(),
    category = el("filter").value;
  el("list").replaceChildren();
  catalog.forEach((item, i) => {
    if (category && item.topic !== category) return;
    if (
      ![item.name, item.question, item.topic, item.steps]
        .join(" ")
        .toLowerCase()
        .includes(term)
    )
      return;
    const b = document.createElement("button"),
      num = document.createElement("span");
    num.textContent = String(i + 1).padStart(2, "0");
    b.append(num, item.name);
    if (item === current) {
      b.className = "active";
      b.setAttribute("aria-current", "true");
    }
    b.onclick = () => {
      location.hash = slug(item);
      if (current === item) loadItem();
    };
    el("list").append(b);
  });
  const found = el("list").childElementCount;
  el("count").textContent = found + " / " + catalog.length + " algorithms";
  if (!found)
    el("list").textContent = "No matches. Try another word or discipline.";
}
function loadItem() {
  current =
    catalog.find((i) => slug(i) === location.hash.slice(1)) ||
    catalog.find((i) => i.name === "Rain capture");
  menu();
  el("topic").textContent = current.topic;
  el("title").textContent = current.name;
  el("question").textContent = current.question;
  el("steps").textContent = current.steps;
  el("units").textContent = current.interpretation;
  el("source").textContent = current.solve.toString();
  el("fields").replaceChildren();
  for (const [key, value] of Object.entries(current.sample)) {
    const label = document.createElement("label"),
      input = document.createElement("input");
    label.textContent = key
      .replace(/([a-z])([A-Z])/g, "$1 $2")
      .replace(/^./, (s) => s.toUpperCase());
    input.value = JSON.stringify(value);
    input.name = key;
    input.maxLength = 30000;
    input.spellcheck = false;
    label.append(input);
    el("fields").append(label);
  }
  el("capacity").value = 150;
  el("need").value = 90;
  el("field").hidden = current.name !== "Field area";
  for (const input of el("field").querySelectorAll("input"))
    input.value = input.defaultValue;
  calculate();
}
function plot(values) {
  const box = el("plot");
  box.replaceChildren();
  if (
    !Array.isArray(values) ||
    values.length < 2 ||
    values.length > 100 ||
    Array.isArray(values[0])
  )
    return;
  if (
    [
      "Nearest neighbor tour",
      "Interval scheduling",
      "Peak detection",
      "Topological order",
      "Pareto frontier",
      "Connected components",
    ].includes(current.name)
  )
    return;
  const max = Math.max(0, ...values),
    min = Math.min(0, ...values);
  if (max === min || !Number.isFinite(max - min)) return;
  const y = (v) => 10 + 128 * ((max - v) / (max - min)),
    w = 320 / values.length;
  const bars = values.map((v, i) => {
    const h = Math.abs(y(v) - y(0));
    return (
      '<rect x="' +
      (i + 0.12) * w +
      '" y="' +
      Math.min(y(v), y(0)) +
      '" width="' +
      w * 0.76 +
      '" height="' +
      h +
      '" rx="2" fill="' +
      (v < 0 ? "#b45031" : "#137865") +
      '"><title>' +
      format(v) +
      "</title></rect>"
    );
  });
  box.innerHTML =
    '<svg viewBox="0 0 320 150" aria-hidden="true"><path stroke="#88a99b" d="M0 ' +
    y(0) +
    'H320"/>' +
    bars.join("") +
    "</svg>";
}
function water(inflow) {
  const capacity = el("capacity").valueAsNumber,
    need = el("need").valueAsNumber;
  const rows = run(
    catalog.find((i) => i.name === "Reservoir balance"),
    { capacity, start: 50, inflow, demand: inflow.map(() => need) },
  );
  el("ledger").innerHTML =
    "<table><tr><th>Event</th><th>In (L)</th><th>Stored (L)</th><th>Spill (L)</th><th>Unmet (L)</th></tr>" +
    rows
      .map(
        (r, i) =>
          "<tr>" +
          [i + 1, inflow[i], ...r]
            .map((v) => "<td>" + format(v) + "</td>")
            .join("") +
          "</tr>",
      )
      .join("") +
    "</table>";
}
function calculate() {
  el("plan").textContent = "";
  el("error").textContent =
    el("answer").textContent =
    el("ledger").textContent =
      "";
  el("plot").replaceChildren();
  el("water").hidden = current.name !== "Rain capture";
  try {
    const data = {};
    for (const input of el("fields").querySelectorAll("input")) {
      try {
        data[input.name] = JSON.parse(input.value);
      } catch {
        throw Error(
          "Check " + input.name + ". Use a number or a list like [1,2,3].",
        );
      }
    }
    const v = run(current, data);
    plot(v);
    const show = (x) =>
      JSON.stringify(x, (_, n) =>
        typeof n === "number" ? format(n) : n,
      ).replaceAll(",", ", ");
    el("answer").textContent = Array.isArray(v[0])
      ? v.map(show).join("\n")
      : show(v);
    if (!el("water").hidden) water(v);
    if (!el("field").hidden) {
      const args = Array.from(
        el("field").querySelectorAll("input"),
        (i) => i.valueAsNumber,
      );
      const [waterL, kwh] = fieldPlan(v, ...args);
      el("plan").textContent =
        format(v) +
        " m²  →  " +
        format(waterL) +
        " L  →  " +
        format(kwh) +
        " kWh";
    }
  } catch (e) {
    el("error").textContent = e.message;
  }
}
el("search").oninput = el("filter").onchange = menu;
el("reset").onclick = loadItem;
el("form").onsubmit = (e) => {
  e.preventDefault();
  calculate();
};
el("capacity").oninput = el("need").oninput = calculate;
el("field").oninput = calculate;
window.onhashchange = loadItem;
loadItem();
