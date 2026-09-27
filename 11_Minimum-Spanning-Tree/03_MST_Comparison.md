# Prim's vs Kruskal's Algorithm

| Feature | Prim's Algorithm | Kruskal's Algorithm |
|---------|------------------|---------------------|
| **Approach** | Vertex-centric (grows one connected tree) | Edge-centric (merges forest of trees) |
| **Time Complexity** | `O((V + E) log V)` with binary heap | `O(E log E)` sorting + DSU |
| **Best Suited For** | **Dense graphs** | **Sparse graphs** |
| **Auxiliary Data Structure** | Priority Queue | Disjoint Set Union (Union-Find) |
