#include<iostream>
#include<climits>
#include<cstring>
#include<cmath>
#include<string>
#include<vector>
#include<unordered_map>

using namespace std;

int n, hx, hy;
vector<int> visited;
unordered_map<int, pair<int, int>> c_to_pos;
int dp[1 << 20][20];

int dp_helper(int mask, int pos)
{
    if(mask == ((1 << (n + 1)) - 1))
    {
        int ax = c_to_pos[pos].first;
        int ay = c_to_pos[pos].second;
        return abs(hx - ax) + abs(hy - ay);
    }

    if(dp[mask][pos] != -1) return dp[mask][pos];

    int res = INT_MAX;
    for(int custo = 0; custo <= n; custo++)
    {
        if((mask & (1 << custo)) == 0)
        {
            int new_mask = mask | (1 << custo);
            int x1 = c_to_pos[pos].first;
            int y1 = c_to_pos[pos].second;
            int x2 = c_to_pos[custo].first;
            int y2 = c_to_pos[custo].second;
            int total = abs(x1 - x2) + abs(y1 - y2);
            res = min(res, total + dp_helper(new_mask, custo));   
        }
    }
    return dp[mask][pos] = res;
}

void solve(int casee)
{
    cin >> n;
    visited.assign(n + 2, 0);
    c_to_pos.clear();
    memset(dp, -1, sizeof(dp));

    for(int i = 0; i < n + 2; i++)
    {
        int x, y;
        cin >> x >> y;
        if(i == 0)
        {
            c_to_pos[i] = {x, y};
        }
        else if (i == 1)
        {
            hx = x;
            hy = y;
        }
        else
        {
            c_to_pos[i - 1] = {x, y};
        }
    }

    cout << "# " << casee << " " << dp_helper(1, 0) << endl;
}

int main()
{
    int t = 10;
    int casee = 1;
    while(t--)
    {
        solve(casee);
        casee++;
    }
}