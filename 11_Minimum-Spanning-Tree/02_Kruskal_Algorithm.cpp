// Topic: Kruskal's MST Algorithm
// Description: Greedy MST sorting edges by weight and checking cycles via Disjoint Set Union.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge { int u, v, w; };

int findSet(vector<int>& p, int x) { return p[x] == x ? x : p[x] = findSet(p, p[x]); }

int main() {
    int V = 5;
    vector<Edge> edges = {{0,1,2},{0,3,6},{1,2,3},{1,3,8},{1,4,5},{2,4,7},{3,4,9}};
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) { return a.w < b.w; });
    vector<int> p(V);
    for (int i = 0; i < V; ++i) p[i] = i;
    int cost = 0;
    for (const auto& e : edges) {
        int a = findSet(p, e.u), b = findSet(p, e.v);
        if (a != b) { p[a] = b; cost += e.w; }
    }
    cout << "Kruskal MST Cost: " << cost << endl;
    return 0;
}
