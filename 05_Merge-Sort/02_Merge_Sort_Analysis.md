# Merge Sort Analysis

- **Recurrence:** `T(n) = 2T(n/2) + Theta(n)`
- **By Master Theorem (Case 2):** `T(n) = Theta(n log n)` for best, average, and worst cases.
- **Auxiliary Space:** `O(n)` temporary buffers for merging.
- **Stability:** **Stable** (preserves relative order of equal keys).
