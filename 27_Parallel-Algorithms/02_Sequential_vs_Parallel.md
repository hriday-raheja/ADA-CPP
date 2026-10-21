# Sequential vs Parallel Execution

| Aspect | Sequential Algorithm | Parallel Algorithm |
|--------|----------------------|--------------------|
| **Execution** | Single instruction stream | Multiple concurrent streams |
| **Bottleneck** | Total operations `T(n)` | Critical path span + synchronization overhead |
| **Memory** | Single shared address space | Shared memory (threads) or message passing |
| **Determinism** | Always deterministic | Requires synchronization to avoid race conditions |
