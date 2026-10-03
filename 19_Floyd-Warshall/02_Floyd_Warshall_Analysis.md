# Floyd-Warshall Algorithm Analysis

The **Floyd-Warshall algorithm** solves the **All-Pairs Shortest Path (APSP)** problem for weighted directed or undirected graphs. It handles negative edge weights cleanly and can detect negative-weight cycles.

---

## Dynamic Programming Formulation

Let $D^{(k)}[i][j]$ represent the length of the shortest path from vertex $i$ to vertex $j$ whose intermediate vertices belong exclusively to $\{0, 1, \dots, k-1\}$.

- **Base Case ($k = 0$):**
  $$D^{(0)}[i][j] = \begin{cases} 0 & \text{if } i = j \\ w(i, j) & \text{if } (i, j) \in E \\ \infty & \text{otherwise} \end{cases}$$
- **Recurrence ($1 \le k \le n$):**
  $$D^{(k)}[i][j] = \min\Big( D^{(k-1)}[i][j],\; D^{(k-1)}[i][k-1] + D^{(k-1)}[k-1][j] \Big)$$

Notice that $D^{(k)}$ can overwrite $D^{(k-1)}$ **in-place** because updating row $k$ or column $k$ in iteration $k$ never changes values needed within that same iteration (assuming no negative self-loops).

### Negative Cycle Detection
After all $n$ iterations complete, the graph contains a negative-weight cycle reachable along some path if and only if any diagonal entry becomes negative:
$$\exists i \in V : D^{(n)}[i][i] < 0$$

---

## Complexity Comparison with Other APSP Methods

Let $V = |V|$ and $E = |E|$.

| Algorithm | Time Complexity | Space Complexity | Handles Negative Weights? | Best Use Case |
| :--- | :--- | :--- | :--- | :--- |
| **Floyd-Warshall** | $\Theta(V^3)$ | $\Theta(V^2)$ | Yes (no negative cycles) | Dense graphs, small $V$, simple implementation |
| **$V \times$ Dijkstra (Binary Heap)** | $O(V(V + E)\log V)$ | $O(V^2)$ | No | Sparse graphs with non-negative weights |
| **$V \times$ Bellman-Ford** | $O(V^2 E)$ | $O(V^2)$ | Yes | Sparse graphs with negative edges |
| **Johnson's Algorithm** | $O(V^2 \log V + VE)$ | $O(V^2)$ | Yes | Large sparse graphs with negative edges |

---

## Key Takeaways

- **Loop Order Matters:** The intermediate vertex loop `for k` **must** be the outermost loop; putting `k` inside `i` and `j` breaks the DP invariant.
- **Transitive Closure:** Replacing $\min$ with logical OR ($\lor$) and $+$ with logical AND ($\land$) yields **Warshall's algorithm** for graph reachability in $\Theta(V^3)$ time.
