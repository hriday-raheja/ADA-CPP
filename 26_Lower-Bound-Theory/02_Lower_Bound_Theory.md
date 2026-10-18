# Lower Bound Theory

To prove **non-trivial lower bounds** (tighter than simple I/O counting), algorithm theory uses several formal proof techniques relative to a well-defined **model of computation** (such as the comparison tree model or algebraic decision tree model).

---

## Major Proof Techniques

### 1. Information-Theoretic (Decision Tree) Method
A comparison-based algorithm can be modeled as a binary **decision tree** where:
- Each internal node performs one binary comparison ($a_i \le a_j$).
- Each leaf corresponds to one possible outcome.

If there are $L$ distinct valid outcomes, a binary tree of height $h$ has at most $2^h$ leaves:
$$2^h \ge L \implies h \ge \lceil \log_2 L \rceil$$

### 2. Adversary Arguments
An **adversary** constructs input values dynamically in response to the algorithm's queries, remaining consistent with previous answers while forcing the algorithm to make as many queries as possible before uniquely determining the answer.
- **Example (Finding Max & Min simultaneously):** An adversary forces at least $\lceil \frac{3n}{2} \rceil - 2$ comparisons.

### 3. Problem Reduction
If problem $A$ reduces to problem $B$ in $T(n)$ time (where $T(n)$ is smaller than $A$'s lower bound $L_A(n)$), then $B$ must also have lower bound $\Omega(L_A(n))$.
- **Example (Element Uniqueness $\to$ Closest Pair):** Any algebraic decision-tree algorithm for Closest Pair requires $\Omega(n \log n)$ steps because Element Uniqueness reduces to it in $O(n)$ time.

---

## Classic Non-Trivial Lower Bounds

| Problem | Computational Model | Tight Lower Bound | Matching Optimal Algorithm |
| :--- | :--- | :--- | :--- |
| **Comparison Search (Sorted)** | Comparison Tree | $\Omega(\log n)$ | Binary Search ($O(\log n)$) |
| **Comparison Sorting** | Comparison Tree | $\Omega(n \log n)$ | Merge Sort / Heap Sort ($O(n \log n)$) |
| **Merging Two Sorted Arrays ($n$ each)** | Comparison Tree | $2n - 1$ comparisons | Standard Two-Pointer Merge |
| **Simultaneous Min & Max** | Comparison Model | $\lceil 3n/2 \rceil - 2$ | Tournament / Pairwise Comparison |
| **Convex Hull (2D)** | Algebraic Decision Tree | $\Omega(n \log n)$ | Graham Scan / Andrew's Monotone Chain |
