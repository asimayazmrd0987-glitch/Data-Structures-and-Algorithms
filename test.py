"""Run with Python 3 and g++ installed. No third-party Python modules needed."""
from pathlib import Path
import subprocess
import tempfile
import sys

root = Path(__file__).resolve().parent
cases = {
    "Notes-Needed-Using-Switch.cc": [("187", "Note 100 :1 Note 50 :1 Note 20 :1 Note 10 :1 Remaining :7", 0)],
    "StackManualImplementation.cc": [("", "Stack full 90 3 2 1 Stack empty", 0)],
    "01_search.cpp": [("", "4: 1 1 7: -1 -1 13: 4 4", 0)],
    "02_circular_queue.cpp": [("", "Full 10 20 30 40 Empty", 0)],
    "03_graph.cpp": [("", "DFS: 0 1 3 2 Distance: 0 1 1 2 -1", 0)],
    "04_min_coins.cpp": [("", "2 -1 0", 0)],
    "prime-number.cpp": [(str(x), f"Enter a number: {x} is " + answer, 0)
                         for x, answer in [(-7, "not prime"), (0, "not prime"),
                         (1, "not prime"), (2, "prime"), (9, "not prime"),
                         (17, "prime"), (49, "not prime")]],
    "Run_Time.cc": [(x, "Enter an index: Invalid index (choose 0 to 4)", 1)
                    for x in ("-1", "5", "oops")] +
                   [("0", "Enter an index: 1", 0), ("4", "Enter an index: 5", 0)],
    "compile-time.cc": [("", "Cannot divide by zero", 0)],
    "1factorial.cc": [("20", "Enter a number to get factorial :Factorial of 20 is 2432902008176640000", 0),
                      ("21", "Enter a number to get factorial :Enter an integer from 0 to 20.", 1)],
    "2fibonacci.cc": [("-1","Enter value for n :Enter an integer from 0 to 35.",1),
                      ("10","Enter value for n :55 End Successfully!",0)],
    "Task4_searchingTable.cpp": [("-1","Use a nonnegative number.",1),("25","Number found at index 6",0)],
    "edge_tests.cpp": [("", "Edge tests passed", 0)]
}

with tempfile.TemporaryDirectory() as folder:
    exe = Path(folder) / "run.exe"
    for name, tests in cases.items():
        source, = root.rglob(name)
        subprocess.run(["g++", "-std=c++17", "-pedantic-errors", "-Wall", "-Wextra",
                        str(source), "-o", str(exe)], check=True)
        for data, expected, status in tests:
            result = subprocess.run([str(exe)], input=data+"\n", capture_output=True,
                                    text=True, timeout=5, cwd=folder)
            actual = " ".join(result.stdout.split())
            if result.returncode != status or not actual.endswith(expected):
                raise RuntimeError((name, data, actual, expected, result.stderr))
        print("Passed", name, flush=True)
subprocess.run([sys.executable, str(root / "Practice/patterns.py")], check=True)
