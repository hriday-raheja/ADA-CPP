# Binary Heap Analysis

## Definition and Structural Properties

A **binary heap** is a **complete binary tree** stored compactly in a 0-indexed array $A[0 \dots n-1]$ that satisfies the **heap-order invariant**:

- **Max-Heap**: $A[\text{parent}(i)] \ge A[i]$ for every $i \in [1, n-1]$.
- **Min-Heap**: $A[\text{parent}(i)] \le A[i]$ for every $i \in [1, n-1]$.

### Array Index Mapping (0-Based)

- $\text{parent}(i) = \lfloor (i - 1) / 2 \rfloor$
- $\text{left}(i) = 2i + 1$
- $\text{right}(i) = 2i + 2$
- **Height** of a heap with $n$ nodes: $h = \lfloor \log_2 n \rfloor$.
- **Leaf range**: indices $\lfloor n/2 \rfloor$ through $n - 1$.

## Core Operations & Complexity

| Operation | Mechanism | Time Complexity | Space |
| :--- | :--- | :--- | :--- |
| `peek()` (Max/Min) | Read $A[0]$ | $O(1)$ | $O(1)$ |
| `heapify(i)` (Sift-Down) | Restore heap invariant down height $h_i$ | $O(\log n)$ | $O(1)$ iterative / $O(\log n)$ recursive |
| `insert(x)` (Sift-Up) | Append at $A[n]$ and bubble up | $O(\log n)$ | $O(1)$ |
| `extractTop()` | Swap $A[0]$ with $A[n-1]$, pop, `heapify(0)` | $O(\log n)$ | $O(1)$ |
| `buildHeap()` (Floyd's Bottom-Up) | Call `heapify(i)` from $\lfloor n/2 \rfloor - 1$ down to $0$ | $\Theta(n)$ | $O(1)$ |

## Proof: Why Bottom-Up `buildHeap` Is $\Theta(n)$, Not $O(n \log n)$

In a heap of size $n$ and height $H = \lfloor \log_2 n \rfloor$, the number of nodes at height $h$ (measured upward from the leaves) is at most $\lceil n / 2^{h+1} \rceil$. Each node at height $h$ moves down at most $h$ levels during `heapify`:

$$T_{\text{build}}(n) \le \sum_{h=0}^{\lfloor \log_2 n \rfloor} \left\lceil \frac{n}{2^{h+1}} \right\rceil \cdot c h \le c n \sum_{h=0}^{\infty} \frac{h}{2^{h+1}}$$

Using the convergent infinite series $\sum_{h=0}^{\infty} \frac{h}{2^h} = 2$:

$$\sum_{h=0}^{\infty} \frac{h}{2^{h+1}} = \frac{1}{2} \sum_{h=0}^{\infty} \frac{h}{2^h} = 1 \implies T_{\text{build}}(n) = O(n)$$

Since every non-leaf node must be examined at least once, $T_{\text{build}}(n) = \Omega(n)$, yielding a tight bound of $\Theta(n)$.

## Top-Down Insertion vs. Bottom-Up Construction

- **Repeated Insertion**: Inserting $n$ elements one by one takes $\sum_{i=1}^n O(\log i) = \Theta(n \log n)$ in the worst case (e.g., sorted ascending input into a max-heap).
- **Floyd's Bottom-Up `buildHeap`**: Achieves linear $\Theta(n)$ time because most nodes sit near the leaves where `heapify` height $h$ is tiny.
