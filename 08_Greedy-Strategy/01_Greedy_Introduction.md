# Greedy Strategy Introduction

A **Greedy Algorithm** builds a solution piece-by-piece, always choosing the locally optimal option at each step in hopes of reaching a global optimum.

## Characteristics
- Makes irreversible choices without backtracking.
- Typically sorts candidates or uses a priority queue.
- Fast (`O(n log n)` or `O(E log V)`), though not always optimal unless two properties hold: **Greedy Choice Property** and **Optimal Substructure**.
