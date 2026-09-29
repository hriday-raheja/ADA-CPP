# Dijkstra's Algorithm Analysis

- **Time Complexity:** `O((V + E) log V)` with a binary min-heap (`std::priority_queue`).
- **Space Complexity:** `O(V + E)` for adjacency list and distance array.
- **Limitation:** Does **not** work reliably with negative edge weights (use Bellman-Ford for negative weights).
