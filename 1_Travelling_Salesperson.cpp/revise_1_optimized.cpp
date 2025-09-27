#include <iostream>
#include <climits>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>

using namespace std;

int n;
int grid[20][20];
int dp[1 << 20][20]; // look how dp defined

int helper(int mask, int pos)
{
    if (mask == ((1 << n) - 1)) // look at the base case
    {
        return grid[pos][0];
    }

    if (dp[mask][pos] != -1) // don't miss to return this
        return dp[mask][pos];

    int cost = INT_MAX;
    for (int city = 1; city < n; city++)
    {
        if (mask & (1 << city))
            continue;
        int new_mask = mask | (1 << city); // how new_mask created
        int temp = grid[pos][city]; // don't forget to add temp
        cost = min(cost, temp + helper(new_mask, city));
    }
    return dp[mask][pos] = cost;
}

void solve()
{
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> grid[i][j];
        }
    }
    memset(dp, -1, sizeof(dp)); // don't forget to reinitialize dp
    cout << helper(1, 0) << endl;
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