#include <iostream>
#include <cstring>
#include <cmath>
#include <climits>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int n, sx, sy, dx, dy;
int warmhole[10][5];
vector<int> visited;

int manhattan(int x1, int y1, int x2, int y2)
{
    return abs(x1 - x2) + abs(y1 - y2);
}

int backtrack(int x, int y)
{
    // base case: check cost to go directly to destination
    int min_cost = manhattan(x, y, dx, dy);

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            visited[i] = true;

            int x1 = warmhole[i][0], y1 = warmhole[i][1];
            int x2 = warmhole[i][2], y2 = warmhole[i][3];
            int w = warmhole[i][4];

            // forward
            int temp1 = manhattan(x, y, x1, y1);
            int forward = temp1 + w + backtrack(x2, y2);

            // backward
            int temp2 = manhattan(x, y, x2, y2);
            int backward = temp2 + w + backtrack(x1, y1);

            min_cost = min(min_cost, min(forward, backward));
            visited[i] = false;
        }
    }
    return min_cost;
}

void solve()
{
    cin >> n;
    cin >> sx >> sy >> dx >> dy;
    visited.assign(n, 0);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            cin >> warmhole[i][j];
        }
    }
    cout << backtrack(sx, sy) << endl;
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