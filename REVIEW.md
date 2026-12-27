# Semester 3 code review

## What was checked

The RAR exceeded the 32 MiB transfer limit. This is a source-only study copy from [GitHub main at d0e8229](https://github.com/asimayazmrd0987-glitch/Data-Structures-and-Algorithms/tree/d0e822930a810885d51f5c2d0e187ab4b4bd27cf). Archive-only files and edits are unverified. No repository files were changed online.

Building all 253 original C++ files individually found 11 failed builds. Four were broken console sources (scope, merge sort, AVL and library tests), five were fragments, pseudocode or a header, and two were parts of a single Qt application. Calling all eleven programming errors would overstate the findings.

## Repairs by topic

The paths below are relative to **DSA in C++**. File names with spelling mistakes were generally kept so existing lab references still work.

| Files | Finding and repair |
|---|---|
| Arrays/Prac.cc, Run_Time.cc | Removed a read at index 19 of a ten-element array. Validate input before indexing a five-element array. |
| Arrays/compile-time.cc, garbadge_values.cc | Guarded the zero divisor in the demo and initialized the array before printing. Compilation alone did not catch these bugs. |
| Arrays/1.cc, initialization.cc and Algorithms/sum-algo*.cc | Use size-compatible counters, standard includes for the vector example and show the initialized value. |
| DSA Basics/Loops/prime-number.cpp and Prime-for.cpp | Decide once after checking factors. Reject numbers below 2. For 9, the old loop could say prime at 2 and composite at 3. |
| Functions/Scope.cc and exe.cc | Kept the invalid access as a comment. Show the difference between a local copy and the caller’s variable. |
| Linked List/Singly Linked List/Insert_at_desired_position.cpp | The fixed walk could reach null or overwrite a link. Accept a one-based position, preserve the suffix, reject invalid positions and release the nodes. |
| Recursion/1factorial.cc and 2fibonacci.cc | Use long long through 20 factorial. Reject malformed and negative inputs. Cap naive Fibonacci at 35 for a responsive demo. |
| Searching & Sorting/merge_sort.cpp | Replaced incorrectly sized copies and reads from an uninitialized buffer with one shared merge buffer. Removed a stray loop outside main. |
| Searching & Sorting/Counting_sort.cpp and Radix_sort.cpp | Negative keys could index invalid buckets. Fall back to comparison sorting for negatives and for overly large counting ranges. Widen the radix exponent for 32-bit inputs. |
| Searching & Sorting/Linear_Search.cc | Corrected the expected output for the missing key 13. |
| Stack/StackManualImplementation.cc | Keep the manual index but use vector-owned storage. Failed operations return false, so a stored -1 remains valid. |
| Stack/postfix_algorithm.cpp and reversing_stack.cpp | Validate operands, token format, zero divisors, result range and final stack size. Use a size-compatible string index. |
| Switch Statments/Driven_menu_Queues.cc, Menu-Driven-Stack.cc and Direction-Based-Matrix-Traversal.cc | Stop on failed menu input instead of repeating stale commands. |
| Switch Statments/Notes-Needed-Using-Switch.cc | A premature break skipped all denominations below 100. Mark intentional fallthrough and report the remainder. |
| Switch Statments/Calculator/Calculator.pro | Build both source files as one Qt Widgets project. |
| Tricky(difícil)/if-1.cpp and matrix.h | Explain intentional assignment. Move the matrix template into a header and resolve ambiguous construction from a temporary vector. |
| University DSA Lab Programming/Lab_11/task2.cc | Removed a stray D in the AVL right rotation. Added the standard algorithm header and tree cleanup. |
| Hashing/hashing_basic.cpp and university Lad_14/Task3 and Task4 | Reject negative user keys where -1 means empty. Limit probing to one traversal of the table. |
| University DSA Lab Programming/Theory Assignment01 code/5.cpp and 6.cpp | Moved shared catalog classes and the scenario into catalog.h. Both entry points now build independently. Prevent accidental shallow copying of the owning linked list. |
| Three tempCodeRunnerFile fragments and AlgorithmForBubble&InsertionSorting | Retained the notes as text rather than compiling them as standalone programs. |

## Verification and limits

- GCC C++17 on Linux with -Wall -Wextra -pedantic-errors. All 251 console targets compiled and linked without diagnostics, including four new practice programs and edge_tests.cpp. Results for unchanged files came from the original build. Modified and added sources were rebuilt.
- The separate Qt 5 calculator compiled and linked using moc and g++. Its interactive interface and the Qt Creator project workflow were not tested.
- All nine Python files passed syntax checks. Six new algorithm exercises passed their sample assertions. Original animations and symbolic math programs were not exercised interactively.
- Run python test.py for 13 selected C++ test targets plus Python examples. The edge tests also passed with AddressSanitizer and UndefinedBehaviorSanitizer. This sanitizer result applies to the edge suite only.
- Theory assignment 6 passed both --test scenarios. Its odd registration-number example produced size 3 in both implementations. Lab 11 produced the expected in-order traversal 10 20 30 40 50.
- These checks do not certify all inputs or every lab. Other exercises can still assume well-formed input, small numbers, available files or valid graph indices. Windows was not tested. Run student examples individually and use copies of input files when experimenting.
