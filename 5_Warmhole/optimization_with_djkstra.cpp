#include <iostream>
#include <cstring>
#include <cmath>
#include <string>
#include <climits>
#include <vector>
#include <tuple>
#include <queue>

using namespace std;

int manhattan(int x1, int y1, int x2, int y2)
{
    return abs(x1 - x2) + abs(y1 - y2);
}

void solve()
{
    int n, sx, sy, dx, dy;
    cin >> n >> sx >> sy >> dx >> dy;
    vector<pair<int, int>> points;
    points.push_back({sx, sy});
    points.push_back({dx, dy});

    vector<tuple<int, int, int>> warmhole_edges;
    for (int i = 0; i < n; i++)
    {
        int x1, y1, x2, y2, cost;
        cin >> x1 >> y1 >> x2 >> y2 >> cost;
        int u = points.size();
        points.push_back({x1, y1});
        int v = points.size();
        points.push_back({x2, y2});
        warmhole_edges.push_back({u, v, cost});
    }

    int m = points.size();
    vector<vector<pair<int, int>>> adj_list(m);

    for (int i = 0; i < m; i++)
    {
        for (int j = i + 1; j < m; j++)
        {
            int w = manhattan(points[i].first, points[i].second, points[j].first, points[j].second);
            adj_list[i].push_back({j, w});
            adj_list[j].push_back({i, w});
        }
    }

    for (auto t : warmhole_edges)
    {
        int u, v, w;
        tie(u, v, w) = t;
        adj_list[u].push_back({v, w});
        adj_list[v].push_back({u, w});
    }

    // BFS started
    vector<int> dist(m, INT_MAX);
    dist[0] = 0;
    vector<int> visited(m, 0);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 0});

    while (!pq.empty())
    {
        auto p = pq.top();
        pq.pop();
        int node = p.second;
        if (visited[node])
            continue;
        visited[node] = 1;

        for (auto pr : adj_list[node])
        {
            int adj_node = pr.first;
            int w = pr.second;
            if (dist[node] + w < dist[adj_node])
            {
                dist[adj_node] = dist[node] + w;
                pq.push({dist[adj_node], adj_node});
            }
        }
    }

    cout << dist[1] << endl;
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
}