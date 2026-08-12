# Heap Sort Analysis

## Algorithm Overview

Heap Sort sorts an array of $n$ elements **in-place** in two phases:

1. **Build Max-Heap**: Transform the input array into a valid Max-Heap using Floyd's bottom-up procedure.
2. **Extract & Sift**: Repeat $n - 1$ times: swap the maximum element at index $0$ with the last element of the active heap, reduce heap size by $1$, and call `heapifyDown(0)`.

## Time Complexity Derivation

- **Phase 1 (`buildMaxHeap`)**: $\Theta(n)$.
- **Phase 2 ($n - 1$ extractions)**: At step $i$ (remaining heap size $k = n - i$), `heapifyDown` traverses at most $\lfloor \log_2 k \rfloor$ levels with at most $2$ comparisons per level:
  $$T_{\text{extract}}(n) = \sum_{k=2}^{n} O(\log k) = O\left(\log(n!)\right) = \Theta(n \log n)$$
  *(By Stirling's approximation, $\log_2(n!) = n \log_2 n - n \log_2 e + O(\log n) = \Theta(n \log n)$.)*

- **Total Time**:
  $$T(n) = \Theta(n) + \Theta(n \log n) = \Theta(n \log n)$$

| Case | Time Complexity | Notes |
| :--- | :--- | :--- |
| **Best Case** | $\Omega(n \log n)$ | Even on distinct sorted inputs, extractions sift down $\approx \log k$ levels (except all-equal arrays, which take $\Theta(n)$) |
| **Average Case** | $\Theta(n \log n)$ | Roughly $2n \log_2 n$ comparisons on random permutations |
| **Worst Case** | $O(n \log n)$ | Strict deterministic guarantee—no quadratic degradation |

## Space Complexity & Stability

- **Auxiliary Space**: $O(1)$ with iterative `heapifyDown` ($O(\log n)$ if recursive).
- **Stability**: **Not stable**. Swapping the root with distant elements at the end of the array can reverse the relative order of equal keys.
- **Cache Behavior**: Poorer spatial locality than Quick Sort or Merge Sort because parent/child jumps ($i \to 2i+1$) stride across memory.

## Comparison with Merge Sort and Quick Sort

| Criterion | Heap Sort | Merge Sort | Quick Sort |
| :--- | :--- | :--- | :--- |
| **Worst-Case Time** | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ |
| **Average-Case Time** | $\Theta(n \log n)$ | $\Theta(n \log n)$ | $\Theta(n \log n)$ |
| **Auxiliary Space** | $O(1)$ | $O(n)$ | $O(\log n)$ avg |
| **Stable** | No | Yes | No (standard) |
| **In-Place** | Yes | No | Yes |
