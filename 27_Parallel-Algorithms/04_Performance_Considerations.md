# Parallel Performance Considerations

- **Amdahl's Law:** If fraction `s` of a program is strictly sequential, maximum speedup is bounded by `1 / (s + (1 - s) / p)`.
- **Synchronization Overhead:** Locks/mutexes and false sharing can degrade multi-core scaling.
- **Load Balancing:** Uneven work distribution leaves cores idle waiting at barriers.
