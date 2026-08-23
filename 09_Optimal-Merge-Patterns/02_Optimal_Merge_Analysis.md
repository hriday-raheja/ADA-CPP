# Optimal Merge Pattern Analysis

- **Greedy Rule:** Always merge the **two smallest** remaining files first.
- **Data Structure:** Min-Heap (`std::priority_queue` with `std::greater`).
- **Time Complexity:** `O(n log n)` (`n - 1` extract-min pairs and `n - 1` insertions).
- **Space Complexity:** `O(n)` for the heap.
