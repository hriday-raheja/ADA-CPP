# Divide and Conquer Paradigm

**Divide and Conquer** solves a problem in three recursive phases:
1. **Divide:** Partition the problem of size `n` into smaller independent subproblems.
2. **Conquer:** Solve each subproblem recursively (base case solved directly when small).
3. **Combine:** Merge subproblem results into the final answer.

## Classic Examples
- **Binary Search:** `T(n) = T(n/2) + O(1)` → `O(log n)`
- **Merge Sort:** `T(n) = 2T(n/2) + O(n)` → `O(n log n)`
- **Quick Sort (Avg):** `T(n) = 2T(n/2) + O(n)` → `O(n log n)`
- **Strassen's Matrix Multiplication:** `T(n) = 7T(n/2) + O(n^2)` → `O(n^2.81)`
