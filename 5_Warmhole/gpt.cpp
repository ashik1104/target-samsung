#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <climits>
#include<tuple>
using namespace std;

struct Point {
    int x, y;
};

int manhattan(const Point& a, const Point& b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main() {
    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        Point S, D;
        cin >> S.x >> S.y >> D.x >> D.y;

        vector<Point> points; // all points (S, D, wormhole endpoints)
        points.push_back(S); // index 0
        points.push_back(D); // index 1

        vector<tuple<int, int, int>> wormhole_edges; // {index1, index2, cost}

        for (int i = 0; i < n; ++i) {
            int x1, y1, x2, y2, cost;
            cin >> x1 >> y1 >> x2 >> y2 >> cost;
            int idx1 = points.size();
            points.push_back({x1, y1});
            int idx2 = points.size();
            points.push_back({x2, y2});
            wormhole_edges.push_back({idx1, idx2, cost});
        }

        int m = points.size();
        vector<vector<pair<int, int>>> adj(m);

        // Add all manhattan edges
        for (int i = 0; i < m; ++i) {
            for (int j = i + 1; j < m; ++j) {
                int dist = manhattan(points[i], points[j]);
                adj[i].push_back({j, dist});
                adj[j].push_back({i, dist});
            }
        }

        // Add wormhole edges (bidirectional with wormhole cost)
        for (auto& [i1, i2, cost] : wormhole_edges) {
            adj[i1].push_back({i2, cost});
            adj[i2].push_back({i1, cost});
        }

        // Dijkstra from node 0 (source) to node 1 (destination)
        vector<int> dist(m, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

        dist[0] = 0;
        pq.push({0, 0}); // {cost, node}

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;

            for (auto& [v, w] : adj[u]) {
                if (dist[v] > d + w) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        cout << dist[1] << endl;
    }

    return 0;
}
