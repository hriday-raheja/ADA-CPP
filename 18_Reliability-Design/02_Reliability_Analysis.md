# Reliability Design Analysis

The **Reliability Design Problem** models a system composed of $n$ stages connected in series. Each stage $i$ ($1 \le i \le n$) requires a device type $D_i$ with unit cost $c_i$ and reliability $r_i \in (0, 1)$. To improve fault tolerance, we can place $m_i \ge 1$ identical devices in **parallel** at stage $i$.

- **Parallel Stage Reliability:** Stage $i$ succeeds if at least one of its $m_i$ devices succeeds:
  $$\phi_i(m_i) = 1 - (1 - r_i)^{m_i}$$
- **Series System Reliability:** The overall system succeeds only if all $n$ stages succeed:
  $$R(m_1, \dots, m_n) = \prod_{i=1}^{n} \phi_i(m_i)$$

The objective is to **maximize** $R$ subject to a total budget $C$:
$$\sum_{i=1}^{n} c_i m_i \le C, \quad m_i \ge 1$$

---

## Dynamic Programming Strategy (Dominance Rule)

Let $S^i$ be the set of achievable pairs $(R, \text{cost})$ for stages $1$ through $i$.
1. Start with $S^0 = \{(1.0, 0)\}$.
2. For each stage $i = 1, \dots, n$, compute upper bound $u_i$ on $m_i$:
   $$u_i = \left\lfloor \frac{C + c_i - \sum_{j=1}^{n} c_j}{c_i} \right\rfloor$$
3. Generate $S^i_k$ for each $1 \le k \le u_i$ by combining every $(R, x) \in S^{i-1}$ with $k$ copies of device $i$:
   $$(R \cdot \phi_i(k),\; x + k c_i)$$
4. **Purge Dominated States (Dominance Rule):** If $S^i$ contains two states $(R_1, x_1)$ and $(R_2, x_2)$ such that $R_1 \ge R_2$ and $x_1 \le x_2$, then $(R_2, x_2)$ is **dominated** and can be safely discarded without losing optimality.

---

## Worked Example

Suppose $n = 3$, $C = 105$, with:
- Stage 1: $r_1 = 0.9, c_1 = 30 \implies u_1 = \lfloor (105 - 35)/30 \rfloor = 2$
- Stage 2: $r_2 = 0.8, c_2 = 15 \implies u_2 = \lfloor (105 - 50)/15 \rfloor = 3$
- Stage 3: $r_3 = 0.5, c_3 = 20 \implies u_3 = \lfloor (105 - 45)/20 \rfloor = 3$

After pruning dominated states across stages $S^1 \to S^2 \to S^3$:
- Optimal copy configuration: $(m_1, m_2, m_3) = (1, 2, 3)$
- Total cost: $1(30) + 2(15) + 3(20) = 120$? Wait—for $C = 105$, $(1, 2, 2)$ costs $30 + 30 + 40 = 100$ with $R = 0.9 \times 0.96 \times 0.75 = 0.6480$, whereas $(1, 1, 3)$ costs $30 + 15 + 60 = 105$ with $R = 0.9 \times 0.80 \times 0.875 = 0.6300$.
- Thus $(1, 2, 2)$ wins with maximum reliability **$0.6480$** and cost **$100 \le 105$**.

---

## Complexity Analysis

| Aspect | Complexity | Remarks |
| :--- | :--- | :--- |
| **Worst-Case Time** | $O\left(\sum_{i=1}^{n} u_i \cdot |S^{i-1}|\right)$ | Can grow exponentially if no states are dominated (pseudo-polynomial in $C$) |
| **Typical Time (with Pruning)** | Much smaller than brute force | Dominance purging eliminates suboptimal cost-reliability pairs |
| **Space Complexity** | $O\left(\sum_{i=1}^{n} |S^i|\right)$ | Stores non-dominated states for path backtracking |
