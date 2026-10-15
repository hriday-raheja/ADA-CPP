// Topic: Cost Matrix Reduction for TSP
// Description: Demonstrates row and column reduction of a TSP cost matrix to compute its lower bound.

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

void printMatrix(const vector<vector<int>>& mat) {
    for (const auto& row : mat) {
        cout << "  ";
        for (int val : row) {
            if (val >= INF / 2) {
                cout << setw(5) << "INF";
            } else {
                cout << setw(5) << val;
            }
        }
        cout << "\n";
    }
}

int reduceMatrix(vector<vector<int>>& mat) {
    int n = static_cast<int>(mat.size());
    int reductionCost = 0;

    // Step 1: Row reduction
    for (int i = 0; i < n; ++i) {
        int rowMin = INF;
        for (int j = 0; j < n; ++j) {
            rowMin = min(rowMin, mat[i][j]);
        }
        if (rowMin < INF / 2 && rowMin > 0) {
            reductionCost += rowMin;
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] < INF / 2) {
                    mat[i][j] -= rowMin;
                }
            }
        }
    }

    // Step 2: Column reduction
    for (int j = 0; j < n; ++j) {
        int colMin = INF;
        for (int i = 0; i < n; ++i) {
            colMin = min(colMin, mat[i][j]);
        }
        if (colMin < INF / 2 && colMin > 0) {
            reductionCost += colMin;
            for (int i = 0; i < n; ++i) {
                if (mat[i][j] < INF / 2) {
                    mat[i][j] -= colMin;
                }
            }
        }
    }

    return reductionCost;
}

int main() {
    vector<vector<int>> cost = {
        {INF, 20,  30,  10,  11},
        {15,  INF, 16,  4,   2},
        {3,   5,   INF, 2,   4},
        {19,  6,   18,  INF, 3},
        {16,  4,   7,   16,  INF}
    };

    cout << "=== TSP Cost Matrix Reduction ===\n";
    cout << "Initial Cost Matrix:\n";
    printMatrix(cost);

    int initialLowerBound = reduceMatrix(cost);

    cout << "\nReduced Cost Matrix (every row & column has at least one 0):\n";
    printMatrix(cost);
    cout << "\nTotal Reduction Cost (Initial Lower Bound): " << initialLowerBound << "\n";

    return 0;
}
