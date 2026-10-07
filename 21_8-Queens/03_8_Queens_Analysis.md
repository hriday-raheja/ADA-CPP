# 8-Queens Problem Analysis

The **N-Queens Problem** asks how to place $N$ queens on an $N \times N$ chessboard such that no two queens attack each other—meaning no two queens share the same **row**, **column**, or **diagonal**. For $N = 8$, this is the classic **8-Queens Problem**.

---

## Mathematical Formulation

Since each row must contain exactly one queen, we represent a placement as an $N$-tuple $(x_0, x_1, \dots, x_{N-1})$ where $x_r \in \{0, 1, \dots, N-1\}$ is the column of the queen in row $r$.

- **Explicit Constraint:** $x_r \in \{0, \dots, N-1\}$.
- **Implicit Constraints** (for any two distinct rows $i \ne j$):
  1. Different columns: $x_i \ne x_j$
  2. Different diagonals: $|i - j| \ne |x_i - x_j|$

Equivalent diagonal invariants for $O(1)$ lookup:
- **Main diagonal ($\searrow$):** $r - c$ is constant across the diagonal (shifted by $N - 1$ to stay non-negative).
- **Anti-diagonal ($\swarrow$):** $r + c$ is constant across the diagonal.

---

## Solution Counts by Board Size

| $N$ | Total Solutions | Fundamental Solutions (up to symmetry) |
| :---: | :---: | :---: |
| 1 | 1 | 1 |
| 2 | 0 | 0 |
| 3 | 0 | 0 |
| 4 | 2 | 1 |
| 5 | 10 | 2 |
| 6 | 4 | 1 |
| 7 | 40 | 6 |
| **8** | **92** | **12** |
| 10 | 724 | 92 |

---

## Complexity Analysis

| Metric | Complexity | Explanation |
| :--- | :--- | :--- |
| **State Space Upper Bound** | $O(N!)$ | At most $N$ choices in row 0, $N-1$ in row 1, etc. (column constraint alone) |
| **Time per Conflict Check (Scan)** | $O(N)$ | Loops over rows $0 \dots r-1$ |
| **Time per Conflict Check (Boolean Arrays / Bitmasks)** | $O(1)$ | Checks `col[c]`, `diag1[r-c+N-1]`, `diag2[r+c]` |
| **Space Complexity** | $O(N)$ | Recursion depth $N$ plus board/lookup arrays of size $O(N)$ |

---

## Key Insights

- **Why Backtracking Works Well:** Even though worst-case complexity grows super-exponentially ($\approx c^N$ or $O(N!)$), pruning invalid columns and diagonals immediately eliminates the vast majority of the $8^8 = 16,777,216$ states, visiting only $2,057$ nodes for $N=8$.
- **Bitwise Optimization:** Using 3 integer bitmasks (`cols`, `diag1`, `diag2`) allows finding all 92 solutions for $N=8$ in microseconds.
