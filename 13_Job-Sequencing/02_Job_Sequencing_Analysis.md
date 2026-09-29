# Job Sequencing with Deadlines Analysis

- **Greedy Strategy:** Sort jobs in descending order of profit and assign each to the latest free slot `<= deadline`.
- **Time Complexity:** `O(n log n + n * d_max)` (can be optimized to `O(n log n)` using Disjoint Set Union).
- **Space Complexity:** `O(d_max)` for the time-slot table.
