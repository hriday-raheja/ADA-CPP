# Huffman Coding Analysis

- **Time Complexity:** `O(n log n)` where `n` is the number of distinct symbols (min-heap construction + `n - 1` merges).
- **Space Complexity:** `O(n)` for the Huffman tree and code table.
- **Optimality:** Produces minimum average weighted path length among all prefix-free binary codes.
