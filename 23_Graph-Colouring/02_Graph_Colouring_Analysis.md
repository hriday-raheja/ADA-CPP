# Graph Colouring Analysis

The **M-Coloring Problem** asks whether the vertices of an undirected graph $G = (V, E)$ can be assigned colors from a palette of size $m$ such that no two adjacent vertices share the same color:
$$\forall (u, v) \in E,\quad \text{color}(u) \ne \text{color}(v)$$

The minimum number of colors $m$ required to properly color $G$ is called the **chromatic number** $\chi(G)$.

---

## Key Bounds & Theorems

- **Trivial Bounds:** $1 \le \chi(G) \le |V|$.
- **Bipartite Graphs:** $\chi(G) \le 2$ if and only if $G$ contains no odd-length cycles.
- **Brooks' Theorem:** For any connected graph that is neither a complete graph $K_n$ nor an odd cycle, $\chi(G) \le \Delta(G)$ where $\Delta(G)$ is the maximum vertex degree.
- **Four Color Theorem:** Every planar graph satisfies $\chi(G) \le 4$.

---

## Backtracking Strategy

1. Order vertices $v_0, v_1, \dots, v_{n-1}$ (ordering by decreasing degree often improves pruning significantly).
2. For vertex $v_i$, test colors $c \in \{1, 2, \dots, m\}$.
3. Check if any neighbor $u$ of $v_i$ already has color $c$.
4. If safe, assign $\text{color}[v_i] = c$ and recurse to $v_{i+1}$; otherwise backtrack.

---

## Complexity Analysis

Let $n = |V|$, $e = |E|$, and $m$ be the number of colors.

| Metric | Complexity | Notes |
| :--- | :--- | :--- |
| **Worst-Case Time** | $O(m^n)$ | Each of $n$ vertices has up to $m$ color choices |
| **Checking Safety per Step** | $O(n)$ (matrix) / $O(\deg(v))$ (list) | Verifies neighbors do not use color $c$ |
| **Space Complexity** | $O(n)$ | Recursion stack of depth $n$ and color array of size $n$ |
| **Computational Class** | **NP-Complete** ($m \ge 3$) | 2-Coloring is in **P** ($O(V + E)$ via BFS/DFS) |

---

## Real-World Applications

- **Register Allocation:** Variables interfering at the same program point cannot share a CPU register.
- **Exam & Course Timetabling:** Exams sharing students cannot be scheduled in the same time slot.
- **Radio Frequency Assignment:** Nearby cell towers cannot broadcast on the same frequency without interference.
