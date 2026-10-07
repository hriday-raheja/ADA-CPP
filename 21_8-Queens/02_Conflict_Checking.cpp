// Topic: Conflict Checking in N-Queens
// Description: Compares O(N) scan vs O(1) bitmask/array conflict checking for N-Queens placement.

#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

// O(N) conflict check by scanning all previously placed rows
bool isSafeLinear(int row, int col, const vector<int>& board) {
    for (int r = 0; r < row; ++r) {
        if (board[r] == col || abs(r - row) == abs(board[r] - col)) {
            return false;
        }
    }
    return true;
}

// O(1) conflict check using column and diagonal occupancy arrays
// Main diagonal index: (row - col) + (N - 1) in [0, 2N - 2]
// Anti-diagonal index: (row + col) in [0, 2N - 2]
struct FastConflictChecker {
    int n;
    vector<bool> colUsed;
    vector<bool> mainDiagUsed;
    vector<bool> antiDiagUsed;

    explicit FastConflictChecker(int size)
        : n(size),
          colUsed(size, false),
          mainDiagUsed(2 * size - 1, false),
          antiDiagUsed(2 * size - 1, false) {}

    bool isSafe(int row, int col) const {
        return !colUsed[col] &&
               !mainDiagUsed[row - col + n - 1] &&
               !antiDiagUsed[row + col];
    }

    void place(int row, int col) {
        colUsed[col] = true;
        mainDiagUsed[row - col + n - 1] = true;
        antiDiagUsed[row + col] = true;
    }

    void remove(int row, int col) {
        colUsed[col] = false;
        mainDiagUsed[row - col + n - 1] = false;
        antiDiagUsed[row + col] = false;
    }
};

void countFast(int row, int n, FastConflictChecker& checker, long long& nodes, int& solutions) {
    ++nodes;
    if (row == n) {
        ++solutions;
        return;
    }
    for (int col = 0; col < n; ++col) {
        if (checker.isSafe(row, col)) {
            checker.place(row, col);
            countFast(row + 1, n, checker, nodes, solutions);
            checker.remove(row, col);
        }
    }
}

int main() {
    const int N = 8;
    // Partial board: Queens placed at (0,0), (1,4), (2,7)
    vector<int> partialBoard = {0, 4, 7, -1, -1, -1, -1, -1};
    FastConflictChecker checker(N);
    for (int r = 0; r < 3; ++r) {
        checker.place(r, partialBoard[r]);
    }

    cout << "=== N-Queens Conflict Checking Verification ===\n";
    cout << "Placed queens at: (0,0), (1,4), (2,7)\n";
    cout << "Testing all columns in row 3:\n";
    for (int c = 0; c < N; ++c) {
        bool safeLin = isSafeLinear(3, c, partialBoard);
        bool safeFast = checker.isSafe(3, c);
        cout << "  Col " << c << ": O(N) check = " << (safeLin ? "SAFE" : "CONFLICT")
             << ", O(1) check = " << (safeFast ? "SAFE" : "CONFLICT") << "\n";
    }

    FastConflictChecker fullChecker(N);
    long long nodes = 0;
    int solutions = 0;
    countFast(0, N, fullChecker, nodes, solutions);
    cout << "\nFull 8-Queens using O(1) checker: " << solutions
         << " solutions found across " << nodes << " recursive calls.\n";

    return 0;
}
