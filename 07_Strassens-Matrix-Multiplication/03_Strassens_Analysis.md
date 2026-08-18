# Strassen's Matrix Multiplication Analysis

- **Standard Divide & Conquer:** 8 recursive multiplications → `T(n) = 8T(n/2) + O(n^2) = O(n^3)`
- **Strassen's Method:** Reduces recursive submatrix multiplications from **8 to 7** at the cost of 18 matrix additions/subtractions.
- **Recurrence:** `T(n) = 7T(n/2) + Theta(n^2)`
- **Time Complexity:** `Theta(n^(log2 7)) ≈ Theta(n^2.8074)`
