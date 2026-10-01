# Dynamic Programming vs Greedy

| Aspect | Greedy | Dynamic Programming |
|--------|--------|---------------------|
| **Decision Style** | Makes locally best choice without looking back | Evaluates all subproblem choices and picks global best |
| **Subproblem Reuse** | Solves only 1 branch | Solves all overlapping subproblems |
| **Speed** | Usually faster (`O(n log n)`) | Usually `O(n^2)` or `O(n * W)` |
| **Classic Example** | Fractional Knapsack, Prim, Kruskal | 0/1 Knapsack, Floyd-Warshall, LCS |
