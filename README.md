# Semester 3 · Data Structures and Algorithms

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
