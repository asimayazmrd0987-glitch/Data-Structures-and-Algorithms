# Flight Lab · How uncrewed aircraft fly

Start with **replay.html**. Open it in a modern browser with JavaScript enabled. It contains the recorded flights and needs no internet connection. The replay opens 16 seconds into a turn. Toggle **Turn off bank compensation** to see where the aircraft would be at the same instant without extra lift. Select **Start** and **Play** for the entire flight.

Read **RESEARCH.md** for the military aircraft context, flight physics, control logic, experimental results and primary sources.

## Run the complete simulations

Use Python 3.10 or later. Extract the ZIP, open a terminal in the folder containing this file and run the following commands. On Windows you can replace `python3` with `py`.

```sh
python3 fixed_wing.py
python3 drone.py
python3 -m unittest -v
```

Both programs run with the standard library alone. Each prints a table and writes a CSV log in the current directory. Repeating a command replaces its output log. The **examples** folder contains separate copies of the reference logs.

| File | What to look for |
|---|---|
| fixed_wing.py | Read exercise(), control(), then Plane.step(). The flight starts and ends in the air. |
| drone.py | Read simulate() first. It calls the mission, observer, controller, mixer through the controller, and physics model. |
| test_flight.py | Twelve checks for force balance, controls, motion and landing. |
| replay.py and template.html | The generator and its HTML, CSS and JavaScript source. Open replay.html to use the built version. |

## Reproduce the experiments

```sh
python3 fixed_wing.py --no-bank-compensation --csv wing_without.csv
python3 drone.py --gust 0 --csv calm.csv
python3 drone.py --seed 8 --gust -3 --csv other_side.csv
python3 replay.py
```

The last command rebuilds replay.html beside replay.py by running the two standard comparisons directly. It does not import CSV files. To change the four runs in the viewer, edit build() in replay.py. The explanatory text in template.html describes the supplied settings and should be updated if you change the experiments.

The simulation runs faster than real time. The CSV files contain one sample every 0.02 seconds. The viewer selects every other row. Flight times always refer to the simulated clock.

## Boundaries

The models use invented classroom parameters. Neither program contains a radio link, physical actuator interface, payload code or military platform software. No aircraft or external service is required. The tests verify the simulated behavior only.
