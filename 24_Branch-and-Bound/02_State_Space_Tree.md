# State Space Tree in Branch and Bound

In **Branch and Bound**, the **State Space Tree** organizes every partial decision into a hierarchy where the root represents the entire unfixed problem, internal nodes represent partial assignments, and leaves represent complete candidate solutions.

---

## Node Lifecycle

Every node generated in a Branch and Bound state space tree passes through distinct states:
1. **Live Node:** Created and waiting in the active container (Queue, Stack, or Min-Heap) to be expanded.
2. **E-Node (Expansion Node):** The single live node currently chosen for branching.
3. **Dead Node:** A node that is removed from consideration because:
   - It represents a complete feasible solution (used to update the incumbent `bestCost`),
   - It violates explicit/implicit constraints (infeasible), or
   - Its bound $\hat{c}(X)$ is worse than or equal to the current incumbent `bestCost` (pruned).

---

## LC (Least-Cost) Search Example: 0/1 Knapsack

Consider maximizing profit for items $(p_i, w_i)$ with capacity $M = 15$:
- Item 1: $(10, 2)$, Item 2: $(10, 4)$, Item 3: $(12, 6)$, Item 4: $(18, 9)$ (sorted by $p_i/w_i$: $5.0, 2.5, 2.0, 2.0$).

Convert to minimization by negating profit ($c(X) = -\text{profit}$), computing upper bound $u$ (integer items) and fractional lower bound $\hat{c}$:

```text
                  Root (u = -32, c_hat = -38)
                 /                          \
       x1=1 (u=-32, c_hat=-38)        x1=0 (u=-22, c_hat=-36)  [later pruned]
           /              \
  x2=1 (u=-32, c_hat=-38)  x2=0 (u=-22, c_hat=-36)
       /          \
  x3=1 (-32,-38)  x3=0 (-38,-38)  <-- Optimal Answer: {1, 2, 4}, profit = 38!
```

Once node `x1=1, x2=1, x3=0, x4=1` achieves profit **$38$** ($\text{cost} = -38$), every remaining live node with $\hat{c} \ge -38$ is immediately pruned without expansion!

---

## Key Observation

Because **LC Branch and Bound** always expands the live node with the best optimistic bound $\hat{c}(X)$, the very first complete solution leaf that pops from the priority queue is **guaranteed to be globally optimal**.
