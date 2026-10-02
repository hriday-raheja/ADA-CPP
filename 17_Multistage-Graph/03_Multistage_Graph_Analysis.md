# Multistage Graph Analysis

A **multistage graph** $G = (V, E)$ is a directed weighted graph in which the vertices are partitioned into $k \ge 2$ disjoint sets $V_1, V_2, \dots, V_k$ such that:
- $V_1 = \{s\}$ (the single **source** vertex) and $V_k = \{t\}$ (the single **sink/destination** vertex).
- Every directed edge $(u, v) \in E$ connects a vertex $u \in V_i$ to a vertex $v \in V_{i+1}$ for some $1 \le i < k$.

The **Multistage Graph Problem** asks for a minimum-cost path from $s$ to $t$.

---

## Dynamic Programming Formulation

### 1. Backward Approach
Let $\text{cost}(i, j)$ denote the minimum cost of a path from vertex $j \in V_i$ to the sink $t \in V_k$.

- **Base Case:**
  $$\text{cost}(k, t) = 0$$
- **Recurrence:**
  $$\text{cost}(i, j) = \min_{\substack{l \in V_{i+1} \\ (j, l) \in E}} \left\{ w(j, l) + \text{cost}(i + 1, l) \right\}$$

We evaluate stages in reverse order $i = k-1, k-2, \dots, 1$, storing a decision pointer $d(j)$ that records the optimal next vertex from $j$. Reconstructing the path follows $s \to d(s) \to d(d(s)) \to \dots \to t$.

### 2. Forward Approach
Let $\text{fcost}(i, j)$ denote the minimum cost from the source $s \in V_1$ to vertex $j \in V_i$.

- **Base Case:**
  $$\text{fcost}(1, s) = 0$$
- **Recurrence:**
  $$\text{fcost}(i, j) = \min_{\substack{l \in V_{i-1} \\ (l, j) \in E}} \left\{ \text{fcost}(i - 1, l) + w(l, j) \right\}$$

Both approaches yield the exact same optimal cost for $s \to t$.

---

## Worked Example

Consider a 4-stage graph with 8 vertices ($V_1=\{1\}, V_2=\{2,3,4\}, V_3=\{5,6,7\}, V_4=\{8\}$):

- Stage 1 $\to$ 2: $(1,2)=1, (1,3)=2, (1,4)=5$
- Stage 2 $\to$ 3: $(2,5)=4, (2,6)=11, (3,5)=9, (3,6)=5, (3,7)=16, (4,7)=2$
- Stage 3 $\to$ 4: $(5,8)=18, (6,8)=13, (7,8)=2$

**Backward evaluation:**
- $\text{cost}(4,8) = 0$
- Stage 3: $\text{cost}(3,5)=18$, $\text{cost}(3,6)=13$, $\text{cost}(3,7)=2$ (all go to $8$)
- Stage 2:
  - $\text{cost}(2,2) = \min(4+18, 11+13) = 22$ ($d[2]=5$)
  - $\text{cost}(2,3) = \min(9+18, 5+13, 16+2) = 18$ ($d[3]=6$ or $7$)
  - $\text{cost}(2,4) = 2 + 2 = 4$ ($d[4]=7$)
- Stage 1:
  - $\text{cost}(1,1) = \min(1+22, 2+18, 5+4) = 9$ ($d[1]=4$)

**Optimal Path:** $1 \to 4 \to 7 \to 8$ with total cost **$9$**.

---

## Complexity Analysis

Let $n = |V|$ and $m = |E|$.

| Representation | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| **Adjacency List** | $\Theta(n + m)$ | $\Theta(n + m)$ | Optimal: each vertex and edge is inspected once |
| **Adjacency Matrix** | $\Theta(n^2)$ | $\Theta(n^2)$ | Useful for dense stage transitions |
| **Brute-Force Enumeration** | $O\left(\prod_{i=2}^{k-1} |V_i|\right)$ | $O(k)$ | Exponential in the number of stages $k$ |

---

## Applications

- **Resource Allocation:** Distributing a fixed budget across $k$ sequential projects.
- **Network Routing:** Finding minimum-latency paths across layered communication networks.
- **Assembly-Line Scheduling:** Minimizing production time across sequential manufacturing stations.
