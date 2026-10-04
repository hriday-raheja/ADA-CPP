# Backtracking vs. Brute Force

Both **Brute Force** and **Backtracking** search for valid answers inside a combinatorial search space, yet they differ fundamentally in **when constraints are checked** and **how many states are actually visited**.

---

## Core Comparison

| Feature | Brute Force (Exhaustive Search) | Backtracking |
| :--- | :--- | :--- |
| **Strategy** | Generate every complete candidate first, then validate | Build candidates incrementally; validate after every step |
| **Pruning** | None—explores all leaves of the state space tree | Abandons dead subtrees immediately upon constraint violation |
| **Search Pattern** | Often flat iteration or full tree traversal | Depth-First Search (DFS) with state undo |
| **Typical Practical Speedup** | Baseline (slowest) | Orders of magnitude faster on constrained inputs |
| **Worst-Case Complexity** | Always reaches the full bound (e.g., $n!$ or $2^n$) | Same asymptotic worst case if pruning never triggers |
| **Implementation Complexity** | Very simple | Moderate (requires bounding predicates & rollback) |

---

## Concrete Example: 8-Queens Problem

Consider placing 8 queens on an $8 \times 8$ chessboard:

1. **Pure Brute Force (any 8 squares):**
   $$\binom{64}{8} = 4,426,165,368 \text{ configurations}$$
2. **Row-Permutation Brute Force (one queen per row and column):**
   $$8! = 40,320 \text{ configurations}$$
3. **Backtracking (checking column & diagonal conflicts at each row):**
   Only **$2,057$** recursive calls (placements tested) are needed to find all **$92$** solutions!

---

## When to Prefer Each Approach

- **Use Brute Force when:**
  - The input size $n$ is tiny (e.g., $n \le 10$ for $2^n$, $n \le 7$ for $n!$).
  - Constraints only make sense on a complete configuration and cannot be tested incrementally.
- **Use Backtracking when:**
  - Partial configurations can already violate problem constraints (monotone/prefix checkable).
  - You need all feasible solutions or the first feasible solution without enumerating the entire universe.
