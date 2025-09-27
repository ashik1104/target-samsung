#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int MAXN = 10;

int a[MAXN][MAXN]; // grid
int n, m;

// Structure to store state: (maxJumpSoFar, x, y)
struct State
{
    int jump, x, y;
    bool operator>(const State &other) const
    {
        return jump > other.jump;
    }
};

int minVerticalJump()
{
    vector<vector<int>> dist(n, vector<int>(m, INF));
    priority_queue<State, vector<State>, greater<State>> pq;

    // Start from bottom-left (n-1, 0)
    if (a[n - 1][0] == 0)
        return -1;
    dist[n - 1][0] = 0;
    pq.push({0, n - 1, 0});

    while (!pq.empty())
    {
        auto [jump, x, y] = pq.top();
        pq.pop();

        // If this is not optimal, skip
        if (jump > dist[x][y])
            continue;

        // If reached goal
        if (a[x][y] == 3)
            return jump;

        // Horizontal moves
        for (int dy : {-1, 1})
        {
            int ny = y + dy;
            if (ny >= 0 && ny < m && a[x][ny])
            {
                if (jump < dist[x][ny])
                {
                    dist[x][ny] = jump;
                    pq.push({jump, x, ny});
                }
            }
        }

        // Vertical moves (up and down)
        for (int dx : {-1, 1})
        {
            int nx = x + dx;
            while (nx >= 0 && nx < n && a[nx][y] == 0)
            {
                nx += dx;
            }
            if (nx >= 0 && nx < n && a[nx][y])
            {
                int newJump = max(jump, abs(nx - x));
                if (newJump < dist[nx][y])
                {
                    dist[nx][y] = newJump;
                    pq.push({newJump, nx, y});
                }
            }
        }
    }

    return -1; // Goal not reachable
}

int main()
{
    cin >> n >> m;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    int result = minVerticalJump();
    cout << result << endl;

    return 0;
}
