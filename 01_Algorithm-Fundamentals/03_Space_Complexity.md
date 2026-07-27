# Space Complexity

## Definition

**Space complexity** $S(n)$ is the total amount of memory an algorithm requires to run to completion as a function of input size $n$. It consists of two components:

$$S(n) = c + S_p(n)$$

- **Fixed Space ($c$)**: Memory independent of input characteristics—instructions, fixed-size variables, and constants.
- **Variable / Auxiliary Space ($S_p(n)$)**: Memory dependent on the specific problem instance—dynamically allocated arrays, hash tables, and the recursion call stack.

> In practice, **auxiliary space** refers specifically to the *extra* temporary memory used by an algorithm excluding the space taken by the input itself.

## Common Space Complexity Classes

| Complexity | Description | Typical Examples |
| :--- | :--- | :--- |
| $O(1)$ | In-place; constant extra variables only | Iterative Binary Search, Heap Sort, Insertion Sort |
| $O(\log n)$ | Balanced recursion stack depth | Recursive Binary Search, Quick Sort (average stack) |
| $O(n)$ | Linear extra buffer or recursion depth | Merge Sort auxiliary array, DFS/BFS visited array |
| $O(n^2)$ | 2D table / matrix storage | Floyd-Warshall distance matrix, Adjacency Matrix |

## Recursive Call Stack Overhead

Even when a recursive algorithm allocates no heap arrays, every active stack frame stores local variables, parameters, and a return address:

- **Factorial / Linear Recursion** `fact(n)`: $n$ nested frames $\implies O(n)$ auxiliary space.
- **Binary Search** `bsearch(arr, l, r)`: halves range each call $\implies O(\log n)$ auxiliary space.
- **Merge Sort**: uses an $O(n)$ temporary merge array plus $O(\log n)$ stack frames $\implies O(n)$ total auxiliary space.

## In-Place vs. Out-of-Place Algorithms

- **In-place**: Modifies input directly using $O(1)$ or $O(\log n)$ extra memory (e.g., Heap Sort, Partitioning in Quick Sort).
- **Out-of-place**: Allocates new structures proportional to $n$ (e.g., standard Merge Sort, Counting Sort).

## Time–Space Trade-Off

Algorithms often exchange extra memory for faster runtime:

- **Memoization / DP Tables**: Store subproblem results in $O(n)$ or $O(nW)$ space to reduce exponential $O(2^n)$ recursion to polynomial time.
- **Hashing**: Uses $O(n)$ table space to achieve $O(1)$ average-case lookup instead of $O(n)$ linear scan.
- **Space-Optimized DP**: Rolling 1D arrays reduce 2D $O(nW)$ tables (e.g., 0/1 Knapsack) down to $O(W)$ auxiliary space when only the optimal value is needed.
