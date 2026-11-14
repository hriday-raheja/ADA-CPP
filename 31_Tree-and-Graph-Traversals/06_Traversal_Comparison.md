# Tree & Graph Traversal Comparison

| Traversal | Data Structure | Order | Time | Space |
|-----------|----------------|-------|------|-------|
| **Inorder** | Recursion / Stack | Left → Root → Right | `O(n)` | `O(h)` |
| **Preorder** | Recursion / Stack | Root → Left → Right | `O(n)` | `O(h)` |
| **Postorder** | Recursion / Stack | Left → Right → Root | `O(n)` | `O(h)` |
| **DFS** | Stack / Recursion | Deepest branch first | `O(V + E)` | `O(V)` |
| **BFS** | Queue | Level-by-level (shortest hops) | `O(V + E)` | `O(V)` |
