# Quick Sort Analysis

- **Best & Average Case:** `T(n) = 2T(n/2) + O(n) = O(n log n)`
- **Worst Case (Already sorted with naive pivot):** `T(n) = T(n-1) + O(n) = O(n^2)`
- **Space Complexity:** `O(log n)` average recursion stack (`O(n)` worst-case).
- **In-Place & Cache-Friendly:** Usually faster than Merge Sort in practice despite `O(n^2)` worst case.
