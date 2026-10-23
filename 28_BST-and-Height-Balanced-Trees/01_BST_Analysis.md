# Binary Search Tree Complexity Analysis

- **Balanced Case:** Height `h = O(log n)` → Search, Insert, Delete take `O(log n)`.
- **Skewed Case (Sorted Insertions):** Height `h = n - 1` → degrades to `O(n)` like a linked list.
- **Motivation for Height-Balanced Trees:** Enforce structural balance invariants so `h = Theta(log n)` always.
