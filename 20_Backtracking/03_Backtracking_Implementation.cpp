// Topic: Backtracking Implementation (Sum of Subsets)
// Description: Finds all subsets of a positive sorted set that sum to a target M with pruning.

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

void sumOfSubsets(int idx, int currentSum, int remainingSum, int target,
                  const vector<int>& weights, vector<int>& chosen,
                  int& nodesVisited, int& solutionCount) {
    ++nodesVisited;

    if (currentSum == target) {
        ++solutionCount;
        cout << "  Solution " << solutionCount << ": { ";
        for (int val : chosen) {
            cout << val << " ";
        }
        cout << "}\n";
        return;
    }

    if (idx >= static_cast<int>(weights.size())) {
        return;
    }

    // Pruning check: even taking all remaining weights cannot reach target
    if (currentSum + remainingSum < target) {
        return;
    }

    // Branch 1: Include weights[idx] if it does not exceed target
    if (currentSum + weights[idx] <= target) {
        chosen.push_back(weights[idx]);
        sumOfSubsets(idx + 1, currentSum + weights[idx],
                     remainingSum - weights[idx], target,
                     weights, chosen, nodesVisited, solutionCount);
        chosen.pop_back(); // Backtrack
    }

    // Branch 2: Exclude weights[idx] if remaining elements can still reach target
    if (currentSum + (remainingSum - weights[idx]) >= target) {
        sumOfSubsets(idx + 1, currentSum,
                     remainingSum - weights[idx], target,
                     weights, chosen, nodesVisited, solutionCount);
    }
}

int main() {
    vector<int> weights = {5, 10, 12, 13, 15, 18};
    int target = 30;

    sort(weights.begin(), weights.end());
    int totalSum = accumulate(weights.begin(), weights.end(), 0);

    vector<int> chosen;
    int nodesVisited = 0;
    int solutionCount = 0;

    cout << "=== Backtracking: Sum of Subsets ===\n";
    cout << "Weights: { 5, 10, 12, 13, 15, 18 }, Target M = " << target << "\n\n";

    sumOfSubsets(0, 0, totalSum, target, weights, chosen, nodesVisited, solutionCount);

    cout << "\nTotal Solutions Found: " << solutionCount << "\n";
    cout << "State Space Tree Nodes Visited: " << nodesVisited << " (out of "
         << (1 << weights.size()) << " leaves in brute force)\n";

    return 0;
}
