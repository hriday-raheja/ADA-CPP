// Topic: Standard Matrix Multiplication
// Description: Multiplies two square matrices in O(n^3) time.
#include <iostream>
#include <vector>
using namespace std;

using Mat = vector<vector<int>>;

Mat multiply(const Mat& A, const Mat& B) {
    int n = static_cast<int>(A.size());
    Mat C(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

int main() {
    Mat A = {{1, 2}, {3, 4}}, B = {{5, 6}, {7, 8}};
    Mat C = multiply(A, B);
    for (const auto& row : C) {
        for (int v : row) cout << v << " ";
        cout << endl;
    }
    return 0;
}
