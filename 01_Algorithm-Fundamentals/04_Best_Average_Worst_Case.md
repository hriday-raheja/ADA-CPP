# Best, Average, and Worst-Case Analysis

Because two inputs of the same size $n$ can cause an algorithm to execute vastly different numbers of steps, complexity is analyzed across three standard regimes.

## Definitions

Let $I_n$ be the set of all valid inputs of size $n$, and let $T(x)$ denote the number of basic operations executed on input $x \in I_n$:

1. **Best-Case Complexity ($T_{\text{best}}(n)$)**:
   $$T_{\text{best}}(n) = \min_{x \in I_n} T(x)$$
   The minimum time required across all inputs of size $n$. Useful for understanding optimal conditions, though rarely sufficient for guarantees.

2. **Worst-Case Complexity ($T_{\text{worst}}(n)$)**:
   $$T_{\text{worst}}(n) = \max_{x \in I_n} T(x)$$
   The maximum time required for *any* input of size $n$. Provides a strict upper-bound guarantee critical for real-time and safety-critical systems.

3. **Average-Case Complexity ($T_{\text{avg}}(n)$)**:
   $$T_{\text{avg}}(n) = \sum_{x \in I_n} P(x) \cdot T(x)$$
   The expected running time under an assumed probability distribution $P(x)$ over inputs (often uniform distribution).

## Comparison Across Classic Algorithms

| Algorithm | Best Case | Average Case | Worst Case | Primary Cause of Variation |
| :--- | :--- | :--- | :--- | :--- |
| **Linear Search** | $\Omega(1)$ | $\Theta(n)$ | $O(n)$ | Target at index $0$ vs. absent / last index |
| **Binary Search** | $\Omega(1)$ | $\Theta(\log n)$ | $O(\log n)$ | Target at initial midpoint vs. leaf level |
| **Insertion Sort** | $\Omega(n)$ | $\Theta(n^2)$ | $O(n^2)$ | Already sorted vs. reverse-sorted input |
| **Merge Sort** | $\Omega(n \log n)$ | $\Theta(n \log n)$ | $O(n \log n)$ | Always halves and merges all elements |
| **Quick Sort (Lomuto/Last Pivot)** | $\Omega(n \log n)$ | $\Theta(n \log n)$ | $O(n^2)$ | Balanced partitions vs. sorted/degenerate splits |
| **Heap Sort** | $\Omega(n \log n)$ | $\Theta(n \log n)$ | $O(n \log n)$ | Heapify depth remains bounded by $\lfloor \log_2 n \rfloor$ |

## Worked Example: Linear Search Average-Case Derivation

Suppose a distinct key $k$ is guaranteed to exist in an array of $n$ elements, each position equally likely with probability $1/n$:

$$T_{\text{avg}}(n) = \sum_{i=1}^{n} \frac{1}{n} \cdot i = \frac{1}{n} \cdot \frac{n(n+1)}{2} = \frac{n+1}{2} = \Theta(n)$$

## Important Distinction

Do **not** confuse **case analysis** (Best/Average/Worst) with **asymptotic notations** ($\Omega$/$\Theta$/$O$). Every case can itself be bounded with $O$, $\Omega$, or $\Theta$ (e.g., Quick Sort's worst-case time is $\Theta(n^2)$, while its best-case time is $\Theta(n \log n)$).
