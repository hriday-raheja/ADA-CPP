// Topic: Travelling Salesman Problem using Least-Cost Branch and Bound
// Description: Solves TSP using reduced cost matrices and a min-heap priority queue to prune suboptimal tours.

#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

const int INF = 1e9;

struct Node {
    vector<vector<int>> reducedMatrix;
    vector<int> path;
    int cost;       // Lower bound at this node
    int vertex;     // Current city
    int level;      // Number of edges taken so far

    bool operator>(const Node& other) const {
        return cost > other.cost;
    }
};

int reduceMatrix(vector<vector<int>>& mat) {
    int n = static_cast<int>(mat.size());
    int reduction = 0;

    for (int i = 0; i < n; ++i) {
        int rMin = INF;
        for (int j = 0; j < n; ++j) {
            rMin = min(rMin, mat[i][j]);
        }
        if (rMin < INF / 2 && rMin > 0) {
            reduction += rMin;
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] < INF / 2) mat[i][j] -= rMin;
            }
        }
    }

    for (int j = 0; j < n; ++j) {
        int cMin = INF;
        for (int i = 0; i < n; ++i) {
            cMin = min(cMin, mat[i][j]);
        }
        if (cMin < INF / 2 && cMin > 0) {
            reduction += cMin;
            for (int i = 0; i < n; ++i) {
                if (mat[i][j] < INF / 2) mat[i][j] -= cMin;
            }
        }
    }
    return reduction;
}

Node createChild(const Node& parent, int nextVertex) {
    int n = static_cast<int>(parent.reducedMatrix.size());
    Node child;
    child.reducedMatrix = parent.reducedMatrix;
    child.path = parent.path;
    child.path.push_back(nextVertex);
    child.vertex = nextVertex;
    child.level = parent.level + 1;

    int u = parent.vertex;
    int edgeCost = parent.reducedMatrix[u][nextVertex];

    // Cross out row u, column nextVertex, and forbid subtour back to start (0) before completing tour
    for (int k = 0; k < n; ++k) {
        child.reducedMatrix[u][k] = INF;
        child.reducedMatrix[k][nextVertex] = INF;
    }
    child.reducedMatrix[nextVertex][0] = INF;

    int reduction = reduceMatrix(child.reducedMatrix);
    child.cost = parent.cost + edgeCost + reduction;
    return child;
}

int main() {
    vector<vector<int>> costMatrix = {
        {INF, 20,  30,  10,  11},
        {15,  INF, 16,  4,   2},
        {3,   5,   INF, 2,   4},
        {19,  6,   18,  INF, 3},
        {16,  4,   7,   16,  INF}
    };
    int n = static_cast<int>(costMatrix.size());

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    Node root;
    root.reducedMatrix = costMatrix;
    root.path = {0};
    root.vertex = 0;
    root.level = 0;
    root.cost = reduceMatrix(root.reducedMatrix);

    pq.push(root);

    int bestCost = INF;
    vector<int> bestPath;
    int nodesExpanded = 0;

    while (!pq.empty()) {
        Node current = pq.top();
        pq.pop();

        if (current.cost >= bestCost) {
            continue; // Prune
        }
        ++nodesExpanded;

        if (current.level == n - 1) {
            // Complete the cycle by returning to city 0
            int finalCost = current.cost;
            // Verify direct edge cost from original matrix
            int tourSum = 0;
            for (int i = 0; i < n - 1; ++i) {
                tourSum += costMatrix[current.path[i]][current.path[i + 1]];
            }
            tourSum += costMatrix[current.vertex][0];

            if (tourSum < bestCost) {
                bestCost = tourSum;
                bestPath = current.path;
                bestPath.push_back(0);
            }
            (void)finalCost;
            continue;
        }

        for (int next = 0; next < n; ++next) {
            if (current.reducedMatrix[current.vertex][next] < INF / 2) {
                Node child = createChild(current, next);
                if (child.cost < bestCost) {
                    pq.push(child);
                }
            }
        }
    }

    cout << "=== TSP using Least-Cost Branch and Bound ===\n";
    cout << "Minimum Tour Cost: " << bestCost << "\n";
    cout << "Optimal Tour: ";
    for (size_t i = 0; i < bestPath.size(); ++i) {
        cout << bestPath[i] << (i + 1 < bestPath.size() ? " -> " : "");
    }
    cout << "\nNodes Expanded: " << nodesExpanded << "\n";

    return 0;
}
