# Bounding and Pruning in Branch and Bound

The efficiency of Branch and Bound depends almost entirely on the tightness of its **bounding function** and the aggressiveness of its **pruning rules**.

---

## Mathematical Definition of a Bound

For a minimization problem with objective function $f(x)$ over feasible set $\mathcal{F}$:
- A valid **lower bound function** $LB(S)$ for a partial state $S$ must satisfy:
  $$LB(S) \le \min_{x \in \mathcal{F}(S)} f(x)$$
  where $\mathcal{F}(S)$ is the set of all complete feasible solutions extending $S$.
- **Admissibility:** If $LB(S)$ ever *overestimates* the true minimum inside $S$, an optimal branch could be wrongly pruned! Hence $LB(S)$ must never exceed the true subtree optimum.

---

## Types of Pruning

1. **Pruning by Bound (Dominance over Incumbent):**
   If $LB(S) \ge U_{\text{best}}$ (where $U_{\text{best}}$ is the best known feasible solution cost), no extension of $S$ can strictly improve upon $U_{\text{best}}$, so $S$ is killed.
2. **Pruning by Infeasibility:**
   If partial state $S$ already violates a hard constraint (e.g., weight $> M$ or cycle closes prematurely in TSP), $\mathcal{F}(S) = \emptyset$ and $S$ is killed.
3. **Pruning by Optimality:**
   If $S$ is already a complete feasible solution, evaluate $f(S)$, update $U_{\text{best}} = \min(U_{\text{best}}, f(S))$, and do not branch further.

---

## Trade-off: Bound Tightness vs. Computation Cost

| Bounding Method | Example (TSP) | Cost to Compute | Tightness | Pruning Power |
| :--- | :--- | :--- | :--- | :--- |
| **Trivial Bound** | Sum of smallest edges globally | $O(N)$ | Loose | Weak |
| **Matrix Reduction** | Row + Column reduction | $O(N^2)$ | Moderate–Tight | Strong |
| **Held-Karp / 1-Tree Relaxation** | Minimum spanning 1-tree | $O(N^2)$ per iteration | Very Tight | Extremely strong |

A good bounding function balances fast per-node evaluation against maximum subtree elimination.
