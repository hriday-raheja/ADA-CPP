# State Space Tree in Backtracking

A **State Space Tree** is a conceptual tree representing all possible sequences of decisions (partial and complete states) explored while solving a combinatorial problem.

---

## Terminology

| Term | Definition |
| :--- | :--- |
| **Problem State** | Each node in the tree, representing a partial tuple $(x_1, \dots, x_k)$. |
| **Solution State** | A problem state $(x_1, \dots, x_k)$ that satisfies all explicit constraints. |
| **Answer State** | A solution state that also satisfies all implicit constraints (a valid final answer). |
| **Live Node** | A generated node whose children have not yet all been explored. |
| **E-Node (Expansion Node)** | The live node currently being expanded. |
| **Dead Node** | A generated node that is either fully expanded or pruned by a bounding function. |

---

## Fixed-Tuple vs. Variable-Tuple Formulations

Depending on how choices are encoded, the same problem can produce two different state space trees:

1. **Fixed-Tuple Size:** Every solution has length $n$, e.g., $x = (x_1, x_2, \dots, x_n)$ where $x_i \in \{0, 1\}$ for Sum of Subsets. Every path from root to leaf has length $n$.
2. **Variable-Tuple Size:** Solutions may have differing lengths, e.g., storing indices of selected elements $\{i_1, i_2, \dots, i_r\}$.

---

## Example: Sum of Subsets State Space Tree

Given weights $W = \{5, 10, 12\}$ and target $M = 15$ (fixed-tuple $x_i \in \{0, 1\}$):

```text
                      (sum=0, rem=27)
                     /               \
            x1=1 (5,22)             x1=0 (0,22)
             /       \               /        \
     x2=1 (15,12)  x2=0 (5,12)  x2=1 (10,12)  x2=0 (0,12)
       [ANSWER!]      |             |            [PRUNED:
     {5, 10}       [PRUNED:      [PRUNED:       0+12 < 15]
                  5+12=17!=15]  10+12=22>15]
```

Notice how **two bounding rules** shrink the tree:
1. **Upper bound prune:** `currentSum + w[k] > M` (cannot reach $M$ by adding positive weight).
2. **Lower bound prune:** `currentSum + remainingSum < M` (even taking every remaining weight falls short of $M$).

---

## Traversal Order

- **Backtracking** traverses the state space tree in **Depth-First Search (DFS)** order, keeping only the current root-to-node path in memory ($O(\text{depth})$).
- **Branch and Bound** typically traverses using **Best-First (Least-Cost)** or **Breadth-First (FIFO)** order, storing active live nodes in a priority queue or queue.
