// Topic: Job Sequencing with Deadlines
// Description: Greedily schedules unit-time jobs to maximize profit within deadlines.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Job { char id; int deadline, profit; };

int main() {
    vector<Job> jobs = {{'a', 2, 100}, {'b', 1, 19}, {'c', 2, 27}, {'d', 1, 25}, {'e', 3, 15}};
    sort(jobs.begin(), jobs.end(), [](const Job& x, const Job& y) { return x.profit > y.profit; });

    int maxD = 0;
    for (const auto& j : jobs) maxD = max(maxD, j.deadline);
    vector<char> slot(maxD + 1, '-');
    int totalProfit = 0;

    for (const auto& j : jobs) {
        for (int t = j.deadline; t >= 1; --t) {
            if (slot[t] == '-') {
                slot[t] = j.id;
                totalProfit += j.profit;
                break;
            }
        }
    }
    cout << "Scheduled jobs: ";
    for (int t = 1; t <= maxD; ++t) if (slot[t] != '-') cout << slot[t] << " ";
    cout << "| Total Profit: " << totalProfit << endl;
    return 0;
}
