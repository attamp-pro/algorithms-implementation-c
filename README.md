# Algorithms Implementation in C

A collection of college algorithm-design exercises implemented in C, covering searching, sorting, dynamic programming, greedy algorithms, and divide-and-conquer techniques.

## Contents

| Topic | Implementations |
| --- | --- |
| Searching | Linear search, binary search |
| Sorting | Bubble, insertion, selection, merge and quick sort |
| Dynamic programming | Fibonacci memoization and tabulation, 0/1 knapsack |
| Greedy algorithms | Fractional knapsack |
| Divide and conquer | Recursive matrix multiplication and Strassen's algorithm |
| Recursion and iteration | Fibonacci variants, iterative matrix multiplication |

All implementations are in the [college assignments](college%20assignments/) directory.

## Getting started

Use a C compiler such as GCC (MinGW-w64 on Windows, GCC on Linux) or a compatible compiler.

```bash
git clone https://github.com/attamp-pro/algorithms-implementation-c.git
cd algorithms-implementation-c
gcc "college assignments/binarySearch.c" -o binary_search
```

Run the executable locally (`./binary_search` on Linux/macOS or `.\binary_search.exe` in Windows PowerShell, using an `.exe` output name if needed).

## Notes on complexity

| Algorithm | Typical time complexity |
| --- | --- |
| Linear search | O(n) |
| Binary search (sorted input) | O(log n) |
| Bubble, insertion, selection sort (worst case) | O(n²) |
| Merge sort | O(n log n) |
| Quick sort (average / worst case) | O(n log n) / O(n²) |
| 0/1 knapsack with tabulation | O(nW) |

These are textbook complexities, not measured performance claims. The programs include coursework experiments; timing and correctness should be independently verified before using results as benchmarks. Prefer compiling the source yourself instead of running committed binaries.

## Future improvements

- Add reproducible test cases and clearer input constraints.
- Validate benchmarking methodology and reported units.
- Keep new C++ DSA practice organized by topic, with an explanation of each approach and its complexity.

This repository documents my undergraduate algorithm-design coursework and ongoing problem-solving practice.
