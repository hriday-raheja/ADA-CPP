# B-Tree Properties (Order `m`)

A **B-Tree** of order `m` (minimum degree `t = ceil(m / 2)`) is a disk-optimized balanced search tree:
1. Every node has at most `m` children and `m - 1` keys.
2. Every non-root internal node has at least `ceil(m / 2)` children.
3. The root has at least 2 children if it is not a leaf.
4. All leaves appear at the exact same level.
5. Keys inside each node are sorted in ascending order.
