# Introduction to Lower Bound Theory

While **upper bounds** ($O(\cdot)$) tell us how fast a *specific algorithm* runs, **Lower Bound Theory** establishes the **fundamental difficulty of a problem itself**—the minimum number of operations that *any* algorithm in a given computational model must perform in the worst (or average) case.

---

## Why Lower Bounds Matter

1. **Proving Optimality:** If an algorithm runs in $O(n \log n)$ and the problem has an $\Omega(n \log n)$ lower bound, we know no asymptotically faster algorithm can exist under that model (e.g., Merge Sort / Heap Sort for comparison sorting).
2. **Preventing Futile Search:** Avoids wasting effort trying to beat mathematically impossible barriers without changing the model (e.g., switching from comparison sorting to Radix Sort).
3. **Classifying Hardness:** Separates problems solvable in $O(n)$, $O(n \log n)$, $O(n^2)$, or exponential time.

---

## Trivial Lower Bounds

A **trivial lower bound** comes simply from counting the minimum inputs that must be read or outputs that must be produced:
- **Searching an unsorted array of $n$ elements:** $\Omega(n)$ (must inspect all elements in the worst case).
- **Matrix Multiplication ($n \times n$):** $\Omega(n^2)$ (must read $2n^2$ inputs and write $n^2$ outputs).
- **Generating all permutations of $n$ items:** $\Omega(n!)$ (output size is $n!$).

Trivial lower bounds are easy to obtain, but they are often **not tight** (for instance, comparison sorting has a trivial lower bound of $\Omega(n)$, whereas its true tight lower bound is $\Omega(n \log n)$).
