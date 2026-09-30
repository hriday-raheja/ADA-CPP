# Overlapping Subproblems

A recursive problem has **Overlapping Subproblems** when the same subproblem states are recomputed multiple times.

- **Example:** Naive Fibonacci `fib(5)` computes `fib(3)` twice, `fib(2)` three times, and `fib(1)` five times (`O(2^n)`). Caching reduces this to `O(n)`.
