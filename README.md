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

