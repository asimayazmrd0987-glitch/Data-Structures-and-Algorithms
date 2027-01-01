const fs = require("node:fs");
const vm = require("node:vm");
const source = [
  "catalog",
  ...Array.from({ length: 12 }, (_, i) => String(i + 1).padStart(2, "0")),
]
  .map((f) => fs.readFileSync("src/" + f + ".js", "utf8"))
  .join("\n");
const catalog = vm.runInNewContext(source + "\n;catalog");
const show = (x) =>
  JSON.stringify(x, (_, v) =>
    typeof v === "number" ? Number(v.toPrecision(8)) : v,
  );
[...new Set(catalog.map((i) => i.topic))].forEach((topic, index) => {
  const id = String(index + 1).padStart(2, "0");
  const items = catalog.filter((i) => i.topic === topic);
  const lines = [
    "# " + topic,
    "",
    "[All disciplines](../README.md) · [Source](../src/" +
      id +
      ".js) · [Shared functions](../src/catalog.js)",
    "",
    "Open `index.html` after extracting the repository. Search for a title below. The example values are illustrative.",
    "",
  ];
  for (const item of items)
    lines.push(
      "- [" +
        item.name +
        "](#" +
        item.name.toLowerCase().replaceAll(" ", "-") +
        ")",
    );
  for (const item of items) {
    lines.push(
      "",
      "## " + item.name,
      "",
      "**" + item.question + "**",
      "",
      item.steps,
      "",
      "| Input | Example |",
      "| --- | --- |",
    );
    for (const [k, v] of Object.entries(item.sample))
      lines.push("| `" + k + "` | `" + show(v) + "` |");
    lines.push(
      "",
      "**Expected output**  `" + show(item.expected) + "`",
      "",
      item.interpretation,
      "",
      "<details><summary>Implementation</summary>",
      "",
      "```js",
      "const solve = " + item.solve.toString() + ";",
      "```",
      "",
      "</details>",
    );
  }
  fs.writeFileSync("Algorithms/" + id + ".md", lines.join("\n") + "\n");
});
