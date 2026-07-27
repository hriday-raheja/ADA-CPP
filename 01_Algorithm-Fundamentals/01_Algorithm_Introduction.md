# Introduction to Algorithms

## What Is an Algorithm?

An **algorithm** is a finite, well-defined sequence of unambiguous computational steps that transforms a valid set of inputs into the desired output. Algorithm Design and Analysis (ADA) studies how to design correct algorithms and measure the computational resources they consume as input size grows.

## Essential Properties of an Algorithm

Every valid algorithm must satisfy five classic properties (often attributed to Donald Knuth):

1. **Input**: Zero or more quantities are externally supplied before or during execution.
2. **Output**: At least one quantity is produced that bears a specified relation to the inputs.
3. **Definiteness**: Every instruction is clear, exact, and unambiguous.
4. **Finiteness**: The algorithm must terminate after a finite number of steps for all valid inputs.
5. **Effectiveness**: Each operation must be basic enough to be performed exactly in a finite amount of time.

## A Priori Analysis vs. A Posteriori Testing

| Aspect | A Priori Analysis | A Posteriori Testing |
| :--- | :--- | :--- |
| **When Performed** | Before implementation / execution | After implementing and running the program |
| **Machine Dependence** | Independent of hardware, OS, and compiler | Dependent on CPU, RAM, compiler, and load |
| **Measurement Unit** | Asymptotic step count as a function of $n$ | Wall-clock time (ms/s) and memory bytes |
| **Scalability Insight** | Predicts behavior for arbitrarily large $n$ | Limited to tested benchmark inputs |

## Phases of Algorithm Design and Analysis

1. **Problem Specification**: Define valid input domains and required output invariants.
2. **Algorithm Design**: Choose a paradigm (Divide and Conquer, Greedy, Dynamic Programming, Backtracking, Branch and Bound).
3. **Proof of Correctness**: Establish loop invariants, base cases, and inductive steps (or exchange arguments).
4. **Complexity Analysis**: Derive time $T(n)$ and space $S(n)$ functions and express them using asymptotic notation ($O$, $\Omega$, $\Theta$).
5. **Implementation & Profiling**: Translate into code (e.g., C++17) and verify against edge cases and performance targets.

## Classic Algorithm Paradigms Covered in ADA

- **Divide and Conquer**: Split into independent subproblems, solve recursively, and combine (Binary Search, Merge Sort, Quick Sort, Strassen's Multiplication).
- **Greedy Strategy**: Make a locally optimal choice at each step when greedy-choice and optimal-substructure properties hold (Huffman Coding, Kruskal, Prim, Fractional Knapsack, Dijkstra).
- **Dynamic Programming**: Solve overlapping subproblems bottom-up or with memoization (0/1 Knapsack, Multistage Graph, Floyd-Warshall).
- **Backtracking & Branch and Bound**: Systematically explore and prune state-space trees for NP-hard combinatorial problems (N-Queens, Hamiltonian Cycle, TSP).

## Summary

- Correctness always precedes optimization.
- Asymptotic growth rate matters far more than constant hardware factors once input size $n$ becomes large.
