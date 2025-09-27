#include<iostream>
#include<vector>
#include<climits>
#include<cstring>

using namespace std;

int n;
int grid[20][20];
int dp[1 << 20][20];

/*
So tsp(1, 0) = minimum cost to complete the tour starting from city 0, having only visited city 0 so far
dp[mask][pos] = Minimum cost to complete the tour starting from pos, with cities in mask already visited
*/

int helper(int mask, int pos)
{
    if(mask == (1 << n) - 1) return grid[pos][0];
    if(dp[mask][pos] != -1) return dp[mask][pos];

    int res = INT_MAX;
    for(int city = 0; city < n; city++)
    {
        if((mask & (1 << city)) == 0)
        {
            int new_mask = mask | (1 << city);
            res = min(res, grid[pos][city] + helper(new_mask, city));
        }
    }
    return dp[mask][pos] = res;
}

void solve()
{
    cin >> n;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            cin >> grid[i][j];
        }
    }
    memset(dp, -1, sizeof(dp));
    cout << helper(1, 0) << endl;
}

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        solve();
    }
}