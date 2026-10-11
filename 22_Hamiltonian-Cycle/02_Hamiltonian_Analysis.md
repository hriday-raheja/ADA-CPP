# Hamiltonian Cycle Analysis

A **Hamiltonian Path** in a graph $G = (V, E)$ is a simple path that visits every vertex in $V$ **exactly once**. A **Hamiltonian Cycle** (or Hamiltonian Circuit) is a Hamiltonian path that starts and ends at the same vertex, forming a closed loop of length $n = |V|$.

---

## Problem Classification

- **Decision Problem:** Does graph $G$ contain a Hamiltonian cycle? This problem is **NP-Complete** (both for directed and undirected graphs).
- **Contrast with Eulerian Cycle:**
  - **Eulerian Cycle** visits every *edge* once and is solvable in linear time $O(V + E)$ (check connectedness + even degrees).
  - **Hamiltonian Cycle** visits every *vertex* once and has no known polynomial-time characterization in general.

---

## Backtracking Formulation

Without loss of generality, fix the starting vertex $x_0 = 0$ (since any cycle can be rotated to start at vertex $0$).

At step $k$ ($1 \le k < n$), choose $x_k \in \{1, \dots, n-1\}$ satisfying:
1. **Adjacency:** $(x_{k-1}, x_k) \in E$.
2. **Distinctness:** $x_k \notin \{x_0, x_1, \dots, x_{k-1}\}$.
3. **Closure (when $k = n-1$):** $(x_{n-1}, x_0) \in E$.

---

## Useful Sufficient Conditions (Theorems)

Before running exponential backtracking, structural theorems can sometimes certify a Hamiltonian cycle immediately:
- **Dirac's Theorem (1952):** If $n \ge 3$ and every vertex has degree $\deg(v) \ge n/2$, then $G$ has a Hamiltonian cycle.
- **Ore's Theorem (1960):** If $n \ge 3$ and $\deg(u) + \deg(v) \ge n$ for every pair of non-adjacent vertices $u, v$, then $G$ has a Hamiltonian cycle.
- **Necessary Condition:** Any graph with a vertex of degree $< 2$ or a bridge cannot contain a Hamiltonian cycle.

---

## Complexity Analysis

| Metric | Complexity | Explanation |
| :--- | :--- | :--- |
| **Worst-Case Time (Backtracking)** | $O(N!)$ | At depth $k$, up to $N - k$ unvisited neighbors can be tried |
| **Dynamic Programming (Held-Karp)** | $O(N^2 \cdot 2^N)$ | Bitmask DP `dp[mask][last]` improves $N!$ to exponential in $N$ |
| **Space Complexity (Backtracking)** | $O(N)$ | Stores `path` and `visited` arrays of size $N$ plus recursion stack |
| **Space Complexity (Bitmask DP)** | $O(N \cdot 2^N)$ | Stores reachability states for all subsets of vertices |
