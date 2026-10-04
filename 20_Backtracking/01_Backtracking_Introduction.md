# Backtracking Introduction

**Backtracking** is a systematic algorithmic technique for solving **constraint satisfaction** and **combinatorial search** problems by building candidate solutions incrementally and abandoning ("backtracking" from) partial candidates as soon as they violate problem constraints.

---

## Core Mechanism

A backtracking algorithm explores a tree of partial solutions $(x_1, x_2, \dots, x_k)$:
1. **Choose:** Extend the current partial solution by assigning a valid value to $x_k$.
2. **Constraint Check (Bounding Function):** Test whether $(x_1, \dots, x_k)$ satisfies all **explicit** and **implicit** constraints.
   - **Explicit constraints** restrict each $x_i$ to a domain (e.g., $x_i \in \{0, 1\}$ or $x_i \in \{1, \dots, n\}$).
   - **Implicit constraints** relate variables to one another (e.g., no two queens share a diagonal, or subset sum $\le M$).
3. **Recurse or Prune:** If valid, recurse to $x_{k+1}$; otherwise, **prune** the entire subtree rooted at this partial candidate and try the next choice.
4. **Undo (Backtrack):** Restore shared state before returning to the parent level.

---

## General Recursive Template

```cpp
void backtrack(int k) {
    if (isSolution(k)) {
        recordSolution();
        return;
    }
    for (auto& choice : candidates(k)) {
        if (isValid(k, choice)) {   // Bounding / feasibility test
            apply(k, choice);
            backtrack(k + 1);
            undo(k, choice);        // Restore state
        }
    }
}
```

---

## Classic Backtracking Problems

| Problem | Decision Vector | Key Constraint |
| :--- | :--- | :--- |
| **N-Queens** | $x_i =$ column of queen in row $i$ | Different columns and diagonals |
| **Sum of Subsets** | $x_i \in \{0, 1\}$ (include item $i$) | Running sum $\le M$ and remaining sum sufficient |
| **Graph Coloring** | $x_i \in \{1, \dots, m\}$ (color of vertex $i$) | Adjacent vertices have distinct colors |
| **Hamiltonian Cycle** | $x_k =$ $k$-th vertex in cycle | Unvisited vertex adjacent to $x_{k-1}$; $x_n$ adjacent to $x_1$ |
| **Sudoku Solver** | Grid cell values $1\dots 9$ | Unique per row, column, and $3\times 3$ box |

---

## Complexity Characteristics

- **Worst-Case Time:** Exponential ($O(b^d)$ where $b$ is branching factor and $d$ is depth) when pruning rarely triggers.
- **Space Complexity:** $O(d)$ auxiliary space for the recursion stack and current partial solution—far smaller than Breadth-First Search ($O(b^d)$).
