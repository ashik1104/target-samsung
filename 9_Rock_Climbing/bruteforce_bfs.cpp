#include<iostream>
#include<cmath>
#include<climits>
#include<cstring>
#include<string>
#include<vector>
#include<queue>

using namespace std;

int n, m;
int grid[50][50];
int ans = 100;
int visited[50][50];

void solve(int x, int y, int diff)
{
    if(x < 0 or x >= n or y < 0 or y >= m) return;
    if(grid[x][y] == 3)
    {
        ans = min(ans, diff);
        return;
    }

    visited[x][y] = 1;
    // go right
    if(y + 1 < m and visited[x][y + 1] == 0 and grid[x][y + 1]) solve(x, y + 1, diff);
    // go left
    if(y - 1 >= 0 and visited[x][y - 1] == 0 and grid[x][y - 1]) solve(x, y - 1, diff);

    // go up
    int up = x - 1;
    while(up >= 0 and grid[up][y] == 0) up--;
    if(up >= 0 and visited[up][y] == 0) solve(up, y, max(diff, x - up));

    // go down
    int down = x + 1;
    while(down < n and grid[down][y] == 0) down++;
    if(down < n and visited[down][y] == 0) solve(down, y, max(diff, down - x));

    visited[x][y] = 0;
}

int main()
{
    cin >> n >> m;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            cin >> grid[i][j];
        }
    }

    solve(n - 1, 0, 0);
    cout << ans << endl;
}