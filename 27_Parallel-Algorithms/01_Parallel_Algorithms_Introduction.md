# Parallel Algorithms Introduction

**Parallel Algorithms** divide computation across multiple processing units (CPU cores, GPUs, or distributed nodes) to execute steps concurrently.

## Key Concepts
- **Work (`W`):** Total operations performed across all processors.
- **Span / Depth (`D`):** Longest chain of sequential dependencies (critical path).
- **Speedup (`S_p`):** `T_1 / T_p` (sequential time divided by `p`-processor time).
