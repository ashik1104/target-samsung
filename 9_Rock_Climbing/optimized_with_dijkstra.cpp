#include <iostream>
#include <climits>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
#include <queue>
#include <tuple>

using namespace std;

#define tiii tuple<int, int, int>

int n, m;
int grid[100][100];
int visited[100][100];
int dist[100][100];

int dijkstra()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            dist[i][j] = 1e9;
        }
    }
    dist[n - 1][0] = 0;
    priority_queue<tiii, vector<tiii>, greater<tiii>> pq;
    pq.push({0, n - 1, 0});

    while (!pq.empty())
    {
        int jump, x, y;
        tie(jump, x, y) = pq.top();
        pq.pop();

        if (grid[x][y] == 3)
            return jump;

        if (visited[x][y] == 1)
            continue;
        visited[x][y] = 1;

        // go left
        if (y - 1 >= 0 and grid[x][y - 1])
        {
            if (jump < dist[x][y - 1])
            {
                dist[x][y - 1] = jump;
                pq.push({jump, x, y - 1});
            }
        }

        // go right
        if (y + 1 < m and grid[x][y + 1])
        {
            if (jump < dist[x][y + 1])
            {
                dist[x][y + 1] = jump;
                pq.push({jump, x, y + 1});
            }
        }

        // go up
        int up = x - 1;
        while (up >= 0 and grid[up][y] == 0)
            up--;
        if (up >= 0)
        {
            int diff = max(jump, (x - up));
            if (diff < dist[up][y])
            {
                dist[up][y] = diff;
                pq.push({diff, up, y});
            }
        }

        // go down
        int down = x + 1;
        while (down < n and grid[down][y] == 0)
            down++;
        if (down < n)
        {
            int diff = max(jump, (down - x));
            if (diff < dist[down][y])
            {
                dist[down][y] = diff;
                pq.push({diff, down, y});
            }
        }
    }
    return -1;
}

int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> grid[i][j];
        }
    }

    cout << dijkstra() << endl;
}