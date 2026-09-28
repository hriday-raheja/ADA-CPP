# Fractional Knapsack Analysis

- **Greedy Criterion:** Sort items in descending order of `value / weight` ratio.
- **Time Complexity:** `O(n log n)` for sorting + `O(n)` linear scan.
- **Space Complexity:** `O(1)` auxiliary (in-place sort).
- **Optimality:** Guaranteed optimal because items are infinitely divisible.
