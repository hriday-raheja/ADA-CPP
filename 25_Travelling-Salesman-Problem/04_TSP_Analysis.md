# Travelling Salesman Problem (TSP) Analysis

Given $n$ cities and a cost matrix $C = [c_{ij}]$ representing the travel cost from city $i$ to city $j$, the **Travelling Salesman Problem (TSP)** seeks a minimum-cost Hamiltonian cycle that visits each city **exactly once** and returns to the starting city.

---

## Reduced Cost Matrix Lower Bound (Little et al. / LC B&B)

A matrix $R$ is **reduced** if every row and every column contains at least one $0$ (and all entries are non-negative or $\infty$).
- Subtracting a constant $r$ from row $i$ lowers every tour cost by exactly $r$ (since every tour leaves city $i$ once).
- Subtracting a constant $c$ from column $j$ lowers every tour cost by exactly $c$ (since every tour enters city $j$ once).
- Therefore, the sum of all row and column reductions $LB_{\text{root}}$ is a guaranteed **lower bound** on every valid tour.

When branching from city $u$ to city $v$ (cost $R[u][v]$):
1. Set row $u$ and column $v$ to $\infty$ (city $u$ has exited; city $v$ has been entered).
2. Set $R[v][0] = \infty$ (prevent premature subtour back to start).
3. Re-reduce the matrix with additional reduction cost $r'$.
4. New lower bound: $\hat{c}(v) = \hat{c}(u) + R[u][v] + r'$.

---

## Algorithm Comparison for TSP

| Approach | Time Complexity | Space Complexity | Exact or Approximate? |
| :--- | :--- | :--- | :--- |
| **Brute Force** | $\Theta((n - 1)!)$ | $O(n)$ | Exact (impractical for $n > 11$) |
| **Held-Karp Bitmask DP** | $\Theta(n^2 \cdot 2^n)$ | $\Theta(n \cdot 2^n)$ | Exact (practical up to $n \approx 20$) |
| **LC Branch & Bound** | $O(n!)$ worst case, much faster in practice | Exponential in worst case | Exact |
| **2-Approximation (Metric TSP via MST)** | $O(V^2)$ or $O(E \log V)$ | $O(V^2)$ | $\le 2 \times \text{OPT}$ (triangle inequality required) |
| **Christofides' Algorithm (Metric TSP)** | $O(V^3)$ | $O(V^2)$ | $\le 1.5 \times \text{OPT}$ |

---

## Complexity Class

- **TSP Decision Version** ("Is there a tour of cost $\le K$?"): **NP-Complete** (reducible from Hamiltonian Cycle).
- **TSP Optimization Version**: **NP-Hard**.
- **General Non-Metric TSP:** Cannot be approximated within any constant factor in polynomial time unless $\text{P} = \text{NP}$.
