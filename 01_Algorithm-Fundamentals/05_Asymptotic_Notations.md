# Asymptotic Notations

Asymptotic notations describe the limiting behavior of a running time function $T(n)$ as input size $n \to \infty$, ignoring machine-dependent constant factors and lower-order terms.

## Formal Mathematical Definitions

### 1. Big-O Notation ($O$) — Asymptotic Upper Bound

$$O(g(n)) = \{ f(n) \mid \exists\, c > 0,\, n_0 \ge 1 \text{ such that } 0 \le f(n) \le c \cdot g(n)\ \forall\, n \ge n_0 \}$$

- Meaning: $f(n)$ grows **no faster than** $g(n)$ up to a constant factor for sufficiently large $n$.
- Example: $f(n) = 3n^2 + 5n + 2 \in O(n^2)$ with $c = 4, n_0 = 6$.

### 2. Big-Omega Notation ($\Omega$) — Asymptotic Lower Bound

$$\Omega(g(n)) = \{ f(n) \mid \exists\, c > 0,\, n_0 \ge 1 \text{ such that } 0 \le c \cdot g(n) \le f(n)\ \forall\, n \ge n_0 \}$$

- Meaning: $f(n)$ grows **at least as fast as** $g(n)$ for sufficiently large $n$.
- Example: $f(n) = 3n^2 + 5n + 2 \in \Omega(n^2)$ with $c = 3, n_0 = 1$.

### 3. Big-Theta Notation ($\Theta$) — Asymptotically Tight Bound

$$\Theta(g(n)) = \{ f(n) \mid \exists\, c_1, c_2 > 0,\, n_0 \ge 1 \text{ such that } 0 \le c_1 \cdot g(n) \le f(n) \le c_2 \cdot g(n)\ \forall\, n \ge n_0 \}$$

- Theorem: $f(n) \in \Theta(g(n))$ if and only if $f(n) \in O(g(n))$ **and** $f(n) \in \Omega(g(n))$.
- Example: $f(n) = 3n^2 + 5n + 2 \in \Theta(n^2)$ with $c_1 = 3, c_2 = 4, n_0 = 6$.

### 4. Little-o ($o$) and Little-omega ($\omega$) — Non-Tight Bounds

- $f(n) \in o(g(n)) \iff \lim_{n \to \infty} \frac{f(n)}{g(n)} = 0$ (strictly slower growth, e.g., $n \in o(n^2)$).
- $f(n) \in \omega(g(n)) \iff \lim_{n \to \infty} \frac{f(n)}{g(n)} = \infty$ (strictly faster growth, e.g., $n^2 \in \omega(n)$).

## Standard Hierarchy of Growth Rates

$$O(1) \prec O(\log \log n) \prec O(\log n) \prec O(\sqrt{n}) \prec O(n) \prec O(n \log n) \prec O(n^2) \prec O(n^3) \prec O(2^n) \prec O(n!)$$

## Comparison Table

| Notation | Analogy | Bound Type | Valid Statement Example |
| :--- | :--- | :--- | :--- |
| $f(n) = O(g(n))$ | $f \le g$ | Upper bound | $2n + 10 = O(n^2)$ (true, though not tight) |
| $f(n) = \Omega(g(n))$ | $f \ge g$ | Lower bound | $n^2 + n = \Omega(n)$ (true, though not tight) |
| $f(n) = \Theta(g(n))$ | $f = g$ | Tight bound | $5n \log n + n = \Theta(n \log n)$ |
| $f(n) = o(g(n))$ | $f < g$ | Strict upper bound | $n \log n = o(n^2)$ |
| $f(n) = \omega(g(n))$ | $f > g$ | Strict lower bound | $2^n = \omega(n^{10})$ |
