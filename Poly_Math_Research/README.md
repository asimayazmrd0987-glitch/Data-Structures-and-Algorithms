# Poly Math Research

> I am doing Research on what I witness every day into understanding that can touch the world.

How does a bird decide where to feed? How much rain can a roof collect? Why might a wider range of observations change a prediction? This repository turns everyday questions into small, editable experiments.

**120 runnable examples · 12 chapters · 2 original observation guides**

## Start in a minute

1. Extract the whole ZIP. Keep the `src` folder beside `index.html`.
2. Double-click **index.html** in a modern browser. No server, account or installation is required.
3. The first experiment models rain capture. Change the roof area from 50 to 100, click **Run experiment**, then scroll to **From roof to tank**. Does twice the roof area give twice the usable water?
4. Use **Reset** to recover the example. Lists use square brackets, such as `[2, 5, 0]`. Keep units consistent. Graph node numbers start at 0.

The lab runs locally. Edits stay in the current experiment until you switch, reset or reload. Charts show values in output order. Numbers display up to eight significant digits.

## Original observations

- [Efficient Bird Foraging Algorithm](Bird_movement_algorithm.md) — safety, hunger, reachable food and short-term memory.
- [Simplified Human Behavior Algorithms](Human_behavior_algorithms.md) — thought experiments about decisions and emotions. People vary, and these rules cannot diagnose a person or establish intent.

## Browse the collection

Each chapter includes ten questions, methods, sample inputs, expected outputs, assumptions and expandable JavaScript implementations.

| Chapter | Examples |
| --- | --- |
| [01 · Numerical mathematics](Algorithms/01.md) | Bisection, Simpson integration, Gaussian elimination, Runge–Kutta |
| [02 · Physics and motion](Algorithms/02.md) | Projectiles, waves, cooling, heat diffusion, circuits |
| [03 · Ecology and animal behavior](Algorithms/03.md) | Foraging, diversity, predator and prey, flock alignment |
| [04 · Environment and energy](Algorithms/04.md) | Rain capture, battery storage, wind power, stream discharge |
| [05 · Statistics and prediction](Algorithms/05.md) | Correlation, Bayesian updates, clustering, calibration |
| [06 · Signals and patterns](Algorithms/06.md) | Median filtering, Fourier analysis, Kalman filtering, time warping |
| [07 · Networks and routes](Algorithms/07.md) | BFS, Dijkstra, spanning trees, connectivity, great-circle distance |
| [08 · Decisions and scheduling](Algorithms/08.md) | Queues, resource allocation, Pareto choices, regret |
| [09 · Cross-disciplinary field models](Algorithms/09.md) | Bird migration, habitat movement, canopy light, sound localization |
| [10 · Water, land and field measurements](Algorithms/10.md) | Plot area, irrigation, pump electricity, stream mixing, transect density |
| [11 · Logistics and public services](Algorithms/11.md) | Bus schedules, room demand, stock rotation, maximum delivery flow |
| [12 · Software operations and reliability](Algorithms/12.md) | Error budgets, build critical paths, cache simulation, server capacity |

## Six investigations

### What does it take to irrigate one plot?

Open **Field area**. The 15 m × 8 m rectangle covers 120 m². The worksheet below the result subtracts 5 mm of rain from a 12 mm target. That leaves 840 L at the roots. With 80% delivery efficiency, the pump supplies 1,050 L. At 20 m effective head and 70% pump efficiency, it uses about 0.082 kWh. Raise usable rainfall to 12 mm and watch both requirements fall to zero.

### Does a bus every ten minutes mean a five-minute wait?

In **Passenger waiting time**, compare `[10,10,10]` with `[5,15,10]`. Both cover 30 minutes. The mean wait rises from 5 to 5.83 minutes because random arrivals are more likely to land in a long gap. Try this with observed departure gaps.

### Which CI task should you speed up?

Open **Build critical path**. The two middle jobs run in parallel. Shorten the third job from 3 minutes to 1. The build still takes 11 minutes because the other job takes 5. Now try `[2,3,3,4]`. Both middle jobs finish at minute 5 and the pipeline ends at minute 9.


### Would a larger tank help more than a larger roof?

The example roof captures 2 × 50 × 0.8 = 80 litres in the first rain event. Starting with 50 L and using 90 L leaves 40 L. The next event delivers 200 L, so a 150 L tank spills 90 L before use. After the third event the household is short 30 L. Try a capacity of 240 L and compare the unmet demand. The model assumes collection happens before withdrawal in every period.

### Is the nearest food always the best?

Read the bird guide, then try **Foraging with memory**. Clear the recent list with `[]` to see which patch becomes available. Next use **Foraging energy balance**. The closest patch earns 10 joules per second in the example. Increase the second reward to 200 J and recalculate. Distance alone cannot explain the new ordering. The model omits competition and predation.

### Is that sensor spike real?

Give **Moving average** and **Median filter** the same list `[2,2,90,3,3]` and width 3. Compare the three outputs. The mean spreads the spike across all windows. The median suppresses it. Compare against another sensor before deciding which interpretation is credible.

## Research practice

These are educational implementations of established methods and simplified models. The sample numbers are synthetic. A passing example confirms arithmetic on that case. Field accuracy requires independent observations, uncertainty analysis and checks of model assumptions. Avoid relying on these experiments for safety-critical decisions.

Use the [field notebook](FIELD_NOTES.md) to record a prediction, measurement, comparison and limitation.

## Development

Node.js 22 or later is recommended for development. The browser needs no Node.js installation.

```sh
node tests/run.js
node tools/guides.js
```

The first command checks reference outputs, invalid inputs, boundary cases and conservation properties. The second rebuilds the Markdown chapters from the source. The GitHub workflow runs both on pushes and pull requests.

Each numbered source file corresponds to one chapter. Add a record with a question, method, interpretation, example, reference result and solver. The solver receives arguments in example key order. Use numeric values, arrays or matrices. Register any new chapter in the HTML, test loader and guide generator. Update the expected count in the tests and README. Keep shared checks in [catalog.js](src/catalog.js). Load chapters in order. Shared helpers include counts in chapter 03, median in 05, graph in 07 and nonnegative in 10.

[MIT license](LICENSE)
