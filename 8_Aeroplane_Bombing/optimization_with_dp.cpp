#include <iostream>
#include <climits>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>

using namespace std;

int n;
int grid[50][5];

vector<int> dir = {-1, 0, 1};

int dp[100][5][2][6];

int solve(int x, int y, bool boma, int boma_zone)
{
    if(grid[x][y] == 2 and  boma_zone >= 5) return 0;
    if(dp[x][y][boma][boma_zone] != -1) return dp[x][y][boma][boma_zone];

    int ans = INT_MIN;
    for(auto dy : dir)
    {
        int nx = x - 1;
        int ny = y + dy;
        int coin = 0;
        if(nx >= 0 and ny >= 0 and ny < 5)
        {
            if(grid[nx][ny] == 1)
            {
                coin = 1 + solve(nx, ny, boma, boma_zone + (boma ? 1 : 0));
            }
            else if(grid[nx][ny] == 0)
            {
                coin = solve(nx, ny, boma, boma_zone + (boma ? 1 : 0));
            }
            else if(grid[nx][ny] == 2)
            {
                coin = solve(nx, ny, true, boma_zone + 1);
            }
        }
        ans = max(ans, coin);
    }
    dp[x][y][boma][boma_zone] = ans;
    return ans;
}

int main()
{
    int t;
    cin >> t;
    for (int test_case = 1; test_case <= t; test_case++)
    {
        cin >> n;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                cin >> grid[i][j];
            }
        }
        memset(dp, -1, sizeof(dp));
        cout << "#" << test_case << " " << solve(n, 2, false, 0) << endl; 
    }
}