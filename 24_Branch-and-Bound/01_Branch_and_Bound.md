# Branch and Bound

**Branch and Bound (B&B)** is a general algorithmic paradigm for solving **combinatorial optimization problems** (finding a minimum or maximum feasible solution). Unlike Backtracking, which checks only constraint feasibility, Branch and Bound computes a **cost bound** at every node of the state space tree to prune subtrees that cannot beat the best solution found so far.

---

## Core Components

1. **Branching:** Partition the current problem space into smaller disjoint subproblems (children of the current E-node).
2. **Bounding:** Compute an optimistic bound $\hat{c}(X)$ for every generated node $X$:
   - For **minimization** problems, $\hat{c}(X)$ is a **lower bound** on all solutions inside $X$'s subtree.
   - For **maximization** problems, $\hat{c}(X)$ is an **upper bound** on all solutions inside $X$'s subtree.
3. **Pruning (Fathoming):** Maintain the best valid answer found so far (`upper` for minimization). Any node $X$ whose optimistic bound $\hat{c}(X) \ge \text{upper}$ (or is infeasible) is immediately killed.

---

## Search Strategies

| Strategy | Data Structure | Node Selected Next | Characteristics |
| :--- | :--- | :--- | :--- |
| **FIFO B&B** | Queue | Oldest live node (BFS) | Level-by-level exploration; high memory usage |
| **LIFO B&B** | Stack | Most recently generated node (DFS) | Low memory; finds an initial upper bound quickly |
| **Least-Cost (LC) B&B** | Priority Queue (Min-Heap) | Live node with smallest $\hat{c}(X)$ | Explores fewest nodes; optimal node-selection heuristic |

---

## Branch and Bound vs. Backtracking

| Aspect | Backtracking | Branch and Bound |
| :--- | :--- | :--- |
| **Problem Type** | Decision / Constraint Satisfaction | Optimization (Min / Max) |
| **Traversal Order** | Strictly Depth-First Search (DFS) | BFS, DFS, or Best-First (LC) |
| **Stopping Criterion** | Often finds all valid answers or first valid answer | Must prove no remaining live node can beat best bound |
| **Pruning Mechanism** | Constraint violation | Feasibility + Objective Bound ($\hat{c}(X)$ vs incumbent) |
