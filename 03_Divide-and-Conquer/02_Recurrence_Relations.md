# Solving Recurrence Relations

## Common Methods
1. **Substitution Method:** Guess the asymptotic bound and prove via mathematical induction.
2. **Recursion Tree Method:** Expand levels of recursion and sum per-level work.
3. **Master Theorem:** For `T(n) = a T(n / b) + f(n)` (`a >= 1`, `b > 1`):
   - Case 1: If `f(n) = O(n^(log_b(a) - eps))`, then `T(n) = Theta(n^log_b(a))`.
   - Case 2: If `f(n) = Theta(n^log_b(a))`, then `T(n) = Theta(n^log_b(a) * log n)`.
   - Case 3: If `f(n) = Omega(n^(log_b(a) + eps))` + regularity, then `T(n) = Theta(f(n))`.
