#include <iostream>
#include <climits>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
#include <tuple>
#include <queue>
#include <algorithm>

using namespace std;

#define pii pair<int, int>

int n, sx, sy, dx, dy;

int manhattan(int x1, int y1, int x2, int y2)
{
    return abs(x1 - x2) + abs(y1 - y2);
}

void solve()
{
    cin >> n >> sx >> sy >> dx >> dy;

    vector<pair<int, int>> points;
    points.push_back({sx, sy});
    points.push_back({dx, dy});

    vector<tuple<int, int, int>> warmhole_edges;
    for (int i = 0; i < n; i++)
    {
        int x1, y1, x2, y2, w;
        cin >> x1 >> y1 >> x2 >> y2 >> w;
        int u = points.size();
        points.push_back({x1, y1});
        int v = points.size();
        points.push_back({x2, y2});
        warmhole_edges.push_back({u, v, w});
    }

    int m = points.size();
    vector<vector<pair<int, int>>> adj_list(m);

    for (int i = 0; i < m; i++)
    {
        for (int j = i + 1; j < m; j++)
        {
            int x1 = points[i].first, y1 = points[i].second;
            int x2 = points[j].first, y2 = points[j].second;
            int w = manhattan(x1, y1, x2, y2);
            adj_list[i].push_back({j, w});
            adj_list[j].push_back({i, w});
        }
    }

    for (auto tp : warmhole_edges)
    {
        int u, v, w;
        tie(u, v, w) = tp;
        adj_list[u].push_back({v, w});
        adj_list[v].push_back({u, w});
    }

    // Dijkstra started
    vector<int> visited(m, 0);
    vector<int> dist(m, INT_MAX);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0, 0});
    dist[0] = 0;

    while (!pq.empty())
    {
        pii tp = pq.top();
        pq.pop();
        int cur = tp.second;
        if (visited[cur])
            continue;
        visited[cur] = 1;
        for (auto pr : adj_list[cur])
        {
            int w = pr.second;
            int adj_node = pr.first;
            if (dist[cur] + w < dist[adj_node])
            {
                dist[adj_node] = dist[cur] + w;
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