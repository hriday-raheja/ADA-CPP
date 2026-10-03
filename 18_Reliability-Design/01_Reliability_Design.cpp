// Topic: Reliability Design (Dynamic Programming)
// Description: Maximizes total system reliability of series-connected stages under a fixed budget using DP.

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

struct State {
    double reliability;
    double cost;
    int copies;
    int prevIdx;
};

int main() {
    // 3 stages in series with component reliability r_i and unit cost c_i
    vector<double> r = {0.9, 0.8, 0.5};
    vector<double> c = {30.0, 15.0, 20.0};
    double budget = 105.0;
    int n = static_cast<int>(r.size());

    // Compute maximum possible copies u_i for each stage while leaving at least 1 copy for all other stages
    double minAll = 0.0;
    for (double cost : c) {
        minAll += cost;
    }

    if (budget < minAll) {
        cout << "Budget is insufficient to buy at least one device per stage.\n";
        return 0;
    }

    vector<int> upperBound(n);
    for (int i = 0; i < n; ++i) {
        double remaining = budget - (minAll - c[i]);
        upperBound[i] = static_cast<int>(floor(remaining / c[i]));
    }

    // S[i] stores Pareto-optimal (reliability, cost) states after stage i
    vector<vector<State>> S(n + 1);
    S[0].push_back({1.0, 0.0, 0, -1});

    for (int i = 1; i <= n; ++i) {
        vector<State> candidates;
        double stageBaseCost = c[i - 1];
        double stageRel = r[i - 1];

        for (int idx = 0; idx < static_cast<int>(S[i - 1].size()); ++idx) {
            const State& prev = S[i - 1][idx];
            for (int m = 1; m <= upperBound[i - 1]; ++m) {
                double newCost = prev.cost + m * stageBaseCost;
                // Reserve minimum cost for remaining stages (i+1 .. n)
                double minRemaining = 0.0;
                for (int k = i; k < n; ++k) {
                    minRemaining += c[k];
                }
                if (newCost + minRemaining > budget + 1e-9) {
                    break;
                }
                double stageSuccess = 1.0 - pow(1.0 - stageRel, m);
                double newRel = prev.reliability * stageSuccess;
                candidates.push_back({newRel, newCost, m, idx});
            }
        }

        // Purge dominated states: if state A has cost <= B.cost and reliability >= B.reliability, B is dominated
        vector<State> filtered;
        for (size_t a = 0; a < candidates.size(); ++a) {
            bool dominated = false;
            for (size_t b = 0; b < candidates.size(); ++b) {
                if (a == b) continue;
                bool betterOrEqualCost = candidates[b].cost <= candidates[a].cost + 1e-9;
                bool betterOrEqualRel = candidates[b].reliability >= candidates[a].reliability - 1e-12;
                bool strictlyBetter = (candidates[b].cost < candidates[a].cost - 1e-9) ||
                                      (candidates[b].reliability > candidates[a].reliability + 1e-12) ||
                                      (b < a && fabs(candidates[b].cost - candidates[a].cost) < 1e-9 &&
                                       fabs(candidates[b].reliability - candidates[a].reliability) < 1e-12);
                if (betterOrEqualCost && betterOrEqualRel && strictlyBetter) {
                    dominated = true;
                    break;
                }
            }
            if (!dominated) {
                filtered.push_back(candidates[a]);
            }
        }
        S[i] = filtered;
    }

    // Best state in S[n] has maximum reliability
    int bestIdx = 0;
    for (int i = 1; i < static_cast<int>(S[n].size()); ++i) {
        if (S[n][i].reliability > S[n][bestIdx].reliability) {
            bestIdx = i;
        }
    }

    // Reconstruct optimal copy counts
    vector<int> chosenCopies(n);
    int cur = bestIdx;
    for (int i = n; i >= 1; --i) {
        chosenCopies[i - 1] = S[i][cur].copies;
        cur = S[i][cur].prevIdx;
    }

    cout << fixed << setprecision(4);
    cout << "=== Reliability Design (Dynamic Programming) ===\n";
    cout << "Total Budget: " << budget << "\n\n";
    for (int i = 0; i < n; ++i) {
        double stageRel = 1.0 - pow(1.0 - r[i], chosenCopies[i]);
        cout << "Stage " << (i + 1) << ": copies = " << chosenCopies[i]
             << ", unit cost = " << c[i]
             << ", stage reliability = " << stageRel << "\n";
    }
    cout << "\nMaximum System Reliability: " << S[n][bestIdx].reliability << "\n";
    cout << "Total Cost Used: " << S[n][bestIdx].cost << "\n";

    return 0;
}
