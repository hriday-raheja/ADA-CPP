// Topic: Strassen's Matrix Multiplication
// Description: Multiplies 2x2 matrices using 7 multiplications instead of 8 (recursive block form).
#include <iostream>
#include <vector>
using namespace std;

using Mat = vector<vector<int>>;

Mat add(const Mat& A, const Mat& B, int s = 1) {
    int n = static_cast<int>(A.size());
    Mat R(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            R[i][j] = A[i][j] + s * B[i][j];
    return R;
}

Mat strassen(const Mat& A, const Mat& B) {
    int n = static_cast<int>(A.size());
    if (n == 1) return {{A[0][0] * B[0][0]}};
    int m = n / 2;
    Mat A11(m, vector<int>(m)), A12(m, vector<int>(m)), A21(m, vector<int>(m)), A22(m, vector<int>(m));
    Mat B11(m, vector<int>(m)), B12(m, vector<int>(m)), B21(m, vector<int>(m)), B22(m, vector<int>(m));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j) {
            A11[i][j] = A[i][j]; A12[i][j] = A[i][j + m];
            A21[i][j] = A[i + m][j]; A22[i][j] = A[i + m][j + m];
            B11[i][j] = B[i][j]; B12[i][j] = B[i][j + m];
            B21[i][j] = B[i + m][j]; B22[i][j] = B[i + m][j + m];
        }
    Mat M1 = strassen(add(A11, A22), add(B11, B22));
    Mat M2 = strassen(add(A21, A22), B11);
    Mat M3 = strassen(A11, add(B12, B22, -1));
    Mat M4 = strassen(A22, add(B21, B11, -1));
    Mat M5 = strassen(add(A11, A12), B22);
    Mat M6 = strassen(add(A21, A11, -1), add(B11, B12));
    Mat M7 = strassen(add(A12, A22, -1), add(B21, B22));

    Mat C11 = add(add(add(M1, M4), M5, -1), M7);
    Mat C12 = add(M3, M5);
    Mat C21 = add(M2, M4);
    Mat C22 = add(add(add(M1, M2, -1), M3), M6);

    Mat C(n, vector<int>(n));
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j) {
            C[i][j] = C11[i][j]; C[i][j + m] = C12[i][j];
            C[i + m][j] = C21[i][j]; C[i + m][j + m] = C22[i][j];
        }
    return C;
}

int main() {
    Mat A = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 1, 2, 3}, {4, 5, 6, 7}};
    Mat B = {{1, 0, 2, 1}, {0, 1, 1, 0}, {2, 1, 0, 1}, {1, 2, 1, 0}};
    Mat C = strassen(A, B);
    for (const auto& r : C) {
        for (int v : r) cout << v << " ";
        cout << endl;
    }
    return 0;
}
