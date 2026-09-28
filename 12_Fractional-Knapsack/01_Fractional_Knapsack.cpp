// Topic: Fractional Knapsack (Greedy)
// Description: Maximizes total value by picking items sorted by value/weight ratio.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Item { int value, weight; };

int main() {
    vector<Item> items = {{60, 10}, {100, 20}, {120, 30}};
    int capacity = 50;
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return static_cast<double>(a.value) / a.weight > static_cast<double>(b.value) / b.weight;
    });

    double maxVal = 0.0;
    for (const auto& it : items) {
        if (capacity >= it.weight) {
            capacity -= it.weight;
            maxVal += it.value;
        } else {
            maxVal += it.value * (static_cast<double>(capacity) / it.weight);
            break;
        }
    }
    cout << "Max Fractional Knapsack Value: " << maxVal << endl;
    return 0;
}
