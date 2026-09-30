# Optimal Substructure in Dynamic Programming

A problem satisfies **Optimal Substructure** if an optimal solution to the overall problem can be constructed from optimal solutions to its subproblems.

- **Example (Shortest Path):** If `u -> ... -> x -> ... -> v` is a shortest path from `u` to `v`, then `u -> ... -> x` is a shortest path from `u` to `x`.
