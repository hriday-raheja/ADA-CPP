// Topic: 8-Queens Problem using Backtracking
// Description: Finds all 92 valid placements of 8 queens on an 8x8 chessboard and displays the first solution.

#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

bool isSafe(int row, int col, const vector<int>& board) {
    for (int prevRow = 0; prevRow < row; ++prevRow) {
        int prevCol = board[prevRow];
        // Same column or same diagonal (|row - prevRow| == |col - prevCol|)
        if (prevCol == col || abs(row - prevRow) == abs(col - prevCol)) {
            return false;
        }
    }
    return true;
}

void printBoard(const vector<int>& board) {
    int n = static_cast<int>(board.size());
    for (int r = 0; r < n; ++r) {
        cout << "  ";
        for (int c = 0; c < n; ++c) {
            cout << (board[r] == c ? "Q " : ". ");
        }
        cout << "\n";
    }
}

void solveNQueens(int row, int n, vector<int>& board,
                  int& solutionCount, vector<int>& firstSolution) {
    if (row == n) {
        ++solutionCount;
        if (solutionCount == 1) {
            firstSolution = board;
        }
        return;
    }

    for (int col = 0; col < n; ++col) {
        if (isSafe(row, col, board)) {
            board[row] = col;
            solveNQueens(row + 1, n, board, solutionCount, firstSolution);
            board[row] = -1; // Backtrack
        }
    }
}

int main() {
    const int N = 8;
    vector<int> board(N, -1);
    vector<int> firstSolution;
    int solutionCount = 0;

    solveNQueens(0, N, board, solutionCount, firstSolution);

    cout << "=== 8-Queens Problem (Backtracking) ===\n";
    cout << "Total distinct solutions for 8x8 board: " << solutionCount << "\n\n";
    cout << "First valid board configuration:\n";
    printBoard(firstSolution);

    cout << "\nColumn indices (0-based per row): [ ";
    for (int col : firstSolution) {
        cout << col << " ";
    }
    cout << "]\n";

    return 0;
}
