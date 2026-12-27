# Semester 3 · Data Structures and Algorithms

This study copy uses the two coursework folders from [your GitHub snapshot](https://github.com/asimayazmrd0987-glitch/Data-Structures-and-Algorithms/tree/d0e822930a810885d51f5c2d0e187ab4b4bd27cf). The uploaded RAR exceeded the transfer limit, so local-only changes in the RAR could not be compared. The original repository is unchanged. This package excludes compiled binaries, the web application, books, and editor settings.

## Start on Windows

1. Extract the ZIP. Open the extracted **DSA-Study** folder in VS Code. Open Terminal → New Terminal.
2. Enter `g++ --version`. If the command is missing, follow [Microsoft’s MinGW setup](https://code.visualstudio.com/docs/cpp/config-mingw) and reopen the terminal. A C++ extension on its own does not install the compiler.
3. Compile **one exercise at a time**. Nearly every source file has its own main function. Combining them creates duplicate entry points.

```powershell
g++ -std=c++17 -Wall -Wextra Practice/01_search.cpp -o search.exe
.\search.exe
```

The output gives the key followed by the first index found by each search. Counting starts at zero. A missing key returns -1.

```text
4: 1 1
7: -1 -1
13: 4 4
```

For a file with spaces in its name, quote the whole path.

```powershell
g++ -std=c++17 "DSA in C++/DSA Basics/Loops/prime-number.cpp" -o prime.exe
.\prime.exe
```

Try 1, 2, 9 and 17 in separate runs. On Linux, use the same compile commands, then run `./prime.exe`. Run file-based labs from their own directory so they can find their input files.

## Learning order

| Start with | What to notice | Time | Practice change |
|---|---|---|---|
| Practice/01_search.cpp | Linear search checks each item. Binary search halves a **sorted** range. | O(n) and O(log n) | Try an empty vector and duplicate keys |
| Arrays and Functions | Indices go from 0 through size minus one | O(1) access | Test index 5 in a five-item array |
| Recursion | A base case stops the call chain | O(n) factorial, exponential naive Fibonacci | Draw the calls for Fibonacci of 4 |
| Searching & Sorting | Track how each pass moves values | O(n²) worst case for insertion sort, O(n log n) merge sort | Start with already sorted data |
| Linked List | Preserve the next pointer before replacing a link | O(n) to reach a position | Insert at positions 1, 2 and length + 1 |
| Stack and Practice/02_circular_queue.cpp | A stack removes the newest item. A queue removes the oldest. | O(1) push and pop here | Change capacity to 1 |
| Hashing | A collision means another key occupies the slot | O(n) worst case probing | Insert 23 and 43 into ten slots |
| Trees | In-order traversal of a BST gives sorted keys | O(n) traversal | Compare ascending and mixed insertion orders |
| Practice/03_graph.cpp | DFS explores one path. BFS finds minimum edge counts. | O(V + E) | Add both directions of an edge from 3 to 4 |
| Practice/04_min_coins.cpp | Save the best answer for each smaller total | O(target × number of coins) | Compare coins 1, 3, 4 for total 6 against greedy |
| Practice/patterns.py | Prefix sums, fixed windows, two pointers, next greater, frequency counts and greedy scheduling | Linear scans except sorting for scheduling, average case for dictionary | Add one test per function |

The original **Algorithms/Prime.cpp** is a collection of advanced algorithms despite its name. Start with **DSA Basics/Loops/prime-number.cpp** for primality. See **Goal.md** for broader study goals. The optional **Switch Statments/Calculator** GUI has a Qt project. Open Calculator.pro with a Qt Widgets kit in Qt Creator.

## Three dry runs for the viva

**Binary search for 4** in [2, 4, 4, 8, 13]. The first midpoint is index 2. Save 2, then search left. Index 0 contains 2, so advance to 1. Save 1 and stop when the interval is empty. Returning on the first match would lose the first-index guarantee.

**Insert 20 between 10 and 30.** First point 20 at 30. Then point 10 at 20. Reversing those steps without saving the old link loses access to 30. The list exercise uses one-based positions, unlike vector indices.

**Minimum coins for 6.** With coins 1, 3, 4, the best counts for totals 0 through 6 are [0, 1, 2, 1, 1, 2, 2]. Picking the largest coin first gives 4 + 1 + 1. Using 3 + 3 needs only two.

## Run the checks

Use Python 3 and g++ from the extracted folder. The practice scripts use the Python standard library. Some original math examples also require SymPy. Only enter trusted expressions in those symbolic calculators.

```powershell
python test.py
python check_build.py
```

The first command compiles selected examples and checks outputs plus edge cases. The second builds all console programs individually and checks Python syntax. It takes longer. Qt needs its own kit. See REVIEW.md for the scope and findings.
